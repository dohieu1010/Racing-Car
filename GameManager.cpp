#include "GameManager.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Game constants
const double SCREEN_WIDTH = 800;
const double SCREEN_HEIGHT = 600;
const int BORDER_LEFT = 140;
const int BORDER_RIGHT = 660;

// Constructor
GameManager::GameManager() : window(nullptr), gameTrack(nullptr), playerCar(nullptr), gameRunning(true), currentLevel(1),
                             currentGameSpeed(1), baseGameSpeed(1)
{
    // Initialize STL containers với dữ liệu ban đầu
    gameStats["score"] = 0;
    gameStats["highScore"] = 0;
    gameStats["level"] = 1;
    gameStats["lives"] = 3;
    gameStats["powerUpsCollected"] = 0;

    // Thêm một số messages ban đầu
    gameMessages.push("Welcome to Car Racing!");
    gameMessages.push("Use arrow keys to move");
    gameMessages.push("Avoid opponent cars!");

    // Initialize level system
    initializeLevelSystem();

    // Initialize power-up system
    initializePowerUpSystem();

    srand(time(nullptr));
}

// Destructor
GameManager::~GameManager()
{
    cleanup();
}

// Initialize game
bool GameManager::initializeGame()
{
    try
    {
        // Create main window
        window = new RenderWindow(VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Car Racing - OOP Version");
        window->setFramerateLimit(60);

        // Initialize track
        gameTrack = new Track(SCREEN_WIDTH, SCREEN_HEIGHT, "cars/background.png");
        gameTrack->setupBorders(BORDER_LEFT, BORDER_RIGHT, 0, SCREEN_HEIGHT);

        if (!gameTrack->loadResources())
        {
            cerr << "Warning: Some resources failed to load" << endl;
        }

        // Try to load configuration
        if (!gameTrack->loadConfig("config.json"))
        {
            cout << "Using default configuration" << endl;
            gameTrack->saveConfig("config.json");
        }

        // Create player car with level 1 texture
        playerCar = new Car(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 70, getCurrentLevelTexture(), true);

        // Create opponent cars using STL vector
        opponentCars.reserve(5);
        opponentCars.emplace_back(gameTrack->getRandomX(), 0, "cars/obs1.png", false);
        opponentCars.emplace_back(gameTrack->getRandomX(), -100, "cars/obs2.png", false);
        opponentCars.emplace_back(gameTrack->getRandomX(), -200, "cars/obs3.png", false);
        opponentCars.emplace_back(gameTrack->getRandomX(), -300, "cars/obs4.png", false);
     

        // Start game music
        gameTrack->playGameMusic();

        // Add initial power-ups to queue
        addPowerUp(300, -50, "speed");
        addPowerUp(500, -150, "shield");

        return true;
    }
    catch (const exception &e)
    {
        cerr << "Game initialization error: " << e.what() << endl;
        return false;
    }
}

// Main game loop
void GameManager::runGame()
{
    while (window->isOpen() && gameRunning)
    {
        handleEvents();
        handleContinuousInput();
        updateGameLogic();
        renderGame();

        if (checkGameOver())
        {
            gameTrack->stopGameMusic();
            gameTrack->playCrashSound();
            gameOverScreen();
            break;
        }
    }
}

// Handle window events
void GameManager::handleEvents()
{
    Event event;
    while (window->pollEvent(event))
    {
        if (event.type == Event::Closed)
        {
            window->close();
        }
    }
}

// Handle continuous input
void GameManager::handleContinuousInput()
{
    if (Keyboard::isKeyPressed(Keyboard::Left))
    {
        if (playerCar->getX() > BORDER_LEFT)
        {
            playerCar->moveLeft(5);
        }
    }
    if (Keyboard::isKeyPressed(Keyboard::Right))
    {
        if (playerCar->getX() < BORDER_RIGHT)
        {
            playerCar->moveRight(5);
        }
    }
    if (Keyboard::isKeyPressed(Keyboard::Up))
    {
        if (playerCar->getY() > 0)
        {
            playerCar->moveUp(5);
        }
    }
    if (Keyboard::isKeyPressed(Keyboard::Down))
    {
        if (playerCar->getY() < SCREEN_HEIGHT - 70)
        {
            playerCar->moveDown(5);
        }
    }
}

// Update game logic
void GameManager::updateGameLogic()
{
    // Update background
    gameTrack->updateBackground();

    // Update base game speed from level
    baseGameSpeed = getCurrentLevelSpeed();

    // Calculate final game speed (base speed * level multiplier * power-up effects)
    double baseSpeed = 1.5;
    double gameSpeed = baseSpeed * currentGameSpeed; // currentGameSpeed includes power-up effects

    // Update opponent cars
    for (auto &car : opponentCars)
    {
        car.update(gameSpeed);

        if (car.getY() > SCREEN_HEIGHT)
        {
            car.resetToTop(BORDER_LEFT, BORDER_RIGHT);
            gameStats["score"]++; // Tăng score trong map
        }
    }

    // Update power-up system
    spawnRandomPowerUp();
    updateActivePowerUps();
    checkPowerUpCollisions();

    // Update STL containers
    updateGameStats();
    managePowerUps();
    checkAchievements();
    updateMessages();
}

// Render game
void GameManager::renderGame()
{
    window->clear();

    // Draw background
    gameTrack->drawBackground(*window);

    // Draw player car
    playerCar->draw(*window);

    // Draw opponent cars
    for (auto &car : opponentCars)
    {
        car.draw(*window);
    }

    // Draw active power-ups
    drawPowerUps();

    // Draw UI
    gameTrack->drawScore(*window, gameStats["score"]);

    window->display();
}

// Check game over condition
bool GameManager::checkGameOver()
{
    for (const auto &car : opponentCars)
    {
        if (gameTrack->checkCollision(*playerCar, car))
        {
            return true;
        }
    }
    return false;
}

// Game over screen
void GameManager::gameOverScreen()
{
    // Update high score in map
    if (gameStats["score"] > gameStats["highScore"])
    {
        gameStats["highScore"] = gameStats["score"];
        addMessage("New High Score!");
    }

    while (window->isOpen())
    {
        Event event;
        while (window->pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window->close();
                return;
            }
            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Space || event.key.code == Keyboard::Enter)
                {
                    return;
                }
            }
        }

        gameTrack->drawGameOver(*window, gameStats["score"]);
    }
}

