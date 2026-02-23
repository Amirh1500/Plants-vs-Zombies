#include "Game.hpp"
#include "Constants.hpp"
#include <iostream>
#include <cmath>
#include <string> 

Game::Game() 
    : mWindow(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Plants vs. Zombies")
    , mState(GameState::Menu)    
    , mIsGameOver(false)        
    , mOverlayAlpha(0.0f)       
    , mTotalSun(150)
    , mSelectedPlantType(0)
    , mScore(0)
    , mBlinkAlpha(255.0f)
    , mBlinkIncreasing(false)
    , mHugeWaveTriggered(false)
    , mWaveTextAlpha(255.0f)
    , mShowWaveText(false)
    , mZombiesToSpawn(0)
{
    mWindow.setFramerateLimit(60); 
    srand(static_cast<unsigned int>(time(0)));

    mZombies.clear();
    mPlants.clear();
    mBullets.clear();
    mSuns.clear();
    mLawnmowers.clear();

    mBackgroundMusic = new sf::Music();
    if (!mBackgroundMusic->openFromFile("Music.ogg")) {
        delete mBackgroundMusic;
        mBackgroundMusic = nullptr;
    } else {
        mBackgroundMusic->setLoop(true);
        mBackgroundMusic->setVolume(50.f);
    }

    mStartMenuTexture.loadFromFile("photo/Starting_Screen.png");
    mStartMenuSprite.setTexture(mStartMenuTexture);
    mStartMenuSprite.setScale(
        (float)WINDOW_WIDTH / mStartMenuTexture.getSize().x,
        (float)WINDOW_HEIGHT / mStartMenuTexture.getSize().y
    );

    mBackgroundTexture.loadFromFile("photo/BackgroundOrginal.png");
    mBackgroundSprite.setTexture(mBackgroundTexture);
    mBackgroundSprite.setScale(
        (float)WINDOW_WIDTH / mBackgroundTexture.getSize().x,
        (float)WINDOW_HEIGHT / mBackgroundTexture.getSize().y
    );

    mFont.loadFromFile("font/font.otf");

    mLawnmowerTexture.loadFromFile("photo/lawnmower.png");
    for (int i = 0; i < 5; i++) {
        mLawnmowers.push_back(new Lawnmower(160, 80 + i * 100, mLawnmowerTexture));
    }

    mSunBankTexture.loadFromFile("photo/sun-bank.png");
    mSunBankSprite.setTexture(mSunBankTexture);
    mSunBankSprite.setScale(0.4f, 0.4f); 
    mSunBankSprite.setPosition(10, 10);

    mSunText.setFont(mFont);
    mSunText.setCharacterSize(22); 
    mSunText.setFillColor(sf::Color::Black); 
    mSunText.setPosition(70, 18);

    mScoreText.setFont(mFont);
    mScoreText.setCharacterSize(26);
    mScoreText.setFillColor(sf::Color::White);
    mScoreText.setOutlineColor(sf::Color::Black);
    mScoreText.setOutlineThickness(2);
    mScoreText.setPosition(WINDOW_WIDTH - 150, 15);

    mGameOverText.setFont(mFont);
    mGameOverText.setString("GAME OVER");
    mGameOverText.setCharacterSize(70); 
    mGameOverText.setFillColor(sf::Color::Red);
    mGameOverText.setPosition(WINDOW_WIDTH / 2.0f - 200.0f, WINDOW_HEIGHT / 2.0f - 50.0f);

    mRestartText.setFont(mFont);
    mRestartText.setString("CLICK TO RESTART");
    mRestartText.setCharacterSize(35);
    mRestartText.setFillColor(sf::Color::White);
    mRestartText.setPosition(WINDOW_WIDTH / 2.0f - 160.0f, WINDOW_HEIGHT / 2.0f + 50.0f);

    mTapText.setFont(mFont);
    mTapText.setString("TAP TO START!");
    mTapText.setCharacterSize(45);
    mTapText.setFillColor(sf::Color(255, 255, 0));
    mTapText.setOutlineColor(sf::Color::Black);
    mTapText.setOutlineThickness(3);
    mTapText.setPosition(380, 525);

    mWaveText.setFont(mFont);
    mWaveText.setString("A Huge Wave of Zombies is Approaching!");
    mWaveText.setCharacterSize(50);
    mWaveText.setFillColor(sf::Color::Red);
    mWaveText.setPosition(WINDOW_WIDTH / 2.0f - 450.0f, WINDOW_HEIGHT / 2.0f);

    cardSun  = new Card(3, 20, 85); 
    cardPea  = new Card(1, 20, 172); 
    cardWall = new Card(2, 20, 259); 
    cardSnow = new Card(4, 20, 346);
}

Game::~Game() {
    if (mBackgroundMusic) {
        mBackgroundMusic->stop();
        delete mBackgroundMusic;
    }
    for (auto z : mZombies) delete z;
    for (auto p : mPlants) delete p;
    for (auto b : mBullets) delete b;
    for (auto s : mSuns) delete s;
    for (auto lm : mLawnmowers) delete lm;
    delete cardPea;
    delete cardWall;
    delete cardSun;
    delete cardSnow;
}

void Game::run() {
    while (mWindow.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (mWindow.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            mWindow.close();
            return;
        }

        if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos = mWindow.mapPixelToCoords(sf::Mouse::getPosition(mWindow));

            if (mState == GameState::Menu) {
                if (mTapText.getGlobalBounds().contains(mousePos)) {
                    mState = GameState::Playing;
                    mWaveClock.restart();
                    if (mBackgroundMusic) mBackgroundMusic->play();
                }
                continue; 
            }

            if (mState == GameState::GameOver) {
                if (mRestartText.getGlobalBounds().contains(mousePos) && mOverlayAlpha > 100) {
                    for (auto z : mZombies) delete z;
                    for (auto p : mPlants) delete p;
                    for (auto b : mBullets) delete b;
                    for (auto s : mSuns) delete s;
                    for (auto lm : mLawnmowers) delete lm;
                    
                    mZombies.clear(); mPlants.clear(); mBullets.clear(); mSuns.clear(); mLawnmowers.clear();
                    mTotalSun = 150; mIsGameOver = false; mOverlayAlpha = 0.0f; mSelectedPlantType = 0;
                    mScore = 0;

                    mHugeWaveTriggered = false;
                    mShowWaveText = false;
                    mWaveTextAlpha = 255.0f;
                    mZombiesToSpawn = 0;
                    mWaveClock.restart();

                    for (int i = 0; i < 5; i++) {
                        mLawnmowers.push_back(new Lawnmower(160, 80 + i * 100, mLawnmowerTexture));
                    }
                    
                    cardSun->deselect(); cardPea->deselect(); cardWall->deselect(); cardSnow->deselect();
                    mState = GameState::Menu;
                }
                continue;
            }

            if (mIsGameOver) continue;

            bool clickedSun = false;
            for (auto it = mSuns.begin(); it != mSuns.end(); ) {
                if ((*it)->obj_Sprite.getGlobalBounds().contains(mousePos)) {
                    mTotalSun += 50; delete *it; it = mSuns.erase(it); clickedSun = true; break;
                } else { ++it; }
            }
            if (clickedSun) continue;

            if (cardSun->obj_Sprite.getGlobalBounds().contains(mousePos) && mTotalSun >= 50) { cardPea->deselect(); cardWall->deselect(); cardSnow->deselect(); cardSun->select(); mSelectedPlantType = 3; continue; }
            if (cardPea->obj_Sprite.getGlobalBounds().contains(mousePos) && mTotalSun >= 100) { cardSun->deselect(); cardWall->deselect(); cardSnow->deselect(); cardPea->select(); mSelectedPlantType = 1; continue; }
            if (cardWall->obj_Sprite.getGlobalBounds().contains(mousePos) && mTotalSun >= 50) { cardSun->deselect(); cardPea->deselect(); cardSnow->deselect(); cardWall->select(); mSelectedPlantType = 2; continue; }
            if (cardSnow->obj_Sprite.getGlobalBounds().contains(mousePos) && mTotalSun >= 175) { cardSun->deselect(); cardPea->deselect(); cardWall->deselect(); cardSnow->select(); mSelectedPlantType = 4; continue; }

            if (mSelectedPlantType != 0) {
                int col = (mousePos.x - 250) / 80; int row = (mousePos.y - 80) / 100; 
                if (col >= 0 && col < 9 && row >= 0 && row < 5) {
                    float cellX = 250 + (col * 80); float cellY = 80 + (row * 100);
                    bool occupied = false;
                    for(auto p : mPlants) { if (std::abs(p->X - cellX) < 40 && std::abs(p->Y - cellY) < 40) { occupied = true; break; } }

                    if (!occupied) {
                        Static* newPlant = nullptr; int cost = 0;
                        if (mSelectedPlantType == 1) { newPlant = new Greenplants(); cost = 100; }
                        else if (mSelectedPlantType == 2) { newPlant = new Potatos(); cost = 50; }
                        else if (mSelectedPlantType == 3) { newPlant = new Sunflowers(); cost = 50; }
                        else if (mSelectedPlantType == 4) { newPlant = new SnowPea(); cost = 175; }

                        if (newPlant) {
                            sf::FloatRect bounds = newPlant->obj_Sprite.getGlobalBounds();
                            newPlant->X = cellX + (80 / 2.0f) - (bounds.width / 2.0f) - 10.0f;
                            newPlant->Y = cellY + (100 / 2.0f) - (bounds.height / 2.0f) - 10.0f;
                            newPlant->obj_Sprite.setPosition(newPlant->X, newPlant->Y);
                            mPlants.push_back(newPlant); mTotalSun -= cost;
                            cardSun->deselect(); cardPea->deselect(); cardWall->deselect(); cardSnow->deselect();
                            mSelectedPlantType = 0;
                        }
                    }
                }
            }
        }
    }
}

