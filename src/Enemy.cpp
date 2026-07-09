#include "Enemy.hpp"
#include "Map.hpp"
#include <cmath>

Enemy::Enemy(sf::Vector2i startPos, sf::Vector2i startDir, sf::Color color) {
    gridPos = startPos;
    targetGridPos = startPos;
    pixelPos = sf::Vector2f(startPos.x * TILE_SIZE + 6.f, startPos.y * TILE_SIZE + 6.f);
    direction = startDir;
    isMoving = false;
    speed = 90.f; // Pixels per second, slow and manageable

    shape.setRadius(TILE_SIZE / 2.f - 6.f);
    shape.setFillColor(color);
    shape.setOutlineThickness(2.f);
    shape.setOutlineColor(sf::Color(255, 200, 255, 200));
    shape.setPosition(pixelPos);
}

void Enemy::update(float dt, const Map& gameMap, ParticleSystem& particles) {
    if (!isMoving) {
        sf::Vector2i nextPos = gridPos + direction;
        
        // If hits wall or boundary, reverse direction
        if (!gameMap.isValidIndex(nextPos.x, nextPos.y) || gameMap.isWall(nextPos.x, nextPos.y)) {
            direction = -direction;
            nextPos = gridPos + direction;
        }
        
        // If new direction is clear, start moving
        if (gameMap.isValidIndex(nextPos.x, nextPos.y) && !gameMap.isWall(nextPos.x, nextPos.y)) {
            targetGridPos = nextPos;
            isMoving = true;
        }
    }

    if (isMoving) {
        sf::Vector2f targetPos(targetGridPos.x * TILE_SIZE + 6.f, targetGridPos.y * TILE_SIZE + 6.f);
        sf::Vector2f diff = targetPos - pixelPos;
        float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        
        float step = speed * dt;
        if (dist > step) {
            pixelPos += (diff / dist) * step;
            // Emit purple shadow dust particles
            particles.emit(pixelPos + sf::Vector2f(18.f, 18.f), sf::Color(150, 0, 255, 100), 1, 15.f, 2.5f);
        } else {
            pixelPos = targetPos;
            gridPos = targetGridPos;
            isMoving = false;
        }
    }
    shape.setPosition(pixelPos);
}

void Enemy::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