// Update game statistics (using map)
void GameManager::updateGameStats()
{
    // Check level progression based on new level system
    checkLevelProgress();

    // Debug: In thống kê game
    static int lastPrintedScore = -1;
    if (gameStats["score"] != lastPrintedScore && gameStats["score"] % 5 == 0)
    {
        cout << "=== Game Stats (Map) ===" << endl;
        cout << "Current Level: " << currentLevel << " (" << getCurrentLevelTexture() << ")" << endl;
        cout << "Speed Multiplier: " << getCurrentLevelSpeed() << "x" << endl;
        for (const auto &stat : gameStats)
        {
            cout << stat.first << ": " << stat.second << endl;
        }

        // Show next level requirement
        if (currentLevel < 5)
        {
            cout << "Next Level at: " << levelScoreThreshold[currentLevel] << " points" << endl;
        }

        lastPrintedScore = gameStats["score"];
    }
}

// Manage power-ups (using queue)
void GameManager::managePowerUps()
{
    // Thêm power-up mới vào queue mỗi 50 điểm
    if (gameStats["score"] > 0 && gameStats["score"] % 15 == 0)
    {
        static set<int> addedPowerUpScores; // Tránh thêm trùng
        if (addedPowerUpScores.find(gameStats["score"]) == addedPowerUpScores.end())
        {
            string powerType = (rand() % 2 == 0) ? "speed" : "shield";
            addPowerUp(gameTrack->getRandomX(), -100, powerType);
            addedPowerUpScores.insert(gameStats["score"]);
            cout << "Power-up added to queue: " << powerType << " at score " << gameStats["score"] << endl;
        }
    }

    // Xử lý power-ups trong queue (ví dụ: hiển thị thông tin)
    if (!powerUpQueue.empty() && gameClock.getElapsedTime().asSeconds() > 2.0f)
    {
        PowerUp currentPowerUp = powerUpQueue.front();
        powerUpQueue.pop();
        addMessage("Power-up available: " + currentPowerUp.type);
        gameClock.restart();
    }
}

// Check achievements (using set)
void GameManager::checkAchievements()
{
    vector<int> milestones = {10, 25, 50, 100, 200};

    for (int milestone : milestones)
    {
        if (gameStats["score"] >= milestone &&
            achievedScores.find(milestone) == achievedScores.end())
        {

            achievedScores.insert(milestone);
            addMessage("Achievement: " + to_string(milestone) + " points!");

            cout << "Achievement unlocked: " << milestone << " points!" << endl;
            cout << "Total achievements: " << achievedScores.size() << endl;
        }
    }
}

// Update messages (using stack)
void GameManager::updateMessages()
{
    // Hiển thị message từ stack mỗi 3 giây
    static Clock messageClock;
    if (!gameMessages.empty() && messageClock.getElapsedTime().asSeconds() > 3.0f)
    {
        string message = gameMessages.top();
        gameMessages.pop();
        cout << "Game Message: " << message << endl;
        messageClock.restart();
    }
}

