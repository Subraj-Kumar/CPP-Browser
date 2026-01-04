#include "image_viewer/ImageViewer.hpp"
#include "image_loader/ImageLoader.hpp"

#include <algorithm>

ImageViewer::ImageViewer()
    : imageLoaded(false) {}

void ImageViewer::loadImage(const std::string& path, sf::RenderWindow& window) {
    texture = ImageLoader::loadTexture(path);
    sprite.setTexture(texture);
    fitToWindow(window);
    imageLoaded = true;
}

void ImageViewer::onResize(sf::RenderWindow& window) {
    if (imageLoaded) {
        fitToWindow(window);
    }
}

void ImageViewer::render(sf::RenderWindow& window) {
    if (imageLoaded) {
        window.draw(sprite);
    }
}

bool ImageViewer::hasImage() const {
    return imageLoaded;
}

void ImageViewer::fitToWindow(sf::RenderWindow& window) {
    const sf::Vector2u winSize = window.getSize();
    const sf::FloatRect bounds = sprite.getLocalBounds();

    float scaleX = static_cast<float>(winSize.x) / bounds.width;
    float scaleY = static_cast<float>(winSize.y) / bounds.height;
    float scale = std::min(scaleX, scaleY);

    sprite.setScale(scale, scale);

    float posX = (winSize.x - bounds.width * scale) / 2.f;
    float posY = (winSize.y - bounds.height * scale) / 2.f;

    sprite.setPosition(posX, posY);
}