void Game::update() {
    if (mState == GameState::Menu) {
        if (mBlinkIncreasing) {
            mBlinkAlpha += 4.0f;
            if (mBlinkAlpha >= 255.0f) { mBlinkAlpha = 255.0f; mBlinkIncreasing = false; }
        } else {
            mBlinkAlpha -= 4.0f;
            if (mBlinkAlpha <= 50.0f) { mBlinkAlpha = 50.0f; mBlinkIncreasing = true; }
        }
        
        sf::Color c = mTapText.getFillColor();
        c.a = static_cast<sf::Uint8>(mBlinkAlpha);
        mTapText.setFillColor(c);
        
        sf::Color oc = mTapText.getOutlineColor();
        oc.a = static_cast<sf::Uint8>(mBlinkAlpha);
        mTapText.setOutlineColor(oc);
        
        return;
    }

    if (mIsGameOver) {
        if (mOverlayAlpha < 255.0f) {
            mOverlayAlpha += 2.0f; 
            if (mOverlayAlpha > 255.0f) {
                mOverlayAlpha = 255.0f; 
            }
        }
        return; 
    }

    for (auto z : mZombies) {
        if (z->X < 130) { 
            mIsGameOver = true; 
            mState = GameState::GameOver; 
            if (mBackgroundMusic) mBackgroundMusic->stop(); 
            return; 
        }
    }

    mSunText.setString(std::to_string(mTotalSun));
    mScoreText.setString("Score: " + std::to_string(mScore));

    if (!mHugeWaveTriggered && mWaveClock.getElapsedTime().asSeconds() > 120.0f) {
        mHugeWaveTriggered = true;
        mShowWaveText = true;
        mWaveTextAlpha = 255.0f;
        mZombiesToSpawn = 15;
    }

    if (mShowWaveText) {
        mWaveTextAlpha -= 1.5f;
        if (mWaveTextAlpha <= 0) {
            mWaveTextAlpha = 0;
            mShowWaveText = false;
        }
        sf::Color c = mWaveText.getFillColor();
        c.a = static_cast<sf::Uint8>(mWaveTextAlpha);
        mWaveText.setFillColor(c);
    }

    if (mZombiesToSpawn > 0) {
        if (mSpawnDelayClock.getElapsedTime().asSeconds() > 0.8f) {
            Zombies* z = new Zombies(); 
            z->Y = (80 + (rand() % 5) * 100) - 40; 
            mZombies.push_back(z);
            mZombiesToSpawn--;
            mSpawnDelayClock.restart();
        }
    } else {
        if (rand() % 600 == 0) { 
            Zombies* z = new Zombies(); 
            z->Y = (80 + (rand() % 5) * 100) - 40; 
            mZombies.push_back(z);
        }
    }
    
    spawnSun();

    for (auto p : mPlants)  p->update();
    for (auto z : mZombies) z->update();
    for (auto b : mBullets) b->update();
    for (auto s : mSuns)    s->update();
    for (auto lm : mLawnmowers) lm->update();

    for (auto p : mPlants) {
        Greenplants* shooter = dynamic_cast<Greenplants*>(p);
        if (shooter && shooter->shootClock.getElapsedTime().asSeconds() > 2.0f) {
            for (auto z : mZombies) {
                if (std::abs(z->Y - (shooter->Y - 40)) < 50 && z->X > shooter->X && z->X < WINDOW_WIDTH) {
                    mBullets.push_back(new Bullets(false)); 
                    mBullets.back()->X = shooter->X + 40; mBullets.back()->Y = shooter->Y + 20;
                    shooter->shootClock.restart(); break; 
                }
            }
        }
        
        SnowPea* freezer = dynamic_cast<SnowPea*>(p);
        if (freezer && freezer->shootClock.getElapsedTime().asSeconds() > 2.0f) {
            for (auto z : mZombies) {
                if (std::abs(z->Y - (freezer->Y - 40)) < 50 && z->X > freezer->X && z->X < WINDOW_WIDTH) {
                    mBullets.push_back(new Bullets(true)); 
                    mBullets.back()->X = freezer->X + 40; mBullets.back()->Y = freezer->Y + 20;
                    freezer->shootClock.restart(); break;
                }
            }
        }

        Sunflowers* flower = dynamic_cast<Sunflowers*>(p);
        if (flower && flower->productionClock.getElapsedTime().asSeconds() > 10.0f) {
            Sun* s = new Sun(); 
            s->X = flower->X + 10; s->Y = flower->Y + 10; s->targetY = flower->Y + 10; 
            mSuns.push_back(s); flower->productionClock.restart();
        }
    }
    checkCollisions(); cleanup();
}

