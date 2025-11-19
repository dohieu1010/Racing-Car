#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include "Car.h"

using namespace sf;

class Track
{
private:
    // Background elements
    Texture backgroundTexture;
    Sprite background1, background2;
    double background1Y, background2Y;
    double backgroundSpeed;

    // Track boundaries
    int leftBorder;
    int rightBorder;
    int topBorder;
    int bottomBorder;

    // Screen dimensions
    double screenWidth;
    double screenHeight;

    // Game audio
    SoundBuffer gameSoundBuffer;
    Sound gameSound;
    SoundBuffer crashSoundBuffer;
    Sound crashSound;

    // Font and UI
    Font gameFont;

    // Game over texture
    Texture gameOverTexture;
    Sprite gameOverSprite;

public:
    // Constructor
    Track(double width, double height, const std::string &backgroundPath);

    // Destructor
    ~Track();

    // Getters
    int getLeftBorder() const { return leftBorder; }
    int getRightBorder() const { return rightBorder; }
    int getTopBorder() const { return topBorder; }
    int getBottomBorder() const { return bottomBorder; }
    double getScreenWidth() const { return screenWidth; }
    double getScreenHeight() const { return screenHeight; }
    Font &getFont() { return gameFont; }

    // Initialize methods
    bool loadResources();
    void setupBorders(int left, int right, int top, int bottom);

    // Background methods
    void updateBackground();
    void drawBackground(RenderWindow &window);

    // Audio methods
    void playGameMusic();
    void stopGameMusic();
    void playCrashSound();

    // Collision detection between cars
    bool checkCollision(const Car &car1, const Car &car2) const;

    // UI methods
    void drawScore(RenderWindow &window, int score);
    void drawGameOver(RenderWindow &window, int finalScore);

    // Utility methods
    int getRandomX() const;

    // Load configuration from file
    bool loadConfig(const std::string &configPath);
    void saveConfig(const std::string &configPath) const;
};