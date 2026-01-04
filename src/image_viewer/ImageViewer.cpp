#include "image_viewer/ImageViewer.hpp"
#include "image_loader/ImageLoader.hpp"
#include <filesystem>
#include <algorithm>
#include <iostream>

namespace fs = std::filesystem;

ImageViewer::ImageViewer()
    : currentIndex(0), imageLoaded(false) {}

void ImageViewer::loadFromDirectory(const std::string& dir, sf::RenderWindow& window) {
    imagePaths.clear();
    currentIndex = 0;

    try {
        if (fs::exists(dir) && fs::is_directory(dir)) {
            for (const auto& entry : fs::directory_iterator(dir)) {
                if (entry.is_regular_file()) {
                    std::string ext = entry.path().extension().string();
                    // Convert extension to lowercase for reliable comparison
                    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

                    if (ext == ".png" || ext == ".jpg" || ext == ".jpeg") {
                        imagePaths.push_back(entry.path().string());
                    }
                }
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Filesystem Error: " << e.what() << std::endl;
    }

    if (!imagePaths.empty()) {
        loadCurrent(window);
    } else {
        std::cerr << "No valid images found in: " << dir << std::endl;
        imageLoaded = false;
    }
}

void ImageViewer::loadCurrent(sf::RenderWindow& window) {
    if (imagePaths.empty()) return;

    try {
        // Reuse the ImageLoader module from Day 1
        texture = ImageLoader::loadTexture(imagePaths[currentIndex]);
        
        // Ensure the sprite uses the new texture size immediately
        sprite.setTexture(texture, true); 
        
        fitToWindow(window);
        imageLoaded = true;
        
        std::cout << "[VIEWER] Displaying: " << imagePaths[currentIndex] << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Failed to load " << imagePaths[currentIndex] << ": " << e.what() << std::endl;
        imageLoaded = false;
    }
}

void ImageViewer::next(sf::RenderWindow& window) {
    if (imagePaths.empty()) return;
    currentIndex = (currentIndex + 1) % imagePaths.size();
    loadCurrent(window);
}

void ImageViewer::previous(sf::RenderWindow& window) {
    if (imagePaths.empty()) return;
    // Circular decrement logic
    currentIndex = (currentIndex - 1 + imagePaths.size()) % imagePaths.size();
    loadCurrent(window);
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

bool ImageViewer::hasImages() const {
    return !imagePaths.empty();
}

void ImageViewer::fitToWindow(sf::RenderWindow& window) {
    const sf::Vector2u winSize = window.getSize();
    const sf::FloatRect bounds = sprite.getLocalBounds();

    if (bounds.width == 0 || bounds.height == 0) return;

    // Day 5: Add padding for a cleaner UI
    float padding = 50.f; 
    float scaleX = (static_cast<float>(winSize.x) - padding) / bounds.width;
    float scaleY = (static_cast<float>(winSize.y) - padding) / bounds.height;

    float scale = std::min(scaleX, scaleY);
    sprite.setScale(scale, scale);

    // Center the sprite
    float posX = (winSize.x - bounds.width * scale) / 2.f;
    float posY = (winSize.y - bounds.height * scale) / 2.f;
    sprite.setPosition(posX, posY);
}
// IMAGE VIEWER CONTROLS:
// I  -> Enter Image Viewer
// ←  -> Previous Image
// →  -> Next Image
// B  -> Browser Mode