void Game::spawnSun() { 
    static sf::Clock sunClock;
    if (sunClock.getElapsedTime().asSeconds() > 5.0f) {
        Sun* s = new Sun(); s->X = 250 + (rand() % 500); s->Y = -50; s->targetY = 100 + (rand() % 400); mSuns.push_back(s); sunClock.restart();
    }
}

void Game::checkCollisions() {
    for (auto b : mBullets) {
        if (!b->isMoving) continue;
        for (auto z : mZombies) {
            if (b->getBounds().intersects(z->obj_Sprite.getGlobalBounds()) && std::abs(b->Y - (z->Y + 30)) < 60) {
                z->health--; 
                if (b->isFrozen) z->freeze(); 
                b->isMoving = false; 
                if (z->health <= 0) {
                    z->Speed = 0.0f;
                    mScore += 10; 
                } 
                break; 
            }
        }
    }
    
    for (auto z : mZombies) {
        bool isEating = false;
        for (auto p : mPlants) {
            if (z->obj_Sprite.getGlobalBounds().intersects(p->obj_Sprite.getGlobalBounds()) && std::abs(z->Y - (p->Y - 40)) < 50) {
                isEating = true; 
                if (z->eatClock.getElapsedTime().asSeconds() > 1.0f) { p->health -= 10; z->eatClock.restart(); }
                if (p->health <= 0) isEating = false; 
            }
        }
        
        if (isEating) {
            z->Speed = 0.0f;
        } else {
            if (z->isFrozenState) {
                z->Speed = -0.25f;
            } else {
                z->Speed = -0.5f;
            }
        }

        for (auto lm : mLawnmowers) {
            if (std::abs(z->Y - (lm->Y - 40)) < 50) {
                if (!lm->isMoving && z->X <= lm->X + 50) {
                    lm->isMoving = true;
                }
                if (lm->isMoving && lm->getBounds().intersects(z->obj_Sprite.getGlobalBounds())) {
                    z->health = 0;
                    z->Speed = 0.0f;
                }
            }
        }
    }
}

