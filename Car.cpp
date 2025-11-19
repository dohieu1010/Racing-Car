#include "Car.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

// Constructor
Car::Car(double startX, double startY, const std::string &texturePath, bool playerCar)
    : x(startX), y(startY), isPlayer(playerCar), width(40), height(70), speed(0.3)
{

    // Load texture
    if (!texture.loadFromFile(texturePath))
    {
        throw std::runtime_error("Failed to load car texture: " + texturePath);
    }

    sprite.setTexture(texture);
    sprite.setPosition(x, y);

    // Set different speeds for player and opponent cars
    if (isPlayer)
    {
        speed = 10.0; // Movement speed for player
    }
    else
    {
        speed = 0.3; // Fall speed for opponents
    }
}

// Destructor
Car::~Car()
{
    // SFML handles texture cleanup automatically
}

// Set position
void Car::setPosition(double newX, double newY)
{
    x = newX;
    y = newY;
    sprite.setPosition(x, y);
}

// Movement methods
void Car::moveLeft(double distance)
{
    x -= distance;
    sprite.setPosition(x, y);
}

void Car::moveRight(double distance)
{
    x += distance;
    sprite.setPosition(x, y);
}

void Car::moveUp(double distance)
{
    y -= distance;
    sprite.setPosition(x, y);
}

void Car::moveDown(double distance)
{
    y += distance;
    sprite.setPosition(x, y);
}

// Virtual update method for opponent cars
void Car::update(double gameSpeed)
{
    if (!isPlayer)
    {
        y += gameSpeed;
        sprite.setPosition(x, y);
    }
}

// Virtual collision detection
bool Car::checkCollision(const Car &other) const
{
    // Simple bounding box collision detection
    return (x >= (other.x - 30) && x <= (other.x + 30)) &&
           (y >= (other.y - 30) && y <= (other.y + 30));
}

// Boundary checking
bool Car::isWithinBounds(int leftBorder, int rightBorder, int topBorder, int bottomBorder) const
{
    return (x >= leftBorder && x <= rightBorder && y >= topBorder && y <= bottomBorder);
}

// Virtual reset position for opponent cars
void Car::resetToTop(int leftBorder, int rightBorder)
{
    if (!isPlayer)
    {
        // Generate random X position
        static bool initialized = false;
        if (!initialized)
        {
            srand(time(NULL));
            initialized = true;
        }

        int randomX = leftBorder + rand() % (rightBorder - leftBorder + 1);
        randomX = (randomX / 10) * 10; // Align to grid

        setPosition(randomX, 0);
    }
}

// Render
void Car::draw(RenderWindow &window)
{
    window.draw(sprite);
}