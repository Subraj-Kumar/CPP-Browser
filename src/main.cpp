#include <SFML/Graphics.hpp>
#include <iostream>
#include <stack>
#include <memory>
#include <string>

// Browser & Shared Modules
#include "file_loader/FileLoader.hpp"
#include "tokenizer/Tokenizer.hpp"
#include "dom/DOMBuilder.hpp"
#include "renderer/Renderer.hpp"

// Image Viewer Modules
#include "image_viewer/ImageViewer.hpp"

enum class AppMode { BROWSER, IMAGE_VIEWER };

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 600), "C++ Mini Browser & Image Viewer");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("assets/fonts/font.ttf")) {
        std::cerr << "[ERROR] Font load failed." << std::endl;
    }

    // --- Application State ---
    AppMode currentMode = AppMode::BROWSER;
    
    // Browser logic components
    std::stack<std::string> history;
    std::string currentPage = "assets/sample_pages/index.html";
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

    // --- NEW: Image Viewer Component ---
    ImageViewer imageViewer;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // Handle Mode Switching
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::I) {
                    currentMode = AppMode::IMAGE_VIEWER;
                    try {
                        // All loading and scaling logic is now hidden inside the class
                        imageViewer.loadImage("assets/images/test.jpg", window);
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

            // Handle Window Resize
            if (event.type == sf::Event::Resized) {
                sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
                window.setView(sf::View(visibleArea));
                
                // Tell the image viewer to re-calculate scaling
                if (currentMode == AppMode::IMAGE_VIEWER) {
                    imageViewer.onResize(window);
                }
            }

            // --- Browser Specific Inputs ---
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
            window.clear(sf::Color(30, 30, 30));
            imageViewer.render(window); // Clean and simple
        } else {
            window.clear(sf::Color::White);
            browserRenderer.render(window, domTree);
        }

        window.display();
    }

    return 0;
}