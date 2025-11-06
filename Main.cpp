#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include "paddle.hpp"
#include "ball.hpp"

enum class GameState { Menu, Playing, GameOver };

int main()
{
    const float windowWidth = 800.f;
    const float windowHeight = 600.f;

    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(windowWidth, windowHeight)), "Pong - Menu");
    window.setFramerateLimit(60);

    GameState state = GameState::Menu;

    // --- MENU ---
    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        std::cerr << "Impossible de charger la police.\n";
        return -1;
    }

    sf::Text title(font, "PONG");
    title.setCharacterSize(64);
    title.setFillColor(sf::Color::White);
    title.setPosition(sf::Vector2f(320.f, 150.f));

    sf::RectangleShape playButton(sf::Vector2f(200.f, 60.f));
    playButton.setFillColor(sf::Color(100, 200, 100));
    playButton.setPosition(sf::Vector2f(300.f, 350.f));

    sf::Text playText(font, "PLAY");
    playText.setCharacterSize(32);
    playText.setFillColor(sf::Color::Black);
    playText.setPosition(sf::Vector2f(360.f, 360.f));

    // --- JEU ---
    Paddle leftPaddle(50.f, 250.f);
    Paddle rightPaddle(730.f, 250.f);
    Ball ball;

    // Bordures visibles
    sf::RectangleShape topWall(sf::Vector2f(windowWidth, 5.f));
    topWall.setFillColor(sf::Color::Black);
    topWall.setPosition({ 0.f, 0.f });

    sf::RectangleShape bottomWall(sf::Vector2f(windowWidth, 5.f));
    bottomWall.setFillColor(sf::Color::Black);
    bottomWall.setPosition({ 0.f, windowHeight - 5.f });

    // --- SCORE ---
    int leftScore = 0;
    int rightScore = 0;

    sf::Text leftScoreText(font, "0");
    leftScoreText.setCharacterSize(32);
    leftScoreText.setFillColor(sf::Color::White);
    leftScoreText.setPosition(sf::Vector2f(250.f, 10.f));

    sf::Text rightScoreText(font, "0");
    rightScoreText.setCharacterSize(32);
    rightScoreText.setFillColor(sf::Color::White);
    rightScoreText.setPosition(sf::Vector2f(520.f, 10.f));

    // Texte gagnant
    sf::Text winnerText(font, "");
    winnerText.setCharacterSize(48);
    winnerText.setFillColor(sf::Color::Yellow);
    winnerText.setPosition(sf::Vector2f(200.f, 150.f));

    // --- BOUTONS GAME OVER ---
    sf::RectangleShape replayButton(sf::Vector2f(200.f, 60.f));
    replayButton.setFillColor(sf::Color(100, 200, 100));
    replayButton.setPosition(sf::Vector2f(300.f, 300.f));

    sf::Text replayText(font, "REJOUER");
    replayText.setCharacterSize(32);
    replayText.setFillColor(sf::Color::Black);
    replayText.setPosition(sf::Vector2f(310.f, 315.f));

    sf::RectangleShape quitButton(sf::Vector2f(200.f, 60.f));
    quitButton.setFillColor(sf::Color(200, 100, 100));
    quitButton.setPosition(sf::Vector2f(300.f, 400.f));

    sf::Text quitText(font, "QUITTER");
    quitText.setCharacterSize(32);
    quitText.setFillColor(sf::Color::Black);
    quitText.setPosition(sf::Vector2f(320.f, 415.f));

    while (window.isOpen())
    {
        while (std::optional<sf::Event> event = window.pollEvent())
        {
            if (!event) break;
            if (event->is<sf::Event::Closed>()) window.close();

            // --- MENU ---
            if (state == GameState::Menu && event->is<sf::Event::MouseButtonPressed>())
            {
                if (auto mouse = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mouse->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f mousePos = window.mapPixelToCoords(mouse->position);
                        if (playButton.getGlobalBounds().contains(mousePos))
                        {
                            state = GameState::Playing;
                            window.setTitle("Pong - Jeu");
                        }
                    }
                }
            }

            // --- GAME OVER ---
            if (state == GameState::GameOver && event->is<sf::Event::MouseButtonPressed>())
            {
                if (auto mouse = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mouse->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f mousePos = window.mapPixelToCoords(mouse->position);
                        if (replayButton.getGlobalBounds().contains(mousePos))
                        {
                            // Reset scores, positions et état
                            leftScore = 0;
                            rightScore = 0;
                            leftScoreText.setString("0");
                            rightScoreText.setString("0");
                            ball.reset();
                            leftPaddle = Paddle(50.f, 250.f);
                            rightPaddle = Paddle(730.f, 250.f);
                            state = GameState::Playing;
                        }
                        else if (quitButton.getGlobalBounds().contains(mousePos))
                        {
                            window.close();
                        }
                    }
                }
            }
        }

        // --- LOGIQUE JEU ---
        if (state == GameState::Playing)
        {
            // Contrôles paddles
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))       leftPaddle.moveUp();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))       leftPaddle.moveDown();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))      rightPaddle.moveUp();
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))    rightPaddle.moveDown();

            leftPaddle.updateBounds(windowHeight);
            rightPaddle.updateBounds(windowHeight);

            ball.update(windowWidth, windowHeight,
                leftPaddle.getGlobalBounds(),
                rightPaddle.getGlobalBounds());

            // --- SCORE ET RESPAWN ---
            auto ballBounds = ball.getGlobalBounds();
            if (ballBounds.position.x + ballBounds.size.x > windowWidth)
            {
                leftScore++;
                leftScoreText.setString(std::to_string(leftScore));
                ball.reset();
            }
            else if (ballBounds.position.x < 0.f)
            {
                rightScore++;
                rightScoreText.setString(std::to_string(rightScore));
                ball.reset();
            }

            // --- VÉRIFICATION VAINQUEUR ---
            const int winningScore = 11;
            if ((leftScore >= winningScore && leftScore - rightScore >= 2))
            {
                winnerText.setString("Joueur Gauche Gagne !");
                state = GameState::GameOver;
            }
            else if ((rightScore >= winningScore && rightScore - leftScore >= 2))
            {
                winnerText.setString("Joueur Droite Gagne !");
                state = GameState::GameOver;
            }
        }

        // --- AFFICHAGE ---
        window.clear(sf::Color::Black);

        if (state == GameState::Menu)
        {
            window.draw(title);
            window.draw(playButton);
            window.draw(playText);
        }
        else if (state == GameState::Playing)
        {
            window.draw(topWall);
            window.draw(bottomWall);
            leftPaddle.draw(window);
            rightPaddle.draw(window);
            ball.draw(window);

            window.draw(leftScoreText);
            window.draw(rightScoreText);
        }
        else if (state == GameState::GameOver)
        {
            window.draw(winnerText);
            window.draw(replayButton);
            window.draw(replayText);
            window.draw(quitButton);
            window.draw(quitText);
        }

        window.display();
    }

    return 0;
}
