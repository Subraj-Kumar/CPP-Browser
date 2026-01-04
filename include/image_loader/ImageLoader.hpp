#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class ImageLoader {
public:
    // Loads image from disk into a texture
    // Throws runtime_error if loading fails
    static sf::Texture loadTexture(const std::string& path);
};