void Game::cleanup() {
    for (auto it = mBullets.begin(); it != mBullets.end(); ) { if ((*it)->X > WINDOW_WIDTH || !(*it)->isMoving) { delete *it; it = mBullets.erase(it); } else { ++it; } }
    for (auto it = mZombies.begin(); it != mZombies.end(); ) { if ((*it)->health <= 0 || (*it)->X < -150) { delete *it; it = mZombies.erase(it); } else { ++it; } }
    for (auto it = mPlants.begin(); it != mPlants.end(); ) { if ((*it)->health <= 0) { delete *it; it = mPlants.erase(it); } else { ++it; } }
    for (auto it = mSuns.begin(); it != mSuns.end(); ) { if ((*it)->aliveClock.getElapsedTime().asSeconds() > 10.0f) { delete *it; it = mSuns.erase(it); } else { ++it; } }
    for (auto it = mLawnmowers.begin(); it != mLawnmowers.end(); ) { if ((*it)->X > WINDOW_WIDTH) { delete *it; it = mLawnmowers.erase(it); } else { ++it; } }
}

void Game::render() {
    mWindow.clear();

    if (mState == GameState::Menu) {
        mWindow.draw(mStartMenuSprite);
        mWindow.draw(mTapText);
    }
    else {
        mWindow.draw(mBackgroundSprite);
        
        for (auto p : mPlants)  mWindow.draw(p->obj_Sprite);
        for (auto z : mZombies) mWindow.draw(z->obj_Sprite);
        for (auto b : mBullets) mWindow.draw(b->obj_Sprite);
        for (auto lm : mLawnmowers) mWindow.draw(lm->obj_Sprite);
        
        for (auto s : mSuns)    mWindow.draw(s->obj_Sprite);
        
        mWindow.draw(cardSun->obj_Sprite); mWindow.draw(cardPea->obj_Sprite); mWindow.draw(cardWall->obj_Sprite); mWindow.draw(cardSnow->obj_Sprite);
        mWindow.draw(mSunBankSprite); mWindow.draw(mSunText);
        
        mWindow.draw(mScoreText);

        if (mShowWaveText) {
            mWindow.draw(mWaveText);
        }

        if (mIsGameOver) {
            sf::RectangleShape overlay(sf::Vector2f(mWindow.getSize().x, mWindow.getSize().y));
            overlay.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(mOverlayAlpha)));
            mWindow.draw(overlay);
            if (mOverlayAlpha > 100) { 
                mWindow.draw(mGameOverText); 
                mWindow.draw(mRestartText); 
            }
        }
    }
    mWindow.display();
}