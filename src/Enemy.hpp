#ifndef ENEMY_HPP
#define ENEMY_HPP

#include <SFML/Graphics.hpp>
#include "Config.hpp"
#include "ParticleSystem.hpp"

class Map; // Forward declaration

class Enemy {
public:
    Enemy(sf::Vector2i startPos, sf::Vector2i startDir, sf::Color color = sf::Color(150, 0, 255));

    void update(float dt, const Map& gameMap, ParticleSystem& particles);
    void draw(sf::RenderTarget& target);

    sf::Vector2i getGridPosition() const { return gridPos; }
    sf::Vector2f getPixelPosition() const { return pixelPos; }

private:
    sf::Vector2i gridPos;
    sf::Vector2i targetGridPos;
    sf::Vector2f pixelPos;
    sf::Vector2i direction;
    
    sf::CircleShape shape;
    float speed;
    bool isMoving;
};

#endif // ENEMY_HPP
