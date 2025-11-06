#include "ball.hpp"
#include <random>

Ball::Ball(float radius)
    : radius(radius)
{
    shape.setRadius(radius);
    shape.setFillColor(sf::Color::White);
    shape.setPosition(sf::Vector2f(395.f, 295.f));

    // direction initiale aléatoire
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dir(-1, 1);

    int xDir = dir(gen);
    if (xDir == 0) xDir = 1;
    int yDir = dir(gen);
    if (yDir == 0) yDir = 1;

    velocity = sf::Vector2f(4.f * xDir, 4.f * yDir);
}

void Ball::update(float windowWidth, float windowHeight,
    const sf::FloatRect& leftPaddleBounds,
    const sf::FloatRect& rightPaddleBounds)
{
    shape.move(velocity);

    auto ballBounds = shape.getGlobalBounds();

    // rebond murs
    if (ballBounds.position.y <= 0.f)
    {
        velocity.y = std::abs(velocity.y);
    }
    else if (ballBounds.position.y + ballBounds.size.y >= windowHeight)
    {
        velocity.y = -std::abs(velocity.y);
    }

    // rebond raquettes
    if (ballBounds.findIntersection(leftPaddleBounds).has_value())
    {
        velocity.x = std::abs(velocity.x); // toujours vers la droite
        shape.setPosition(sf::Vector2f(leftPaddleBounds.position.x + leftPaddleBounds.size.x + 0.1f,
            ballBounds.position.y));
        velocity.x *= 1.05f; // accélération 5%
        velocity.y *= 1.05f;
    }
    else if (ballBounds.findIntersection(rightPaddleBounds).has_value())
    {
        velocity.x = -std::abs(velocity.x); // toujours vers la gauche
        shape.setPosition(sf::Vector2f(rightPaddleBounds.position.x - ballBounds.size.x - 0.1f,
            ballBounds.position.y));
        velocity.x *= 1.05f; // accélération 5%
        velocity.y *= 1.05f;
    }
}

void Ball::draw(sf::RenderWindow& window) const
{
    window.draw(shape);
}

sf::FloatRect Ball::getGlobalBounds() const
{
    return shape.getGlobalBounds();
}

void Ball::reset()
{
    shape.setPosition(sf::Vector2f(395.f, 295.f));

    // direction aléatoire
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dir(-1, 1);

    int xDir = dir(gen);
    if (xDir == 0) xDir = 1;
    int yDir = dir(gen);
    if (yDir == 0) yDir = 1;

    velocity = sf::Vector2f(4.f * xDir, 4.f * yDir);
}
