#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class ImageViewer {
public:
    ImageViewer();

    void loadImage(const std::string& path, sf::RenderWindow& window);
    void onResize(sf::RenderWindow& window);
    void render(sf::RenderWindow& window);

    bool hasImage() const;

private:
    sf::Texture texture;
    sf::Sprite sprite;
    bool imageLoaded;

    void fitToWindow(sf::RenderWindow& window);
};