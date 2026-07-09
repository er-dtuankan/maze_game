#include "Game.hpp"
#include "ResourceManager.hpp"
#include <iostream>

Game::Game() 
    : window(sf::VideoMode(MAP_COLS * TILE_SIZE, MAP_ROWS * TILE_SIZE), 
             "Maze Quest: Modular Edition", 
             sf::Style::Default),
      state(GameState::MAIN_MENU),
      currentLevelIdx(0),
      levelComplete(false),
      fadeAlpha(0.f),
      isFullscreen(false) 
{
    window.setFramerateLimit(60);
    updateView(MAP_COLS * TILE_SIZE, MAP_ROWS * TILE_SIZE);

    // Initialize Resources
    ResourceManager::getInstance().loadResources();

    // --- Create Gradient Background Vertices
    background = sf::VertexArray(sf::TriangleFan, 4);
    background[0].position = {0.f, 0.f};
    background[1].position = {static_cast<float>(MAP_COLS * TILE_SIZE), 0.f};
    background[2].position = {static_cast<float>(MAP_COLS * TILE_SIZE), static_cast<float>(MAP_ROWS * TILE_SIZE)};
    background[3].position = {0.f, static_cast<float>(MAP_ROWS * TILE_SIZE)};
    
    // Sleek Dark Gradient Colors
    background[0].color = sf::Color(30, 40, 80);
    background[1].color = sf::Color(30, 40, 80);
    background[2].color = sf::Color(8, 12, 35);
    background[3].color = sf::Color(8, 12, 35);

    // --- Create Fade Overlay Shape
    fadeOverlay.setSize(sf::Vector2f(MAP_COLS * TILE_SIZE, MAP_ROWS * TILE_SIZE));
    fadeOverlay.setFillColor(sf::Color(0, 0, 0, 0));

    // Seed Randomizer
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void Game::run() {
    dtClock.restart();
    animClock.restart();

    while (window.isOpen()) {
        processEvents();

        float dt = dtClock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f; // Cap dt to prevent clipping on freeze/lag

        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event ev;
    while (window.pollEvent(ev)) {
        if (ev.type == sf::Event::Closed) {
            window.close();
        }
        else if (ev.type == sf::Event::Resized) {
            updateView(ev.size.width, ev.size.height);
        }
        else if (ev.type == sf::Event::KeyPressed) {
            if (ev.key.code == sf::Keyboard::F11) {
                toggleFullscreen();
            }

            if (state == GameState::MAIN_MENU) {
                if (ev.key.code == sf::Keyboard::Enter) {
                    state = GameState::PLAYING;
                    player.setLives(3);
                    initLevel(0);
                }
            }
            else if (state == GameState::GAME_OVER || state == GameState::VICTORY) {
                if (ev.key.code == sf::Keyboard::R) {
                    state = GameState::PLAYING;
                    player.setLives(3);
                    initLevel(0);
                }
            }
        }
    }
}

void Game::update(float dt) {
    if (state == GameState::PLAYING) {
        // Handle cardinal inputs only (no diagonal movement)
        sf::Vector2i moveDir(0, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            moveDir.y = -1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            moveDir.y = 1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            moveDir.x = -1;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            moveDir.x = 1;
        }

        if (moveDir.x != 0 || moveDir.y != 0) {
            player.moveInDirection(moveDir, gameMap);
        }

        player.update(dt, particles);

        // Update all patrolling hazard enemies
        for (auto& enemy : enemies) {
            enemy.update(dt, gameMap, particles);
        }

        handleCollisions();

        // Level Complete Fade Handling
        if (levelComplete) {
            fadeAlpha += 250.f * dt;
            if (fadeAlpha > 255.f) fadeAlpha = 255.f;

            if (fadeAlpha >= 255.f) {
                currentLevelIdx++;
                if (currentLevelIdx >= gameMap.getLevelCount()) {
                    state = GameState::VICTORY;
                } else {
                    initLevel(currentLevelIdx);
                }
            }
        }
    }

    particles.update(dt);
}

void Game::initLevel(int levelIdx) {
    currentLevelIdx = levelIdx;
    gameMap.loadLevel(currentLevelIdx);
    player.reset(gameMap.getStartLocation());
    spawnEnemiesForLevel(currentLevelIdx);
    levelComplete = false;
    fadeAlpha = 0.f;
    fadeOverlay.setFillColor(sf::Color(0, 0, 0, 0));
    particles.clear();
}

void Game::spawnEnemiesForLevel(int levelIdx) {
    enemies.clear();
    
    // Expand levels easily with dynamic enemies!
    switch (levelIdx) {
        case 0:
            // Level 1: No enemies, warm-up
            break;
        case 1:
            // Level 2: 1 horizontal patrolling enemy (away from start corner to avoid spawn killing)
            enemies.push_back(Enemy({3, 3}, {1, 0}));
            break;
        case 2:
            // Level 3: 2 patrolling enemies (away from starting positions)
            enemies.push_back(Enemy({3, 3}, {1, 0}));
            enemies.push_back(Enemy({6, 5}, {-1, 0}, sf::Color(255, 100, 0))); // Orange ghost
            break;
        case 3:
            // Level 4: 2 enemies
            enemies.push_back(Enemy({5, 1}, {1, 0})); // Starts col 5, row 1 (separated by walls)
            enemies.push_back(Enemy({2, 5}, {-1, 0}, sf::Color(255, 100, 0)));
            break;
        case 4:
            // Level 5: 3 patrolling enemies
            enemies.push_back(Enemy({5, 1}, {-1, 0}));
            enemies.push_back(Enemy({4, 3}, {1, 0}, sf::Color(255, 100, 0)));
            enemies.push_back(Enemy({2, 5}, {1, 0}, sf::Color(255, 50, 50))); // Fast/Dangerous Red ghost
            break;
        default:
            break;
    }
}

void Game::handleCollisions() {
    if (levelComplete) return;

    sf::Vector2i pGrid = player.getGridPosition();

    // 1. Goal Check (tile type 2)
    if (gameMap.getTileType(pGrid.x, pGrid.y) == 2) {
        levelComplete = true;
        fadeAlpha = 0.f;
        
        // Spawn green goal sparkles
        particles.emit(player.getPixelPosition() + sf::Vector2f(20.f, 20.f), sf::Color(0, 255, 100), 20, 100.f, 4.5f);
        return;
    }

    // Helper for player damage event
    auto handlePlayerDamage = [&]() {
        player.decreaseLives();
        particles.emit(player.getPixelPosition() + sf::Vector2f(20.f, 20.f), sf::Color::Red, 25, 150.f, 5.f);
        
        if (player.getLives() <= 0) {
            state = GameState::GAME_OVER;
        } else {
            // Reset player to starting position
            player.reset(gameMap.getStartLocation());
        }
    };

    // 2. Trap Check (tile type 3)
    if (gameMap.getTileType(pGrid.x, pGrid.y) == 3) {
        handlePlayerDamage();
        return;
    }

    // 3. Enemy Hit Check
    // If the player grid matches the enemy grid, or if they are close in pixels
    for (const auto& enemy : enemies) {
        if (enemy.getGridPosition() == pGrid) {
            handlePlayerDamage();
            return;
        }
        
        // Pixel distance fallback (just in case they cross on grid boundaries)
        sf::Vector2f pDiff = player.getPixelPosition() - enemy.getPixelPosition();
        float pDistSq = pDiff.x * pDiff.x + pDiff.y * pDiff.y;
        if (pDistSq < (TILE_SIZE - 15.f) * (TILE_SIZE - 15.f)) {
            handlePlayerDamage();
            return;
        }
    }
}

void Game::render() {
    window.clear();

    // 1. Draw Background
    drawBackground();

    // 2. Draw Game World (Map + Enemies + Player)
    if (state == GameState::PLAYING) {
        gameMap.draw(window, animClock.getElapsedTime().asSeconds());
        
        for (auto& enemy : enemies) {
            enemy.draw(window);
        }
        
        player.draw(window);
    }

    // 3. Draw Particles (drawn over maps/entities)
    particles.draw(window);

    // 4. Draw HUD (lives + level)
    if (state == GameState::PLAYING) {
        drawHUD();
        
        // Level complete fade transition
        if (levelComplete) {
            fadeOverlay.setFillColor(sf::Color(0, 0, 0, static_cast<sf::Uint8>(fadeAlpha)));
            window.draw(fadeOverlay);
        }
    }

    // 5. Draw Non-Playing UI Screens
    if (state == GameState::MAIN_MENU) {
        drawMenuScreen("MAZE QUEST", "Press ENTER to Start Your Adventure", sf::Color(10, 15, 30, 240));
    }
    else if (state == GameState::GAME_OVER) {
        drawMenuScreen("GAME OVER", "You ran out of lives! Press R to Restart", sf::Color(70, 0, 0, 220));
    }
    else if (state == GameState::VICTORY) {
        drawMenuScreen("VICTORY!", "You solved all levels! Press R to Play Again", sf::Color(0, 70, 30, 220));
    }

    window.display();
}

void Game::drawBackground() {
    window.draw(background);
}

void Game::drawHUD() {
    // Draw hearts
    drawHearts(15.f, 15.f, player.getLives());

    // Draw level indicator text
    if (ResourceManager::getInstance().isFontLoaded()) {
        sf::Text lvlText;
        lvlText.setFont(ResourceManager::getInstance().getFont());
        lvlText.setString("LEVEL " + std::to_string(currentLevelIdx + 1));
        lvlText.setCharacterSize(18);
        lvlText.setFillColor(sf::Color(255, 255, 255, 220));
        lvlText.setStyle(sf::Text::Bold);
        
        // Align to upper right
        sf::FloatRect bounds = lvlText.getLocalBounds();
        lvlText.setPosition(MAP_COLS * TILE_SIZE - bounds.width - 20.f, 12.f);
        
        window.draw(lvlText);
    }
}

void Game::drawHearts(float x, float y, int count) {
    for (int i = 0; i < count; ++i) {
        sf::CircleShape heart(8.f);
        heart.setFillColor(sf::Color::Red);
        heart.setOutlineThickness(1.5f);
        heart.setOutlineColor(sf::Color::White);
        heart.setPosition(x + i * 22.f, y);
        window.draw(heart);
    }
}

void Game::drawMenuScreen(const std::string& title, const std::string& subtitle, sf::Color bgOverlayColor) {
    // Draw translucent background overlay
    sf::RectangleShape overlay(sf::Vector2f(MAP_COLS * TILE_SIZE, MAP_ROWS * TILE_SIZE));
    overlay.setFillColor(bgOverlayColor);
    window.draw(overlay);

    float centerX = MAP_COLS * TILE_SIZE / 2.f;
    float centerY = MAP_ROWS * TILE_SIZE / 2.f;

    // Draw nice UI texts
    if (ResourceManager::getInstance().isFontLoaded()) {
        sf::Font& font = ResourceManager::getInstance().getFont();

        sf::Text titleText;
        titleText.setFont(font);
        titleText.setString(title);
        titleText.setCharacterSize(40);
        titleText.setFillColor(sf::Color::White);
        titleText.setStyle(sf::Text::Bold);
        
        sf::FloatRect tBounds = titleText.getLocalBounds();
        titleText.setOrigin(tBounds.left + tBounds.width / 2.f, tBounds.top + tBounds.height / 2.f);
        titleText.setPosition(centerX, centerY - 30.f);
        
        sf::Text subText;
        subText.setFont(font);
        subText.setString(subtitle);
        subText.setCharacterSize(16);
        subText.setFillColor(sf::Color(200, 200, 200));
        
        sf::FloatRect sBounds = subText.getLocalBounds();
        subText.setOrigin(sBounds.left + sBounds.width / 2.f, sBounds.top + sBounds.height / 2.f);
        subText.setPosition(centerX, centerY + 30.f);

        window.draw(titleText);
        window.draw(subText);
    } else {
        // Fallback drawings if font load failed
        sf::RectangleShape box(sf::Vector2f(200.f, 60.f));
        box.setFillColor(sf::Color(100, 100, 150));
        box.setOutlineThickness(2.f);
        box.setOutlineColor(sf::Color::White);
        box.setOrigin(100.f, 30.f);
        box.setPosition(centerX, centerY);
        window.draw(box);
    }
}

void Game::updateView(unsigned int width, unsigned int height) {
    float windowWidth = static_cast<float>(width);
    float windowHeight = static_cast<float>(height);
    float gameWidth = MAP_COLS * TILE_SIZE;
    float gameHeight = MAP_ROWS * TILE_SIZE;

    float scaleX = windowWidth / gameWidth;
    float scaleY = windowHeight / gameHeight;
    float scale = std::min(scaleX, scaleY);

    sf::View view(sf::FloatRect(0, 0, gameWidth, gameHeight));
    float vpWidth = (gameWidth * scale) / windowWidth;
    float vpHeight = (gameHeight * scale) / windowHeight;
    float vpLeft = (1.f - vpWidth) / 2.f;
    float vpTop = (1.f - vpHeight) / 2.f;

    view.setViewport(sf::FloatRect(vpLeft, vpTop, vpWidth, vpHeight));
    window.setView(view);
}

void Game::toggleFullscreen() {
    isFullscreen = !isFullscreen;
    if (isFullscreen) {
        sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        window.create(desktop, "Maze Quest: Modular Edition", sf::Style::Fullscreen);
    } else {
        window.create(sf::VideoMode(MAP_COLS * TILE_SIZE, MAP_ROWS * TILE_SIZE), 
                      "Maze Quest: Modular Edition", 
                      sf::Style::Default);
    }
    window.setFramerateLimit(60);
    
    // Re-apply letterboxing view scale
    sf::Vector2u size = window.getSize();
    updateView(size.x, size.y);
}
