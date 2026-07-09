#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <cstdint>
#include <string>

int main() {
    const int TILE = 50;
    const int ROWS = 8;
    const int COLS = 10;

    sf::RenderWindow window(sf::VideoMode({COLS * TILE, ROWS * TILE}),
                            "Maze Game - 5 Levels Increasing Difficulty");

    // --- MAZE LEVELS (1 = wall, 0 = path, 2 = goal)
    std::vector<std::vector<std::vector<int>>> levels = {
        {   // LEVEL 1 — Easiest
            {1,1,1,1,1,1,1,1,1,1},
            {1,0,0,0,0,0,0,0,0,1},
            {1,0,1,1,1,1,1,1,0,1},
            {1,0,1,0,0,0,0,1,0,1},
            {1,0,1,0,1,1,0,1,0,1},
            {1,0,0,0,0,0,0,1,0,1},
            {1,1,1,1,1,1,0,1,2,1},
            {1,1,1,1,1,1,1,1,1,1}
        },
        {   // LEVEL 2 — Slightly harder
            {1,1,1,1,1,1,1,1,1,1},
            {1,0,0,0,0,1,0,0,0,1},
            {1,0,1,1,0,1,0,1,0,1},
            {1,0,1,0,0,0,0,1,0,1},
            {1,0,1,0,1,1,1,1,0,1},
            {1,0,0,0,0,0,0,0,0,1},
            {1,1,1,1,1,1,0,1,2,1},
            {1,1,1,1,1,1,1,1,1,1}
        },
        {   // LEVEL 3 — Medium difficulty
            {1,1,1,1,1,1,1,1,1,1},
            {1,0,0,0,0,1,0,0,0,1},
            {1,0,1,1,0,1,0,1,0,1},
            {1,0,1,0,0,0,0,1,0,1},
            {1,0,1,0,1,1,0,1,0,1},
            {1,0,0,0,0,0,0,0,0,1},
            {1,1,1,1,0,1,0,1,2,1},
            {1,1,1,1,1,1,1,1,1,1}
        },
        {   // LEVEL 4 — Harder
            {1,1,1,1,1,1,1,1,1,1},
            {1,0,0,1,0,0,0,1,0,1},
            {1,0,1,1,0,1,0,1,0,1},
            {1,0,1,0,0,0,0,0,0,1},
            {1,0,1,0,1,1,1,1,0,1},
            {1,0,0,0,0,1,0,0,0,1},
            {1,1,1,1,1,1,0,1,2,1},
            {1,1,1,1,1,1,1,1,1,1}
        },
        {   // LEVEL 5 — Very hard
            {1,1,1,1,1,1,1,1,1,1},
            {1,0,0,0,1,0,0,1,0,1},
            {1,0,1,0,1,0,1,1,0,1},
            {1,0,1,0,0,0,0,1,0,1},
            {1,0,1,1,1,1,0,1,0,1},
            {1,0,0,0,0,1,0,0,0,1},
            {1,1,1,1,0,1,1,1,2,1},
            {1,1,1,1,1,1,1,1,1,1}
        }
    };

    int currentLevel = 0;
    auto& maze = levels[currentLevel];

    // --- PLAYER
    sf::RectangleShape player(sf::Vector2f(TILE - 10.f, TILE - 10.f));
    player.setFillColor(sf::Color::Cyan);
    player.setOutlineThickness(3.f);
    player.setOutlineColor(sf::Color::White);
    sf::Vector2i pos{1, 1};
    player.setPosition({pos.x * TILE + 5.f, pos.y * TILE + 5.f});

    // --- CELL
    sf::RectangleShape cell(sf::Vector2f(TILE, TILE));
    cell.setOutlineThickness(-2.f);
    cell.setOutlineColor(sf::Color(100, 100, 150));

    // --- BACKGROUND
    sf::VertexArray background(sf::TrianglesFan, 4);
    background[0].position = {0.f, 0.f};
    background[1].position = {float(COLS * TILE), 0.f};
    background[2].position = {float(COLS * TILE), float(ROWS * TILE)};
    background[3].position = {0.f, float(ROWS * TILE)};
    background[0].color = sf::Color(40, 60, 100);
    background[1].color = sf::Color(40, 60, 100);
    background[2].color = sf::Color(10, 20, 40);
    background[3].color = sf::Color(10, 20, 40);

    // --- COLOR THEMES
    std::vector<sf::Color> wallColors = {
        {60, 60, 90}, {40, 110, 130}, {130, 40, 100},
        {90, 50, 150}, {120, 60, 80}
    };
    std::vector<sf::Color> pathColors = {
        {230, 230, 250}, {200, 240, 255}, {255, 220, 255},
        {240, 255, 220}, {245, 230, 220}
    };

    // --- FADE OVERLAY
    sf::RectangleShape fadeOverlay(sf::Vector2f(COLS * TILE, ROWS * TILE));
    fadeOverlay.setFillColor(sf::Color(0, 0, 0, 0));

    sf::Clock clock;
    bool levelComplete = false;
    float fadeAlpha = 0.f;

    while (window.isOpen()) {

        // ----------------------
        // STANDARD SFML EVENT LOOP (NO OPTIONAL)
        // ----------------------
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed)
                window.close();
        }

        // MOVEMENT
        sf::Vector2i move{0, 0};
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) move.y = -1;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) move.y = 1;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) move.x = -1;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) move.x = 1;

        if (!levelComplete && (move.x || move.y)) {
            int nx = pos.x + move.x;
            int ny = pos.y + move.y;
            if (maze[ny][nx] != 1) {
                pos = {nx, ny};
                player.setPosition({pos.x * TILE + 5.f, pos.y * TILE + 5.f});
            }
            sf::sleep(sf::milliseconds(120));
        }

        // DRAW EVERYTHING
        window.clear();
        window.draw(background);

        float t = std::sin(clock.getElapsedTime().asSeconds() * 3.f) * 0.5f + 0.5f;
        sf::Color goalColor(0, uint8_t(155 + 100 * t), 100);
        sf::Color wallColor = wallColors[currentLevel % wallColors.size()];
        sf::Color pathColor = pathColors[currentLevel % pathColors.size()];

        for (int y = 0; y < ROWS; ++y) {
            for (int x = 0; x < COLS; ++x) {
                if (maze[y][x] == 1)
                    cell.setFillColor(wallColor);
                else if (maze[y][x] == 2)
                    cell.setFillColor(goalColor);
                else
                    cell.setFillColor(pathColor);

                cell.setPosition({float(x * TILE), float(y * TILE)});
                window.draw(cell);
            }
        }

        window.draw(player);

        // FADE BETWEEN LEVELS
        if (levelComplete) {
            fadeAlpha += 3.f;
            if (fadeAlpha > 255.f) fadeAlpha = 255.f;
            fadeOverlay.setFillColor(sf::Color(0, 0, 0, uint8_t(fadeAlpha)));
            window.draw(fadeOverlay);

            if (fadeAlpha >= 255.f) {
                levelComplete = false;
                fadeAlpha = 0.f;
                currentLevel++;

                if (currentLevel >= (int)levels.size()) {
                    window.setTitle("Maze Game – You Win!");
                    sf::sleep(sf::seconds(1.0f));
                    window.close();
                    break;
                }

                maze = levels[currentLevel];
                pos = {1, 1};
                player.setPosition({pos.x * TILE + 5.f, pos.y * TILE + 5.f});
                window.setTitle("Maze Game – Level " + std::to_string(currentLevel + 1));
            }
        }

        window.display();

        // GOAL REACHED
        if (!levelComplete && maze[pos.y][pos.x] == 2) {
            levelComplete = true;
            fadeAlpha = 0.f;
        }
    }
}
