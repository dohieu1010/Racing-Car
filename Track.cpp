#include "Track.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>

// Constructor
Track::Track(double width, double height, const std::string &backgroundPath)
    : screenWidth(width), screenHeight(height), background1Y(0), background2Y(-600),
      backgroundSpeed(0.1), leftBorder(140), rightBorder(660), topBorder(0), bottomBorder(600)
{

    // Load background texture
    if (!backgroundTexture.loadFromFile(backgroundPath))
    {
        throw std::runtime_error("Failed to load background texture: " + backgroundPath);
    }

    background1.setTexture(backgroundTexture);
    background2.setTexture(backgroundTexture);
    background1.setPosition(0, background1Y);
    background2.setPosition(0, background2Y);
}

// Destructor
Track::~Track()
{
    gameSound.stop();
}

// Load all resources
bool Track::loadResources()
{
    try
    {
        // Load font
        if (!gameFont.loadFromFile("font/xirod.ttf"))
        {
            std::cerr << "Warning: Failed to load font" << std::endl;
            return false;
        }

        // Load game sound
        if (!gameSoundBuffer.loadFromFile("sound/game.wav"))
        {
            std::cerr << "Warning: Failed to load game sound" << std::endl;
        }
        else
        {
            gameSound.setBuffer(gameSoundBuffer);
            gameSound.setLoop(true);
        }

        // Load crash sound
        if (!crashSoundBuffer.loadFromFile("sound/crash.wav"))
        {
            std::cerr << "Warning: Failed to load crash sound" << std::endl;
        }
        else
        {
            crashSound.setBuffer(crashSoundBuffer);
        }

        // Load game over texture
        if (!gameOverTexture.loadFromFile("cars/over.png"))
        {
            std::cerr << "Warning: Failed to load game over texture" << std::endl;
        }
        else
        {
            gameOverSprite.setTexture(gameOverTexture);
        }

        return true;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error loading resources: " << e.what() << std::endl;
        return false;
    }
}

// Setup track boundaries
void Track::setupBorders(int left, int right, int top, int bottom)
{
    leftBorder = left;
    rightBorder = right;
    topBorder = top;
    bottomBorder = bottom;
}

// Update scrolling background
void Track::updateBackground()
{
    background1Y += backgroundSpeed;
    background2Y += backgroundSpeed;

    if (background2Y > 0)
    {
        background1Y = 0;
        background2Y = background1Y - 500;
    }

    background1.setPosition(0, background1Y);
    background2.setPosition(0, background2Y);
}

// Draw background
void Track::drawBackground(RenderWindow &window)
{
    window.draw(background1);
    window.draw(background2);
}

// Audio methods
void Track::playGameMusic()
{
    gameSound.play();
}

void Track::stopGameMusic()
{
    gameSound.stop();
}

void Track::playCrashSound()
{
    crashSound.play();
}

// Collision detection between two cars
bool Track::checkCollision(const Car &car1, const Car &car2) const
{
    return car1.checkCollision(car2);
}

// Draw score
void Track::drawScore(RenderWindow &window, int score)
{
    std::string scoreText = "SCORE: " + std::to_string(score);
    Text text(scoreText, gameFont, 15);
    text.setPosition(5, 0);
    text.setFillColor(Color::White);
    window.draw(text);
}

// Draw game over screen
void Track::drawGameOver(RenderWindow &window, int finalScore)
{
    window.clear();
    window.draw(gameOverSprite);

    std::string scoreText = "YOUR SCORE: " + std::to_string(finalScore);
    Text text(scoreText, gameFont, 30);
    text.setPosition(210, 450);
    text.setFillColor(Color::White);
    window.draw(text);

    window.display();
}

// Get random X position within track bounds
int Track::getRandomX() const
{
    static bool initialized = false;
    if (!initialized)
    {
        srand(time(NULL));
        initialized = true;
    }

    int result = leftBorder + rand() % (rightBorder - leftBorder + 1);
    result = (result / 10) * 10; // Align to grid
    return result;
}

// Load configuration from JSON file
bool Track::loadConfig(const std::string &configPath)
{
    try
    {
        std::ifstream file(configPath);
        if (!file.is_open())
        {
            std::cerr << "Could not open config file: " << configPath << std::endl;
            return false;
        }

        std::string line;
        while (std::getline(file, line))
        {
            // Simple JSON-like parsing (basic implementation)
            if (line.find("\"leftBorder\"") != std::string::npos)
            {
                size_t pos = line.find(":");
                if (pos != std::string::npos)
                {
                    leftBorder = std::stoi(line.substr(pos + 1));
                }
            }
            else if (line.find("\"rightBorder\"") != std::string::npos)
            {
                size_t pos = line.find(":");
                if (pos != std::string::npos)
                {
                    rightBorder = std::stoi(line.substr(pos + 1));
                }
            }
            else if (line.find("\"backgroundSpeed\"") != std::string::npos)
            {
                size_t pos = line.find(":");
                if (pos != std::string::npos)
                {
                    backgroundSpeed = std::stod(line.substr(pos + 1));
                }
            }
        }

        file.close();
        return true;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error loading config: " << e.what() << std::endl;
        return false;
    }
}

// Save configuration to JSON file
void Track::saveConfig(const std::string &configPath) const
{
    try
    {
        std::ofstream file(configPath);
        if (!file.is_open())
        {
            throw std::runtime_error("Could not create config file: " + configPath);
        }

        file << "{\n";
        file << "  \"leftBorder\": " << leftBorder << ",\n";
        file << "  \"rightBorder\": " << rightBorder << ",\n";
        file << "  \"topBorder\": " << topBorder << ",\n";
        file << "  \"bottomBorder\": " << bottomBorder << ",\n";
        file << "  \"backgroundSpeed\": " << backgroundSpeed << ",\n";
        file << "  \"screenWidth\": " << screenWidth << ",\n";
        file << "  \"screenHeight\": " << screenHeight << "\n";
        file << "}\n";

        file.close();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error saving config: " << e.what() << std::endl;
    }
}