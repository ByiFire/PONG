#pragma once
#include <SFML/Graphics.hpp>

class Paddle
{
private:
    sf::RectangleShape shape;
    float speed;

public:
    Paddle(float x, float y, float width = 20.f, float height = 100.f, float speed = 5.f);

    void moveUp();
    void moveDown();
    void updateBounds(float windowHeight);

    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getGlobalBounds() const;
};
