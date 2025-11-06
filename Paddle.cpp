#include "paddle.hpp"

Paddle::Paddle(float x, float y, float width, float height, float speed)
    : speed(speed)
{
    shape.setSize(sf::Vector2f(width, height));
    shape.setFillColor(sf::Color::White);
    shape.setPosition(sf::Vector2f(x, y));
}

void Paddle::moveUp() { shape.move(sf::Vector2f(0.f, -speed)); }
void Paddle::moveDown() { shape.move(sf::Vector2f(0.f, speed)); }

void Paddle::updateBounds(float windowHeight)
{
    sf::Vector2f pos = shape.getPosition();
    sf::Vector2f size = shape.getSize();
    if (pos.y < 0.f) pos.y = 0.f;
    if (pos.y + size.y > windowHeight) pos.y = windowHeight - size.y;
    shape.setPosition(pos);
}

void Paddle::draw(sf::RenderWindow& window) const
{
    window.draw(shape);
}

sf::FloatRect Paddle::getGlobalBounds() const
{
    return shape.getGlobalBounds();
}
