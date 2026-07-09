#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <SFML/Graphics.hpp>

// --- Game Configuration Constants
const int TILE_SIZE = 50;
const int MAP_ROWS = 8;
const int MAP_COLS = 10;
const float PLAYER_SPEED = 200.f; // Pixels per second

enum class GameState {
    MAIN_MENU,
    PLAYING,
    GAME_OVER,
    VICTORY
};

#endif // CONFIG_HPP
