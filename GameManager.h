#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include "Car.h"
#include "Track.h"

using namespace sf;
using namespace std;

// Struct cho power-ups
struct PowerUp
{
    Vector2f position;
    string type;
    bool active;
    Sprite sprite;
    float width, height;

    PowerUp(float x, float y, const string &t) : position(x, y), type(t), active(true), width(30), height(30) {}

    void updatePosition(float speed)
    {
        position.y += speed;
        sprite.setPosition(position);
    }

    bool isOffScreen(float screenHeight) const
    {
        return position.y > screenHeight;
    }
};

// Class quản lý toàn bộ game
class GameManager
{
private:
    // Game objects
    RenderWindow *window;
    Track *gameTrack;
    Car *playerCar;
    vector<Car> opponentCars;

    // STL containers để làm đa dạng
    map<string, int> gameStats;  // Lưu thống kê game (score, highscore, level, etc.)
    queue<PowerUp> powerUpQueue; // Queue cho power-ups xuất hiện
    set<int> achievedScores;     // Set lưu các mốc điểm đã đạt được
    stack<string> gameMessages;  // Stack cho messages hiển thị

    // Level system
    int currentLevel;
    map<int, string> levelCarTextures;  // Level -> car texture mapping
    map<int, int> levelSpeedMultiplier; // Level -> speed multiplier
    map<int, int> levelScoreThreshold;  // Level -> required score to advance

    // Power-up system
    vector<PowerUp> activePowerUps;       // Active power-ups on screen
    int currentGameSpeed;                 // Current game speed (can be modified by power-ups)
    int baseGameSpeed;                    // Base game speed for current level
    Clock powerUpSpawnTimer;              // Timer for spawning power-ups
    map<string, Texture> powerUpTextures; // Power-up textures

    // Game state
    bool gameRunning;
    Clock gameClock;

public:
    // Constructor & Destructor
    GameManager();
    ~GameManager();

    // Main game functions
    bool initializeGame();
    void runGame();
    void cleanup();

private:
    // Game loop functions
    void handleEvents();
    void handleContinuousInput();
    void updateGameLogic();
    void renderGame();
    void gameOverScreen();

    // STL container management functions
    void updateGameStats();
    void managePowerUps();
    void checkAchievements();
    void updateMessages();

    // Level management functions
    void initializeLevelSystem();
    void checkLevelProgress();
    void advanceToNextLevel();
    string getCurrentLevelTexture() const;
    int getCurrentLevelSpeed() const;
    void displayLevelInfo();

    // Power-up management functions
    void initializePowerUpSystem();
    void spawnRandomPowerUp();
    void updateActivePowerUps();
    void checkPowerUpCollisions();
    void applyPowerUpEffect(const string &type);
    void drawPowerUps();
    void resetGameSpeed();

    // Utility functions
    void addMessage(const string &message);
    void addPowerUp(float x, float y, const string &type);
    bool checkGameOver();
    void resetGame();
};