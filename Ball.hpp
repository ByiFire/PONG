#pragma once
#include <SFML/Graphics.hpp>

class Ball
{
private:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float radius;

public:
    Ball(float radius = 10.f);

    void update(float windowWidth, float windowHeight,
        const sf::FloatRect& leftPaddle, const sf::FloatRect& rightPaddle);

    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getGlobalBounds() const;

    void reset(); // <-- Nouvelle méthode pour respawn
};
