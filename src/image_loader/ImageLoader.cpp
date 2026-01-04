#include "image_loader/ImageLoader.hpp"
#include <stdexcept>

sf::Texture ImageLoader::loadTexture(const std::string& path) {
    sf::Texture texture;

    if (!texture.loadFromFile(path)) {
        throw std::runtime_error("Failed to load image: " + path);
    }

    return texture;
}