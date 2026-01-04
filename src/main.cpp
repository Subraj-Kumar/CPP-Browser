#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <memory>
#include <string>

// Browser Modules
#include "file_loader/FileLoader.hpp"
#include "tokenizer/Tokenizer.hpp"
#include "dom/DOMBuilder.hpp"
#include "renderer/Renderer.hpp"

// Image Viewer Module (Day 1)
#include "image_loader/ImageLoader.hpp"

// Day 0: Define the modes for our application
enum class AppMode {
    BROWSER,
    IMAGE_VIEWER
};

int main() {
    // 1. Initialize Window
    sf::RenderWindow window(sf::VideoMode(900, 600), "C++ Mini Browser & Image Viewer");
    window.setFramerateLimit(60);

    // 2. Load Resources
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/font.ttf")) {
        std::cerr << "[ERROR] Font load failed." << std::endl;
    }

    // 3. Application State
    AppMode currentMode = AppMode::BROWSER;
    std::stack<std::string> history;
    std::string currentPage = "assets/sample_pages/index.html";
    
    // 4. Browser Pipeline setup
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

    // 5. Image Viewer Setup (Day 1 Testing)
    sf::Texture currentTexture;
    sf::Sprite imageSprite;
    bool imageLoaded = false;

    // --- MAIN LOOP ---
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Toggle Mode (Press 'I' for Image Viewer, 'B' for Browser)
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::I) {
                    currentMode = AppMode::IMAGE_VIEWER;
                    // Try to load a test image when entering mode
                    try {
                        currentTexture = ImageLoader::loadTexture("assets/images/test.jpg");
                        imageSprite.setTexture(currentTexture);
                        imageLoaded = true;
                        std::cout << "[MODE] Switched to Image Viewer" << std::endl;
                    } catch (const std::exception& e) {
                        std::cerr << e.what() << std::endl;
                    }
                }
                if (event.key.code == sf::Keyboard::B) {
                    currentMode = AppMode::BROWSER;
                    std::cout << "[MODE] Switched to Browser" << std::endl;
                }
            }

            // Browser-specific Input Handling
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
        window.clear(sf::Color::White);

        if (currentMode == AppMode::BROWSER) {
            browserRenderer.render(window, domTree);
        } 
        else if (currentMode == AppMode::IMAGE_VIEWER) {
            if (imageLoaded) {
                window.draw(imageSprite);
            }
        }

        window.display();
    }

    return 0;
}