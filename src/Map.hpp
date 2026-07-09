#ifndef MAP_HPP
#define MAP_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "Config.hpp"

class Map {
public:
    Map();

    bool loadLevel(int levelIdx);
    void draw(sf::RenderTarget& target, float timeSec);

    bool isValidIndex(int x, int y) const;
    bool isWall(int x, int y) const;
    int getTileType(int x, int y) const;
    
    int getLevelCount() const { return static_cast<int>(levels.size()); }
    sf::Vector2i getStartLocation() const { return startLocation; }

private:
    std::vector<std::vector<std::vector<int>>> levels;
    std::vector<std::vector<int>> currentGrid;
    int currentLevelIdx;
    sf::Vector2i startLocation;

    sf::RectangleShape cellShape;
    
    // Theme Colors
    std::vector<sf::Color> wallColors;
    std::vector<sf::Color> pathColors;
};

#endif // MAP_HPP