// Add message to stack
void GameManager::addMessage(const string &message)
{
    gameMessages.push(message);
}

// Add power-up to queue
void GameManager::addPowerUp(float x, float y, const string &type)
{
    powerUpQueue.push(PowerUp(x, y, type));
}

// Reset game state
void GameManager::resetGame()
{
    gameStats["score"] = 0;
    gameStats["level"] = 1;
    gameStats["powerUpsCollected"] = 0;

    // Reset to level 1
    currentLevel = 1;

    // Clear containers
    while (!powerUpQueue.empty())
        powerUpQueue.pop();
    while (!gameMessages.empty())
        gameMessages.pop();
    achievedScores.clear();

    // Clear active power-ups
    activePowerUps.clear();
    resetGameSpeed();
    powerUpSpawnTimer.restart();

    // Reset player car to level 1 texture
    if (playerCar)
    {
        double currentX = playerCar->getX();
        double currentY = playerCar->getY();
        delete playerCar;
        playerCar = new Car(currentX, currentY, getCurrentLevelTexture(), true);
    }

    // Add initial messages
    gameMessages.push("Game Reset!");
    gameMessages.push("Back to Level 1!");
    gameMessages.push("Good luck!");
}

// Initialize level system
void GameManager::initializeLevelSystem()
{
    // Setup level car textures (racer1.png to racer5.png)
    levelCarTextures[1] = "cars/racer1.png";
    levelCarTextures[2] = "cars/racer2.png";
    levelCarTextures[3] = "cars/racer3.png";
    levelCarTextures[4] = "cars/racer4.png";
    levelCarTextures[5] = "cars/racer5.png";

    // Setup speed multipliers for each level
    levelSpeedMultiplier[1] = 1; // Normal speed
    levelSpeedMultiplier[2] = 2; // 2x speed
    levelSpeedMultiplier[3] = 3; // 3x speed
    levelSpeedMultiplier[4] = 4; // 4x speed
    levelSpeedMultiplier[5] = 5; // 5x speed (max)

    // Setup score thresholds to advance levels
    levelScoreThreshold[1] = 10; // Need 10 points to reach level 2
    levelScoreThreshold[2] = 20; // Need 20 points to reach level 3
    levelScoreThreshold[3] = 30; // Need 30 points to reach level 4
    levelScoreThreshold[4] = 40; // Need 40 points to reach level 5
    levelScoreThreshold[5] = 50; // Max level threshold
}

// Check if player should advance to next level
void GameManager::checkLevelProgress()
{
    int currentScore = gameStats["score"];

    // Check if we can advance to next level
    if (currentLevel < 5 && currentScore >= levelScoreThreshold[currentLevel])
    {
        advanceToNextLevel();
    }
}

// Advance to next level
void GameManager::advanceToNextLevel()
{
    if (currentLevel < 5)
    {
        currentLevel++;
        gameStats["level"] = currentLevel;

        // Update player car texture to new level
        if (playerCar)
        {
            // Recreate player car with new texture
            double currentX = playerCar->getX();
            double currentY = playerCar->getY();
            delete playerCar;

            playerCar = new Car(currentX, currentY, getCurrentLevelTexture());
        }

        // Update base game speed for new level
        baseGameSpeed = getCurrentLevelSpeed();
        currentGameSpeed = baseGameSpeed; // Reset to base level speed

        // Add level up message
        addMessage("LEVEL UP! Now Level " + to_string(currentLevel));
        addMessage("Speed increased! New car unlocked!");

        // Display level info
        displayLevelInfo();
    }
}

// Get current level car texture
string GameManager::getCurrentLevelTexture() const
{
    auto it = levelCarTextures.find(currentLevel);
    if (it != levelCarTextures.end())
    {
        return it->second;
    }
    return "cars/racer1.png"; // Default fallback
}

// Get current level speed multiplier
int GameManager::getCurrentLevelSpeed() const
{
    auto it = levelSpeedMultiplier.find(currentLevel);
    if (it != levelSpeedMultiplier.end())
    {
        return it->second;
    }
    return 1; // Default speed
}

// Display level information
void GameManager::displayLevelInfo()
{
    cout << "=== LEVEL " << currentLevel << " ===" << endl;
    cout << "Car: " << getCurrentLevelTexture() << endl;
    cout << "Speed Multiplier: " << getCurrentLevelSpeed() << "x" << endl;

    if (currentLevel < 5)
    {
        cout << "Next Level at: " << levelScoreThreshold[currentLevel] << " points" << endl;
    }
    else
    {
        cout << "MAX LEVEL REACHED!" << endl;
    }
    cout << "=====================" << endl;
}

