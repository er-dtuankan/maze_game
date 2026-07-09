#include "Map.hpp"
#include <cmath>

Map::Map() {
    currentLevelIdx = 0;
    startLocation = {1, 1};

    cellShape.setSize(sf::Vector2f(TILE_SIZE, TILE_SIZE));
    cellShape.setOutlineThickness(-2.f);
    cellShape.setOutlineColor(sf::Color(100, 100, 150));

    // --- Define Levels (1 = wall, 0 = path, 2 = goal, 3 = trap)
    levels = {
        // LEVEL 1
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
         {1, 0, 1, 1, 0, 1, 1, 1, 0, 1},
         {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
         {1, 1, 1, 0, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
         {1, 0, 1, 1, 1, 1, 1, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},

        // LEVEL 2
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
         {1, 0, 1, 1, 0, 1, 3, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
         {1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 3, 0, 0, 0, 0, 0, 1},
         {1, 1, 1, 1, 1, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},

        // LEVEL 3
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 0, 0, 1, 0, 3, 0, 1},
         {1, 0, 1, 1, 0, 1, 0, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
         {1, 0, 1, 3, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 0, 0, 3, 0, 0, 0, 1},
         {1, 1, 1, 1, 0, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},

        // LEVEL 4
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 1, 0, 0, 0, 0, 0, 1},
         {1, 0, 1, 1, 0, 1, 3, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 3, 1},
         {1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 0, 3, 0, 0, 0, 0, 1},
         {1, 1, 1, 1, 1, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},

        // LEVEL 5
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 3, 1, 0, 0, 1, 0, 1},
         {1, 0, 1, 0, 1, 3, 1, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
         {1, 0, 1, 0, 1, 1, 0, 1, 3, 1},
         {1, 0, 0, 0, 0, 3, 0, 0, 0, 1},
         {1, 1, 1, 1, 1, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}}
    };

    // --- Define Visual Theme Colors for levels
    wallColors = {
        sf::Color(60, 60, 90),     // Dark Blue-Grey
        sf::Color(40, 110, 130),   // Teal
        sf::Color(130, 40, 100),   // Magenta/Plum
        sf::Color(90, 50, 150),    // Purple
        sf::Color(120, 60, 80)     // Dark Coral/Rose
    };

    pathColors = {
        sf::Color(230, 230, 250),  // Lavender
        sf::Color(200, 240, 255),  // Pale Blue
        sf::Color(255, 220, 255),  // Soft Pink
        sf::Color(240, 255, 220),  // Soft Mint
        sf::Color(245, 230, 220)   // Pale Peach
    };

    loadLevel(0);
}

bool Map::loadLevel(int levelIdx) {
    if (levelIdx < 0 || levelIdx >= static_cast<int>(levels.size())) {
        return false;
    }
    currentLevelIdx = levelIdx;
    currentGrid = levels[currentLevelIdx];
    return true;
}

bool Map::isValidIndex(int x, int y) const {
    return x >= 0 && x < MAP_COLS && y >= 0 && y < MAP_ROWS;
}

bool Map::isWall(int x, int y) const {
    if (!isValidIndex(x, y)) return true;
    return currentGrid[y][x] == 1;
}

int Map::getTileType(int x, int y) const {
    if (!isValidIndex(x, y)) return 1; // Default to wall
    return currentGrid[y][x];
}

void Map::draw(sf::RenderTarget& target, float timeSec) {
    // Determine theme colors based on current level
    sf::Color wallColor = wallColors[currentLevelIdx % wallColors.size()];
    sf::Color pathColor = pathColors[currentLevelIdx % pathColors.size()];

    // Pulse animation for the goal tile
    float t = std::sin(timeSec * 3.f) * 0.5f + 0.5f;
    sf::Color goalColor(0, static_cast<sf::Uint8>(155 + 100 * t), 100);

    for (int y = 0; y < MAP_ROWS; ++y) {
        for (int x = 0; x < MAP_COLS; ++x) {
            int type = currentGrid[y][x];
            switch (type) {
                case 1:
                    cellShape.setFillColor(wallColor);
                    break;
                case 2:
                    cellShape.setFillColor(goalColor);
                    break;
                case 3:
                    cellShape.setFillColor(sf::Color(200, 0, 0)); // Red Traps
                    break;
                default:
                    cellShape.setFillColor(pathColor);
                    break;
            }
            cellShape.setPosition(static_cast<float>(x * TILE_SIZE), static_cast<float>(y * TILE_SIZE));
            target.draw(cellShape);
        }
    }
}
