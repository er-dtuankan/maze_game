#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <SFML/Graphics.hpp>
#include "Config.hpp"
#include "ParticleSystem.hpp"

class Map; // Forward declaration

class Player {
public:
    Player();

    void reset(sf::Vector2i startPos);
    void moveInDirection(sf::Vector2i direction, const Map& gameMap);
    void update(float dt, ParticleSystem& particles);
    void draw(sf::RenderTarget& target);

    // Getters and Setters
    sf::Vector2i getGridPosition() const { return gridPos; }
    sf::Vector2f getPixelPosition() const { return pixelPos; }
    bool getIsMoving() const { return isMoving; }
    
    int getLives() const { return lives; }
    void setLives(int l) { lives = l; }
    void decreaseLives(int count = 1);

private:
    sf::Vector2i gridPos;
    sf::Vector2i targetGridPos;
    sf::Vector2f pixelPos;
    
    sf::RectangleShape shape;
    int lives;
    bool isMoving;
    float movementTimer;
};

#endif // PLAYER_HPP
