#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <memory>
#include <string>
#include <algorithm> // for std::min

// Custom Modules
#include "file_loader/FileLoader.hpp"
#include "tokenizer/Tokenizer.hpp"
#include "dom/DOMBuilder.hpp"
#include "renderer/Renderer.hpp"
#include "image_loader/ImageLoader.hpp"

enum class AppMode {
    BROWSER,
    IMAGE_VIEWER
};

// --- DAY 2: HELPER FUNCTION FOR SCALING ---
// Centers and scales the sprite to fit the window while keeping aspect ratio
void fitSpriteToWindow(sf::Sprite& sprite, const sf::RenderWindow& window) {
    const sf::Vector2u winSize = window.getSize();
    const sf::FloatRect bounds = sprite.getLocalBounds();

    if (bounds.width == 0 || bounds.height == 0) return;

    // Calculate scale factors for both axes
    float scaleX = static_cast<float>(winSize.x) / bounds.width;
    float scaleY = static_cast<float>(winSize.y) / bounds.height;

    // Use the minimum of the two to preserve aspect ratio (Uniform Scaling)
    float scale = std::min(scaleX, scaleY);

    sprite.setScale(scale, scale);

    // Calculate positions to center the scaled sprite
    float posX = (static_cast<float>(winSize.x) - bounds.width * scale) / 2.f;
    float posY = (static_cast<float>(winSize.y) - bounds.height * scale) / 2.f;

    sprite.setPosition(posX, posY);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "C++ Mini Browser & Image Viewer");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("assets/fonts/font.ttf")) {
        std::cerr << "[ERROR] Font load failed." << std::endl;
    }

    // Application State
    AppMode currentMode = AppMode::BROWSER;
    std::stack<std::string> history;
    std::string currentPage = "assets/sample_pages/index.html";
    
    // Browser Setup
    auto loadPage = [&](const std::string& path) {
        try {
            std::string html = FileLoader::loadFile(path);
            auto tokens = Tokenizer::tokenize(html);
            return DOMBuilder::build(tokens);
        } catch (...) {
            auto errorNode = std::make_shared<Node>(NodeType::Element, "body");
            errorNode->children.push_back(std::make_shared<Node>(NodeType::Text, "Error Loading Page"));
            return errorNode;
        }
    };

    auto domTree = loadPage(currentPage);
    Renderer browserRenderer(font);

    // Image Viewer Setup
    sf::Texture currentTexture;
    sf::Sprite imageSprite;
    bool imageLoaded = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Handle Mode Switching and Image Loading
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::I) {
                    currentMode = AppMode::IMAGE_VIEWER;
                    try {
                        currentTexture = ImageLoader::loadTexture("assets/images/test.jpg");
                        imageSprite.setTexture(currentTexture);
                        
                        // DAY 2: Apply scaling immediately on load
                        fitSpriteToWindow(imageSprite, window);
                        imageLoaded = true;
                        
                        std::cout << "[MODE] Switched to Image Viewer" << std::endl;
                    } catch (const std::exception& e) {
                        std::cerr << "[ERROR] " << e.what() << std::endl;
                    }
                }
                if (event.key.code == sf::Keyboard::B) {
                    currentMode = AppMode::BROWSER;
                    std::cout << "[MODE] Switched to Browser" << std::endl;
                }
            }

            // --- DAY 2: HANDLE WINDOW RESIZE ---
            if (event.type == sf::Event::Resized) {
                // Update the view so coordinates match pixels 1:1
                sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
                window.setView(sf::View(visibleArea));

                if (currentMode == AppMode::IMAGE_VIEWER && imageLoaded) {
                    fitSpriteToWindow(imageSprite, window);
                }
            }

            // Browser input handling
            if (currentMode == AppMode::BROWSER) {
                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                    sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
                    for (const auto& link : browserRenderer.getLinks()) {
                        if (link.bounds.contains(mousePos)) {
                            history.push(currentPage);
                            currentPage = "assets/sample_pages/" + link.target;
                            domTree = loadPage(currentPage);
                            break;
                        }
                    }
                }
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::BackSpace) {
                    if (!history.empty()) {
                        currentPage = history.top();
                        history.pop();
                        domTree = loadPage(currentPage);
                    }
                }
            }
        }

        // --- RENDERING PHASE ---
        if (currentMode == AppMode::IMAGE_VIEWER) {
            window.clear(sf::Color(30, 30, 30)); // Dark background for images
            if (imageLoaded) {
                window.draw(imageSprite);
            }
        } else {
            window.clear(sf::Color::White); // White background for browser
            browserRenderer.render(window, domTree);
        }

        window.display();
    }

    return 0;
}