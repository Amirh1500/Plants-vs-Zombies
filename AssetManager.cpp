#include "AssetManager.hpp"
#include <iostream>
#include <cstdlib>

std::map<std::string, sf::Texture> AssetManager::m_Textures;
std::map<std::string, sf::Font> AssetManager::m_Fonts;
std::map<std::string, sf::SoundBuffer> AssetManager::m_SoundBuffers;

sf::Texture& AssetManager::GetTexture(std::string const& filename) {
    auto it = m_Textures.find(filename);
    if (it != m_Textures.end()) {
        return it->second;
    } else {
        auto& texture = m_Textures[filename];
        if (!texture.loadFromFile(filename)) {
            std::cerr << "FATAL ERROR: '" << filename << "' not found!" << std::endl;
            exit(1);
        }
        return texture;
    }
}

sf::Font& AssetManager::GetFont(std::string const& filename) {
    auto it = m_Fonts.find(filename);
    if (it != m_Fonts.end()) {
        return it->second;
    } else {
        auto& font = m_Fonts[filename];
        if (!font.loadFromFile(filename)) {
            std::cerr << "FATAL ERROR: '" << filename << "' not found!" << std::endl;
            exit(1);
        }
        return font;
    }
}

sf::SoundBuffer& AssetManager::GetSoundBuffer(std::string const& filename) {
    auto it = m_SoundBuffers.find(filename);
    if (it != m_SoundBuffers.end()) {
        return it->second;
    } else {
        auto& soundBuffer = m_SoundBuffers[filename];
        if (!soundBuffer.loadFromFile(filename)) {
            std::cerr << "Warning: '" << filename << "' not found." << std::endl;
        }
        return soundBuffer;
    }
}