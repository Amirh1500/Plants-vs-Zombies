#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>

#include "Zombies.hpp"
#include "Greenplants.hpp"
#include "Potatos.hpp"
#include "Sunflowers.hpp"
#include "SnowPea.hpp"
#include "Bullets.hpp"
#include "Sun.hpp"
#include "Card.hpp"
#include "Lawnmower.hpp"

enum class GameState { Menu, Playing, GameOver };

class Game {
public:
    Game();
    ~Game();
    void run();

private:
    void processEvents();
    void update();
    void render();
    
    void spawnSun();
    void checkCollisions();
    void cleanup();

    sf::RenderWindow mWindow;
    GameState mState;

    sf::Texture mStartMenuTexture;
    sf::Texture mBackgroundTexture;
    sf::Texture mSunBankTexture;
    sf::Texture mLawnmowerTexture;
    sf::Font mFont;

    sf::Sprite mStartMenuSprite;
    sf::Sprite mBackgroundSprite;

    std::vector<Zombies*> mZombies;
    std::vector<Static*> mPlants; 
    std::vector<Bullets*> mBullets;
    std::vector<Sun*> mSuns;
    std::vector<Lawnmower*> mLawnmowers;
    
    int mTotalSun;          
    int mSelectedPlantType; 
    int mScore;

    Card* cardPea;
    Card* cardWall;
    Card* cardSun;
    Card* cardSnow;

    sf::Sprite mSunBankSprite;   
    sf::Text mSunText;           
    sf::Text mScoreText;

    bool mIsGameOver;           
    float mOverlayAlpha;        
    sf::Text mGameOverText;     
    sf::Text mRestartText;

    sf::Text mTapText;
    float mBlinkAlpha;
    bool mBlinkIncreasing;

    sf::Clock mWaveClock;
    bool mHugeWaveTriggered;
    sf::Text mWaveText;
    float mWaveTextAlpha;
    bool mShowWaveText;
    int mZombiesToSpawn;
    sf::Clock mSpawnDelayClock;

    sf::Music* mBackgroundMusic;
};