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

// Define the two distinct modes of the application
enum class AppMode { BROWSER, IMAGE_VIEWER };

int main() {
    // 1. Initialize the SFML Window
    sf::RenderWindow window(sf::VideoMode(900, 600), "C++ Mini Browser & Image Viewer");
    window.setFramerateLimit(60);

    // 2. Load Global Resources
    sf::Font font;
    if (!font.loadFromFile("assets/fonts/font.ttf")) {
        std::cerr << "[ERROR] Font load failed. Check assets/fonts/font.ttf" << std::endl;
    }

    // 3. Application State Management
    AppMode currentMode = AppMode::BROWSER;
    
    // Browser logic components
    std::stack<std::string> history; // History stack for back-navigation
    std::string currentPage = "assets/sample_pages/index.html";
    
    // Lambda to handle the browser's loading pipeline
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

    // Image Viewer Component
    ImageViewer imageViewer;

    // 4. The Unified Event Loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            // GLOBAL KEYBOARD HANDLING
            if (event.type == sf::Event::KeyPressed) {
                // Switch to Image Viewer Mode
                if (event.key.code == sf::Keyboard::I) {
                    currentMode = AppMode::IMAGE_VIEWER;
                    imageViewer.loadFromDirectory("assets/images", window);
                    std::cout << "[MODE] Switched to Image Viewer" << std::endl;
                }
                // Switch back to Browser Mode
                if (event.key.code == sf::Keyboard::B) {
                    currentMode = AppMode::BROWSER;
                    std::cout << "[MODE] Switched to Browser" << std::endl;
                }
            }

            // WINDOW RESIZE HANDLING
            if (event.type == sf::Event::Resized) {
                sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
                window.setView(sf::View(visibleArea));
                
                // Update Image Viewer scaling if active
                if (currentMode == AppMode::IMAGE_VIEWER) {
                    imageViewer.onResize(window);
                }
            }

            // MODE-SPECIFIC INPUT HANDLING
            if (currentMode == AppMode::BROWSER) {
                // Handle link clicks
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
                // Handle backspace navigation
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::BackSpace) {
                    if (!history.empty()) {
                        currentPage = history.top();
                        history.pop();
                        domTree = loadPage(currentPage);
                    }
                }
            } 
            else if (currentMode == AppMode::IMAGE_VIEWER) {
                // Handle arrow key navigation
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Right) {
                        imageViewer.next(window);
                    }
                    else if (event.key.code == sf::Keyboard::Left) {
                        imageViewer.previous(window);
                    }
                }
            }
        }

        // 5. THE RENDERING PHASE
        if (currentMode == AppMode::IMAGE_VIEWER) {
            window.clear(sf::Color(30, 30, 30)); // Dark mode for images
            imageViewer.render(window);
        } else {
            window.clear(sf::Color::White); // Light mode for browser
            browserRenderer.render(window, domTree);
        }

        window.display();
    }

    return 0;
}