// Initialize power-up system
void GameManager::initializePowerUpSystem()
{
    // Load power-up textures
    if (!powerUpTextures["speed"].loadFromFile("cars/speed.png"))
    {
        cout << "Warning: Could not load speed.png" << endl;
    }

    if (!powerUpTextures["slow"].loadFromFile("cars/slow.png"))
    {
        cout << "Warning: Could not load slow.png" << endl;
    }

    // Initialize game speed
    currentGameSpeed = baseGameSpeed;

    cout << "Power-up system initialized with speed.png and slow.png" << endl;
}

// Spawn random power-up
void GameManager::spawnRandomPowerUp()
{
    // Spawn power-up every 8-12 seconds randomly
    if (powerUpSpawnTimer.getElapsedTime().asSeconds() > (8 + rand() % 5))
    {
        // Random position on track
        float x = BORDER_LEFT + rand() % (BORDER_RIGHT - BORDER_LEFT - 30);
        float y = -30; // Start above screen

        // Random power-up type (50% chance each)
        string type = (rand() % 2 == 0) ? "speed" : "slow";

        // Create power-up
        PowerUp newPowerUp(x, y, type);

        // Set texture and sprite
        if (powerUpTextures.find(type) != powerUpTextures.end())
        {
            newPowerUp.sprite.setTexture(powerUpTextures[type]);
            newPowerUp.sprite.setPosition(x, y);

            // Scale sprite to appropriate size
            Vector2u textureSize = powerUpTextures[type].getSize();
            newPowerUp.sprite.setScale(30.0f / textureSize.x, 30.0f / textureSize.y);
        }

        activePowerUps.push_back(newPowerUp);
        powerUpSpawnTimer.restart();

        cout << "Spawned " << type << " power-up at (" << x << ", " << y << ")" << endl;
    }
}

// Update active power-ups
void GameManager::updateActivePowerUps()
{
    // Calculate movement speed (same as cars)
    double baseSpeed = 1.5;
    float moveSpeed = baseSpeed * currentGameSpeed;

    // Update positions and remove off-screen power-ups
    for (auto it = activePowerUps.begin(); it != activePowerUps.end();)
    {
        if (it->active)
        {
            it->updatePosition(moveSpeed);

            // Remove if off screen
            if (it->isOffScreen(SCREEN_HEIGHT))
            {
                cout << "Power-up " << it->type << " went off screen" << endl;
                it = activePowerUps.erase(it);
                continue;
            }
        }
        else
        {
            // Remove inactive power-ups
            it = activePowerUps.erase(it);
            continue;
        }
        ++it;
    }
}

// Check power-up collisions with player
void GameManager::checkPowerUpCollisions()
{
    if (!playerCar)
        return;

    FloatRect playerBounds(playerCar->getX(), playerCar->getY(), 40, 70);

    for (auto &powerUp : activePowerUps)
    {
        if (powerUp.active)
        {
            FloatRect powerUpBounds(powerUp.position.x, powerUp.position.y, powerUp.width, powerUp.height);

            if (playerBounds.intersects(powerUpBounds))
            {
                // Apply power-up effect
                applyPowerUpEffect(powerUp.type);
                powerUp.active = false;

                // Update stats
                gameStats["powerUpsCollected"]++;

                cout << "Player collected " << powerUp.type << " power-up!" << endl;
                cout << "Current game speed: " << currentGameSpeed << endl;
            }
        }
    }
}

// Apply power-up effect
void GameManager::applyPowerUpEffect(const string &type)
{
    if (type == "speed")
    {
        currentGameSpeed++;
        addMessage("SPEED UP! Game speed increased to " + to_string(currentGameSpeed));
        cout << "Speed increased! New speed: " << currentGameSpeed << endl;
    }
    else if (type == "slow")
    {
        if (currentGameSpeed > 1) // Minimum speed is 1
        {
            currentGameSpeed--;
            addMessage("SLOW DOWN! Game speed decreased to " + to_string(currentGameSpeed));
            cout << "Speed decreased! New speed: " << currentGameSpeed << endl;
        }
        else
        {
            addMessage("Already at minimum speed!");
            cout << "Already at minimum speed (1)" << endl;
        }
    }
}

// Draw power-ups
void GameManager::drawPowerUps()
{
    for (const auto &powerUp : activePowerUps)
    {
        if (powerUp.active)
        {
            window->draw(powerUp.sprite);
        }
    }
}

// Reset game speed to base level speed
void GameManager::resetGameSpeed()
{
    currentGameSpeed = baseGameSpeed;
    cout << "Game speed reset to level base speed: " << currentGameSpeed << endl;
}

// Cleanup resources
void GameManager::cleanup()
{
    delete playerCar;
    delete gameTrack;
    delete window;
}