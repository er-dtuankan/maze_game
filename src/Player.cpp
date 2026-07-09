#include "Player.hpp"
#include "Map.hpp"
#include <cmath>

Player::Player() {
    shape.setSize(sf::Vector2f(TILE_SIZE - 10.f, TILE_SIZE - 10.f));
    shape.setFillColor(sf::Color::Cyan);
    shape.setOutlineThickness(3.f);
    shape.setOutlineColor(sf::Color::White);
    
    lives = 3;
    isMoving = false;
    reset({1, 1});
}

void Player::reset(sf::Vector2i startPos) {
    gridPos = startPos;
    targetGridPos = startPos;
    pixelPos = sf::Vector2f(startPos.x * TILE_SIZE + 5.f, startPos.y * TILE_SIZE + 5.f);
    isMoving = false;
    shape.setPosition(pixelPos);
}

void Player::moveInDirection(sf::Vector2i direction, const Map& gameMap) {
    // Only accept movement if player is stationary
    if (isMoving) return;
    
    // Disallow diagonal input to prevent phasing bugs
    if (direction.x != 0 && direction.y != 0) return;
    if (direction.x == 0 && direction.y == 0) return;

    sf::Vector2i nextPos = gridPos + direction;
    
    // Check boundaries and wall collisions
    if (gameMap.isValidIndex(nextPos.x, nextPos.y) && !gameMap.isWall(nextPos.x, nextPos.y)) {
        targetGridPos = nextPos;
        isMoving = true;
    }
}

void Player::update(float dt, ParticleSystem& particles) {
    if (isMoving) {
        sf::Vector2f targetPos(targetGridPos.x * TILE_SIZE + 5.f, targetGridPos.y * TILE_SIZE + 5.f);
        sf::Vector2f diff = targetPos - pixelPos;
        float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        
        float step = PLAYER_SPEED * dt;
        if (dist > step) {
            pixelPos += (diff / dist) * step;
            // Spawn Cyan trail particles from player center
            particles.emit(pixelPos + sf::Vector2f(20.f, 20.f), sf::Color(0, 255, 255, 200), 1, 40.f, 3.f);
        } else {
            pixelPos = targetPos;
            gridPos = targetGridPos;
            isMoving = false;
        }
    }
    shape.setPosition(pixelPos);
}

void Player::decreaseLives(int count) {
    lives -= count;
    if (lives < 0) {
        lives = 0;
    }
}

void Player::draw(sf::RenderTarget& target) {
    target.draw(shape);
}
