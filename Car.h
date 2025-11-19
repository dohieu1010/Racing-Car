#pragma once
#include <SFML/Graphics.hpp>
#include <string>

using namespace sf;

class Car
{
private:
    double x, y;
    double width, height;
    double speed;
    Sprite sprite;
    Texture texture;
    bool isPlayer;

public:
    // Constructor
    Car(double startX, double startY, const std::string &texturePath, bool playerCar = false);

    // Virtual destructor for proper inheritance
    virtual ~Car();

    // Getters
    double getX() const { return x; }
    double getY() const { return y; }
    double getWidth() const { return width; }
    double getHeight() const { return height; }
    double getSpeed() const { return speed; }
    bool getIsPlayer() const { return isPlayer; }
    Sprite &getSprite() { return sprite; }

    // Setters
    void setX(double newX) { x = newX; }
    void setY(double newY) { y = newY; }
    void setSpeed(double newSpeed) { speed = newSpeed; }
    void setPosition(double newX, double newY);

    // Movement methods
    void moveLeft(double distance);
    void moveRight(double distance);
    void moveUp(double distance);
    void moveDown(double distance);
    virtual void update(double gameSpeed);

    // Collision detection
    virtual bool checkCollision(const Car &other) const;

    // Boundary checking
    bool isWithinBounds(int leftBorder, int rightBorder, int topBorder, int bottomBorder) const;

    // Virtual reset position (for opponent cars)
    virtual void resetToTop(int leftBorder, int rightBorder);

    // Render
    void draw(RenderWindow &window);
};