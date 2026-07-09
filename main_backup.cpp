#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <cstdint>
#include <string>

int main()
{
    const int TILE = 50;
    const int ROWS = 8;
    const int COLS = 10;

    sf::RenderWindow window(
        sf::VideoMode(COLS * TILE, ROWS * TILE),
        "Maze Game — Smooth Movement + Progressive Difficulty",
        sf::Style::Close);
    window.setFramerateLimit(60);

    // --- MAZE LEVELS (1 = wall, 0 = path, 2 = goal, 3 = trap)
    std::vector<std::vector<std::vector<int>>> levels = {
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
         {1, 0, 1, 1, 0, 1, 1, 1, 0, 1},
         {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
         {1, 1, 1, 0, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
         {1, 0, 1, 1, 1, 1, 1, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
         {1, 0, 1, 1, 0, 1, 3, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
         {1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 3, 0, 0, 0, 0, 0, 1},
         {1, 1, 1, 1, 1, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 0, 0, 1, 0, 3, 0, 1},
         {1, 0, 1, 1, 0, 1, 0, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
         {1, 0, 1, 3, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 0, 0, 3, 0, 0, 0, 1},
         {1, 1, 1, 1, 0, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 1, 0, 0, 0, 0, 0, 1},
         {1, 0, 1, 1, 0, 1, 3, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 3, 1},
         {1, 0, 1, 0, 1, 1, 0, 1, 0, 1},
         {1, 0, 0, 0, 3, 0, 0, 0, 0, 1},
         {1, 1, 1, 1, 1, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
        {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
         {1, 0, 0, 3, 1, 0, 0, 1, 0, 1},
         {1, 0, 1, 0, 1, 3, 1, 1, 0, 1},
         {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
         {1, 0, 1, 0, 1, 1, 0, 1, 3, 1},
         {1, 0, 0, 0, 0, 3, 0, 0, 0, 1},
         {1, 1, 1, 1, 1, 1, 0, 1, 2, 1},
         {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}}};

    int currentLevel = 0;
    int lives = 3;
    bool gameOver = false;
    bool youWin = false;
    auto maze = levels[currentLevel];

    // --- PLAYER
    sf::RectangleShape player(sf::Vector2f(TILE - 10.f, TILE - 10.f));
    player.setFillColor(sf::Color::Cyan);
    player.setOutlineThickness(3.f);
    player.setOutlineColor(sf::Color::White);

    sf::Vector2i pos(1, 1);
    sf::Vector2f targetPos(pos.x * TILE + 5.f, pos.y * TILE + 5.f);
    player.setPosition(targetPos);

    float moveSpeed = 250.f;

    // --- CELL
    sf::RectangleShape cell(sf::Vector2f(TILE, TILE));
    cell.setOutlineThickness(-2.f);
    cell.setOutlineColor(sf::Color(100, 100, 150));

    // --- Background (gradient blue)
    sf::VertexArray bg(sf::TriangleFan, 4);
    bg[0].position = {0.f, 0.f};
    bg[1].position = {(float)COLS * TILE, 0.f};
    bg[2].position = {(float)COLS * TILE, (float)ROWS * TILE};
    bg[3].position = {0.f, (float)ROWS * TILE};
    bg[0].color = sf::Color(40, 60, 110);
    bg[1].color = sf::Color(40, 60, 110);
    bg[2].color = sf::Color(10, 20, 50);
    bg[3].color = sf::Color(10, 20, 50);

    // --- Fade transition
    sf::RectangleShape fade(sf::Vector2f(COLS * TILE, ROWS * TILE));
    float fadeAlpha = 0.f;
    bool levelComplete = false;

    // 🕒 FIX: Separate clocks
    sf::Clock dtClock;    // for delta time
    sf::Clock animClock;  // for goal animation

    // --- GAME LOOP
    while (window.isOpen())
    {
        float dt = dtClock.restart().asSeconds();
        sf::Event e;
        while (window.pollEvent(e))
        {
            if (e.type == sf::Event::Closed)
                window.close();
        }

        if (gameOver || youWin)
        {
            window.clear(youWin ? sf::Color(0, 180, 80) : sf::Color(150, 0, 0));
            window.display();
            continue;
        }

        // --- Movement Input
        sf::Vector2f diff = targetPos - player.getPosition();
        if (std::hypot(diff.x, diff.y) < 1.f)
        {
            player.setPosition(targetPos);
            sf::Vector2i move(0, 0);

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) move.y = -1;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) move.y = 1;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) move.x = -1;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) move.x = 1;

            int nx = pos.x + move.x;
            int ny = pos.y + move.y;

            if (move.x || move.y)
            {
                if (maze[ny][nx] != 1)
                {
                    pos = {nx, ny};
                    targetPos = sf::Vector2f(pos.x * TILE + 5.f, pos.y * TILE + 5.f);

                    if (maze[ny][nx] == 3)
                    {
                        lives--;
                        if (lives <= 0)
                        {
                            gameOver = true;
                            continue;
                        }
                        pos = {1, 1};
                        targetPos = {pos.x * TILE + 5.f, pos.y * TILE + 5.f};
                    }
                }
            }
        }

        // --- Smooth Movement
        sf::Vector2f direction = targetPos - player.getPosition();
        float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (distance > 1.f)
        {
            direction /= distance;
            player.move(direction * moveSpeed * dt);
        }

        // --- Drawing
        window.clear();
        window.draw(bg);

        // 🌀 FIXED GOAL ANIMATION (stable)
        float t = std::sin(animClock.getElapsedTime().asSeconds() * 3.f) * 0.5f + 0.5f;
        sf::Color goalColor(0, (sf::Uint8)(155 + 100 * t), 100);

        for (int y = 0; y < ROWS; ++y)
        {
            for (int x = 0; x < COLS; ++x)
            {
                switch (maze[y][x])
                {
                case 1: cell.setFillColor(sf::Color(60, 60, 90)); break;
                case 2: cell.setFillColor(goalColor); break;
                case 3: cell.setFillColor(sf::Color(200, 0, 0)); break;
                default: cell.setFillColor(sf::Color(230, 230, 250)); break;
                }
                cell.setPosition(x * TILE, y * TILE);
                window.draw(cell);
            }
        }

        window.draw(player);

        // --- Lives Display
        for (int i = 0; i < lives; ++i)
        {
            sf::CircleShape heart(8.f);
            heart.setFillColor(sf::Color::Red);
            heart.setPosition(10.f + i * 20.f, 10.f);
            window.draw(heart);
        }

        // --- Fade Transition
        if (levelComplete)
        {
            fadeAlpha += 250.f * dt;
            if (fadeAlpha > 255.f) fadeAlpha = 255.f;
            fade.setFillColor(sf::Color(0, 0, 0, (sf::Uint8)fadeAlpha));
            window.draw(fade);

            if (fadeAlpha >= 255.f)
            {
                fadeAlpha = 0.f;
                levelComplete = false;
                currentLevel++;
                if (currentLevel >= (int)levels.size())
                    youWin = true;
                else
                    maze = levels[currentLevel];

                pos = {1, 1};
                targetPos = {pos.x * TILE + 5.f, pos.y * TILE + 5.f};
            }
        }

        window.display();

        // --- Goal Check
        if (!levelComplete && maze[pos.y][pos.x] == 2)
        {
            levelComplete = true;
            fadeAlpha = 0.f;
        }
    }
}
