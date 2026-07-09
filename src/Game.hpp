#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "Config.hpp"
#include "Player.hpp"
#include "Map.hpp"
#include "Enemy.hpp"
#include "ParticleSystem.hpp"

class Game {
public:
    Game();
    void run();

private:
    void processEvents();
    void update(float dt);
    void render();

    // Helper functions
    void initLevel(int levelIdx);
    void spawnEnemiesForLevel(int levelIdx);
    void handleCollisions();
    
    // UI Helpers
    void drawHUD();
    void drawMenuScreen(const std::string& title, const std::string& subtitle, sf::Color bgOverlayColor);
    void drawHearts(float x, float y, int count);
    void drawBackground();

    // Resizing & Fullscreen Helpers
    void updateView(unsigned int width, unsigned int height);
    void toggleFullscreen();

private:
    sf::RenderWindow window;
    GameState state;
    int currentLevelIdx;
    bool isFullscreen;
    
    Player player;
    Map gameMap;
    ParticleSystem particles;
    std::vector<Enemy> enemies;

    // Timing and animation
    sf::Clock dtClock;
    sf::Clock animClock;
    
    bool levelComplete;
    float fadeAlpha;
    
    // Gradient background shape
    sf::VertexArray background;
    
    // Fade overlay shape
    sf::RectangleShape fadeOverlay;
};

#endif // GAME_HPP
