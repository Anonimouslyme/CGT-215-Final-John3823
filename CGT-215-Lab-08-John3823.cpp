

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFPhysics.h>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cmath>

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

// Player upgrades
struct PlayerUpgrades
{
    int biggerPaddle = 0;
};

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    // --------------------------------------------------
    // CREATE GAME WINDOW
    // --------------------------------------------------

    sf::RenderWindow window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "Pong - Power Up Edition"
    );

    window.setFramerateLimit(60);

    // --------------------------------------------------
    // LOAD SOUND EFFECTS
    // --------------------------------------------------

    sf::SoundBuffer wallBuffer;
    sf::SoundBuffer paddleBuffer;
    sf::SoundBuffer goalBuffer;

    if (!wallBuffer.loadFromFile("Wall.wav"))
    {
        cout << "Error loading Wall.wav!" << endl;
        return 1;
    }

    if (!paddleBuffer.loadFromFile("Paddle.wav"))
    {
        cout << "Error loading Paddle.wav!" << endl;
        return 1;
    }

    if (!goalBuffer.loadFromFile("Goal.wav"))
    {
        cout << "Error loading Goal.wav!" << endl;
        return 1;
    }

    sf::Sound wallSound;
    sf::Sound paddleSound;
    sf::Sound goalSound;

    wallSound.setBuffer(wallBuffer);
    paddleSound.setBuffer(paddleBuffer);
    goalSound.setBuffer(goalBuffer);

    wallSound.setVolume(60);
    paddleSound.setVolume(60);
    goalSound.setVolume(80);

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

    player1Paddle.setPosition(
        30,
        WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2
    );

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

    int ballSpeedUpgrades = 0;
    int ballShrinkUpgrades = 0;

    PlayerUpgrades player1Upgrades;
    PlayerUpgrades player2Upgrades;

    int losingPlayer = 0;

    GameState gameState = Playing;

    float ballVelocityX = BALL_SPEED;
    float ballVelocityY = BALL_SPEED;

    // Track paddle collisions
    bool player1WasColliding = false;
    bool player2WasColliding = false;

    // --------------------------------------------------
    // RESET BALL
    // --------------------------------------------------

    auto resetBall = [&]()
        {
            ball.setRadius(
                max(2.0f, BALL_SIZE / 2 - ballShrinkUpgrades * 1.5f)
            );

            ball.setPosition(
                WINDOW_WIDTH / 2 - ball.getRadius(),
                WINDOW_HEIGHT / 2 - ball.getRadius()
            );

            float currentSpeed =
                BALL_SPEED + ballSpeedUpgrades * 1.5f;

            if (rand() % 2 == 0)
            {
                ballVelocityX = currentSpeed;
            }
            else
            {
                ballVelocityX = -currentSpeed;
            }

            if (rand() % 2 == 0)
            {
                ballVelocityY = currentSpeed;
            }
            else
            {
                ballVelocityY = -currentSpeed;
            }

            // Reset collision tracking
            player1WasColliding = false;
            player2WasColliding = false;
        };

    // --------------------------------------------------
    // UPDATE PADDLE SIZES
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
    // RESET MATCH
    // --------------------------------------------------

    auto resetMatch = [&]()
        {
            player1Score = 0;
            player2Score = 0;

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

    updatePaddleSizes();
    resetMatch();

    // --------------------------------------------------
    // MAIN GAME LOOP
    // --------------------------------------------------

    while (window.isOpen())
    {
        sf::Event event;

        // Handle events
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            // Power-up selection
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

                if (selectedPowerUp != -1)
                {
                    if (selectedPowerUp == 1)
                    {
                        ballSpeedUpgrades++;
                    }
                    else if (selectedPowerUp == 2)
                    {
                        ballShrinkUpgrades++;
                    }
                    else if (selectedPowerUp == 3)
                    {
                        if (losingPlayer == 1)
                        {
                            player1Upgrades.biggerPaddle++;
                        }
                        else
                        {
                            player2Upgrades.biggerPaddle++;
                        }
                    }

                    updatePaddleSizes();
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
            // Player 1: W and S
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            {
                player1Paddle.move(0, -PADDLE_SPEED);
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            {
                player1Paddle.move(0, PADDLE_SPEED);
            }

            // Player 2: Up and Down
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            {
                player2Paddle.move(0, -PADDLE_SPEED);
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            {
                player2Paddle.move(0, PADDLE_SPEED);
            }

            // Keep paddles inside window
            if (player1Paddle.getPosition().y < 0)
            {
                player1Paddle.setPosition(30, 0);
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

            // --------------------------------------------------
            // WALL COLLISIONS
            // --------------------------------------------------

            if (ball.getPosition().y <= 0)
            {
                ballVelocityY = abs(ballVelocityY);
                wallSound.play();
            }

            if (ball.getPosition().y +
                ball.getGlobalBounds().height >= WINDOW_HEIGHT)
            {
                ballVelocityY = -abs(ballVelocityY);
                wallSound.play();
            }

            // --------------------------------------------------
            // PADDLE COLLISIONS
            // --------------------------------------------------

            bool player1Collision =
                ball.getGlobalBounds().intersects(
                    player1Paddle.getGlobalBounds()
                );

            bool player2Collision =
                ball.getGlobalBounds().intersects(
                    player2Paddle.getGlobalBounds()
                );

            if (player1Collision && !player1WasColliding)
            {
                ballVelocityX = abs(ballVelocityX);
                paddleSound.play();
            }

            if (player2Collision && !player2WasColliding)
            {
                ballVelocityX = -abs(ballVelocityX);
                paddleSound.play();
            }

            player1WasColliding = player1Collision;
            player2WasColliding = player2Collision;

            // --------------------------------------------------
            // SCORING
            // --------------------------------------------------

            // Player 2 scores
            if (ball.getPosition().x +
                ball.getGlobalBounds().width < 0)
            {
                player2Score++;

                goalSound.play();

                resetBall();
            }

            // Player 1 scores
            if (ball.getPosition().x > WINDOW_WIDTH)
            {
                player1Score++;

                goalSound.play();

                resetBall();
            }

            // --------------------------------------------------
            // CHECK MATCH WINNER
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

        // Center dividing line
        sf::RectangleShape centerLine(
            sf::Vector2f(3, WINDOW_HEIGHT)
        );

        centerLine.setPosition(
            WINDOW_WIDTH / 2 - 1.5f, 0
        );

        centerLine.setFillColor(
            sf::Color(100, 100, 100)
        );

        window.draw(centerLine);

        // Draw paddles
        window.draw(player1Paddle);
        window.draw(player2Paddle);

        if (gameState == Playing)
        {
            window.draw(ball);
        }

        // --------------------------------------------------
        // SCORE AND MATCH DISPLAY
        // --------------------------------------------------

        static sf::Font font;
        static bool fontLoaded =
            font.loadFromFile("arial.ttf");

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
            window.close();
        }

        window.display();
    }

    return 0;
}
