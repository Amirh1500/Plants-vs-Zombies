#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <string>

class AssetManager {
public:
    static sf::Texture& GetTexture(std::string const& filename);
    static sf::Font& GetFont(std::string const& filename);
    static sf::SoundBuffer& GetSoundBuffer(std::string const& filename);

private:
    static std::map<std::string, sf::Texture> m_Textures;
    static std::map<std::string, sf::Font> m_Fonts;
    static std::map<std::string, sf::SoundBuffer> m_SoundBuffers;
};