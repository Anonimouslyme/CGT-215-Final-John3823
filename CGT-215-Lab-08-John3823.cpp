// CGT-215-Lab-08-John3823.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
#include <vector>

using namespace std;

// Window dimensions
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Paddle settings
const float PADDLE_WIDTH = 15.0f;
const float PADDLE_HEIGHT = 100.0f;
const float PADDLE_SPEED = 6.0f;

// Ball settings
const float BALL_SIZE = 15.0f;
const float BALL_SPEED = 5.0f;

// Match settings
const int POINTS_TO_WIN = 3;
const int MATCHES_TO_WIN = 3;

// Game states
enum GameState
{
    Playing,
    PowerUpSelection,
    GameOver
};

// Power-up types
enum PowerUp
{
    FasterBall,
    SmallerBall,
    BiggerPaddle
};

// Stores the power-ups each player has collected
struct PlayerUpgrades
{
    int biggerPaddle = 0;
};

// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------

int main()
{
    // Create the game window
    sf::RenderWindow window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "Pong - Power Up Edition"
    );

    window.setFramerateLimit(60);

    // --------------------------------------------------
    // CREATE PADDLES
    // --------------------------------------------------

    sf::RectangleShape player1Paddle(
        sf::Vector2f(PADDLE_WIDTH, PADDLE_HEIGHT)
    );

    sf::RectangleShape player2Paddle(
        sf::Vector2f(PADDLE_WIDTH, PADDLE_HEIGHT)
    );

    player1Paddle.setFillColor(sf::Color::White);
    player2Paddle.setFillColor(sf::Color::White);

    // Position paddles on opposite sides
    player1Paddle.setPosition(30, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2);
    player2Paddle.setPosition(
        WINDOW_WIDTH - 30 - PADDLE_WIDTH,
        WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2
    );

    // --------------------------------------------------
    // CREATE BALL
    // --------------------------------------------------

    sf::CircleShape ball(BALL_SIZE / 2);

    ball.setFillColor(sf::Color::White);

    // --------------------------------------------------
    // GAME VARIABLES
    // --------------------------------------------------

    int player1Score = 0;
    int player2Score = 0;

    int player1Matches = 0;
    int player2Matches = 0;

    // Number of times the ball speed and size upgrades
    // have been selected.
    int ballSpeedUpgrades = 0;
    int ballShrinkUpgrades = 0;

    // Number of paddle upgrades for each player
    PlayerUpgrades player1Upgrades;
    PlayerUpgrades player2Upgrades;

    // The player who lost the previous match
    int losingPlayer = 0;

    // Current game state
    GameState gameState = Playing;

    // Ball movement
    float ballVelocityX = BALL_SPEED;
    float ballVelocityY = BALL_SPEED;

    // --------------------------------------------------
    // HELPER FUNCTION: RESET BALL
    // --------------------------------------------------

    auto resetBall = [&]()
        {
            ball.setRadius(
                max(2.0f, BALL_SIZE / 2 - ballShrinkUpgrades * 1.5f)
            );

            // Recenter the ball
            ball.setPosition(
                WINDOW_WIDTH / 2 - ball.getRadius(),
                WINDOW_HEIGHT / 2 - ball.getRadius()
            );

            // Calculate current ball speed using upgrades
            float currentSpeed = BALL_SPEED + ballSpeedUpgrades * 1.5f;

            // Alternate the direction after each point
            if (player1Score + player2Score == 0)
            {
                ballVelocityX = currentSpeed;
            }

            ballVelocityY = currentSpeed;

            // Alternate horizontal direction
            if (rand() % 2 == 0)
            {
                ballVelocityX = currentSpeed;
            }
            else
            {
                ballVelocityX = -currentSpeed;
            }

            // Randomize vertical direction
            if (rand() % 2 == 0)
            {
                ballVelocityY = currentSpeed;
            }
            else
            {
                ballVelocityY = -currentSpeed;
            }
        };

    // --------------------------------------------------
    // HELPER FUNCTION: UPDATE PADDLE SIZE
    // --------------------------------------------------

    auto updatePaddleSizes = [&]()
        {
            float p1Height =
                PADDLE_HEIGHT + player1Upgrades.biggerPaddle * 20.0f;

            float p2Height =
                PADDLE_HEIGHT + player2Upgrades.biggerPaddle * 20.0f;

            player1Paddle.setSize(
                sf::Vector2f(PADDLE_WIDTH, p1Height)
            );

            player2Paddle.setSize(
                sf::Vector2f(PADDLE_WIDTH, p2Height)
            );
        };

    // --------------------------------------------------
    // HELPER FUNCTION: RESET MATCH
    // --------------------------------------------------

    auto resetMatch = [&]()
        {
            player1Score = 0;
            player2Score = 0;

            // Reset paddle positions
            player1Paddle.setPosition(
                30,
                WINDOW_HEIGHT / 2 - player1Paddle.getSize().y / 2
            );

            player2Paddle.setPosition(
                WINDOW_WIDTH - 30 - PADDLE_WIDTH,
                WINDOW_HEIGHT / 2 - player2Paddle.getSize().y / 2
            );

            resetBall();
        };

    // Start the first match
    updatePaddleSizes();
    resetMatch();

    // --------------------------------------------------
    // MAIN GAME LOOP
    // --------------------------------------------------

    while (window.isOpen())
    {
        sf::Event event;

        // Handle window events and power-up selection
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            // Only accept number keys during power-up selection
            if (gameState == PowerUpSelection &&
                event.type == sf::Event::KeyPressed)
            {
                int selectedPowerUp = -1;

                if (event.key.code == sf::Keyboard::Num1)
                    selectedPowerUp = 1;

                if (event.key.code == sf::Keyboard::Num2)
                    selectedPowerUp = 2;

                if (event.key.code == sf::Keyboard::Num3)
                    selectedPowerUp = 3;

                // Apply the selected power-up
                if (selectedPowerUp != -1)
                {
                    if (selectedPowerUp == 1)
                    {
                        // Faster ball affects both players
                        ballSpeedUpgrades++;
                    }

                    else if (selectedPowerUp == 2)
                    {
                        // Smaller ball affects both players
                        ballShrinkUpgrades++;
                    }

                    else if (selectedPowerUp == 3)
                    {
                        // Bigger paddle affects the player
                        // who selected the power-up.
                        if (losingPlayer == 1)
                        {
                            player1Upgrades.biggerPaddle++;
                        }
                        else
                        {
                            player2Upgrades.biggerPaddle++;
                        }
                    }

                    // Update paddle sizes after upgrades
                    updatePaddleSizes();

                    // Start the next match
                    resetMatch();

                    gameState = Playing;
                }
            }
        }

        // --------------------------------------------------
        // PLAYER MOVEMENT
        // --------------------------------------------------

        if (gameState == Playing)
        {
            // Player 1 controls: W and S
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            {
                player1Paddle.move(0, -PADDLE_SPEED);
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            {
                player1Paddle.move(0, PADDLE_SPEED);
            }

            // Player 2 controls: Up and Down arrows
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            {
                player2Paddle.move(0, -PADDLE_SPEED);
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            {
                player2Paddle.move(0, PADDLE_SPEED);
            }

            // Keep paddles inside the window
            if (player1Paddle.getPosition().y < 0)
            {
                player1Paddle.setPosition(
                    30, 0
                );
            }

            if (player1Paddle.getPosition().y +
                player1Paddle.getSize().y > WINDOW_HEIGHT)
            {
                player1Paddle.setPosition(
                    30,
                    WINDOW_HEIGHT - player1Paddle.getSize().y
                );
            }

            if (player2Paddle.getPosition().y < 0)
            {
                player2Paddle.setPosition(
                    WINDOW_WIDTH - 30 - PADDLE_WIDTH, 0
                );
            }

            if (player2Paddle.getPosition().y +
                player2Paddle.getSize().y > WINDOW_HEIGHT)
            {
                player2Paddle.setPosition(
                    WINDOW_WIDTH - 30 - PADDLE_WIDTH,
                    WINDOW_HEIGHT - player2Paddle.getSize().y
                );
            }

            // --------------------------------------------------
            // BALL MOVEMENT
            // --------------------------------------------------

            ball.move(ballVelocityX, ballVelocityY);

            // Bounce off top and bottom walls
            if (ball.getPosition().y <= 0)
            {
                ballVelocityY = abs(ballVelocityY);
            }

            if (ball.getPosition().y +
                ball.getGlobalBounds().height >= WINDOW_HEIGHT)
            {
                ballVelocityY = -abs(ballVelocityY);
            }

            // --------------------------------------------------
            // PADDLE COLLISIONS
            // --------------------------------------------------

            if (ball.getGlobalBounds().intersects(
                player1Paddle.getGlobalBounds()))
            {
                ballVelocityX = abs(ballVelocityX);
            }

            if (ball.getGlobalBounds().intersects(
                player2Paddle.getGlobalBounds()))
            {
                ballVelocityX = -abs(ballVelocityX);
            }

            // --------------------------------------------------
            // SCORING
            // --------------------------------------------------

            // Player 2 scores when ball goes past player 1
            if (ball.getPosition().x + ball.getGlobalBounds().width < 0)
            {
                player2Score++;
                resetBall();
            }

            // Player 1 scores when ball goes past player 2
            if (ball.getPosition().x > WINDOW_WIDTH)
            {
                player1Score++;
                resetBall();
            }

            // --------------------------------------------------
            // CHECK IF MATCH IS OVER
            // --------------------------------------------------

            if (player1Score >= POINTS_TO_WIN)
            {
                player1Matches++;

                if (player1Matches >= MATCHES_TO_WIN)
                {
                    gameState = GameOver;
                }
                else
                {
                    losingPlayer = 2;
                    gameState = PowerUpSelection;
                }
            }

            else if (player2Score >= POINTS_TO_WIN)
            {
                player2Matches++;

                if (player2Matches >= MATCHES_TO_WIN)
                {
                    gameState = GameOver;
                }
                else
                {
                    losingPlayer = 1;
                    gameState = PowerUpSelection;
                }
            }
        }

        // --------------------------------------------------
        // DRAW EVERYTHING
        // --------------------------------------------------

        window.clear(sf::Color::Black);

        // Draw center dividing line
        sf::RectangleShape centerLine(
            sf::Vector2f(3, WINDOW_HEIGHT)
        );

        centerLine.setPosition(
            WINDOW_WIDTH / 2 - 1.5f, 0
        );

        centerLine.setFillColor(sf::Color(100, 100, 100));

        window.draw(centerLine);

        // Draw paddles and ball
        window.draw(player1Paddle);
        window.draw(player2Paddle);

        if (gameState == Playing)
        {
            window.draw(ball);
        }

        // --------------------------------------------------
        // DISPLAY SCORE AND MATCHES
        // --------------------------------------------------

        // NOTE:
        // A font file named arial.ttf must be in your
        // project's working directory.

        static sf::Font font;
        static bool fontLoaded = font.loadFromFile("arial.ttf");

        if (fontLoaded)
        {
            sf::Text scoreText;
            scoreText.setFont(font);
            scoreText.setCharacterSize(30);
            scoreText.setFillColor(sf::Color::White);

            scoreText.setString(
                to_string(player1Score) + "     " +
                to_string(player2Score)
            );

            scoreText.setPosition(
                WINDOW_WIDTH / 2 - 65, 20
            );

            window.draw(scoreText);

            sf::Text matchText;
            matchText.setFont(font);
            matchText.setCharacterSize(20);
            matchText.setFillColor(sf::Color::White);

            matchText.setString(
                "Matches: " + to_string(player1Matches) +
                " - " + to_string(player2Matches)
            );

            matchText.setPosition(
                WINDOW_WIDTH / 2 - 85, 65
            );

            window.draw(matchText);

            // --------------------------------------------------
            // POWER-UP SELECTION SCREEN
            // --------------------------------------------------

            if (gameState == PowerUpSelection)
            {
                sf::Text selectionText;
                selectionText.setFont(font);
                selectionText.setCharacterSize(25);
                selectionText.setFillColor(sf::Color::Yellow);

                selectionText.setString(
                    "Player " + to_string(losingPlayer) +
                    " lost! Choose a Power-Up:\n\n"
                    "1 - Faster Ball\n"
                    "2 - Smaller Ball\n"
                    "3 - Bigger Paddle\n\n"
                    "Press 1, 2, or 3"
                );

                selectionText.setPosition(180, 180);

                window.draw(selectionText);
            }
        }

        // --------------------------------------------------
        // GAME OVER
        // --------------------------------------------------

        if (gameState == GameOver)
        {
            // Close the program when a player wins
            window.close();
        }

        window.display();
    }

    return 0;
}
