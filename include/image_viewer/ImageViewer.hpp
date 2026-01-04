#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class ImageViewer {
public:
    ImageViewer();

    void loadFromDirectory(const std::string& dir, sf::RenderWindow& window);
    void next(sf::RenderWindow& window);
    void previous(sf::RenderWindow& window);

    void onResize(sf::RenderWindow& window);
    void render(sf::RenderWindow& window);

    bool hasImages() const;

private:
    std::vector<std::string> imagePaths;
    int currentIndex;

    sf::Texture texture;
    sf::Sprite sprite;
    bool imageLoaded;

    void loadCurrent(sf::RenderWindow& window);
    void fitToWindow(sf::RenderWindow& window);
};