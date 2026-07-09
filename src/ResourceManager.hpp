#ifndef RESOURCE_MANAGER_HPP
#define RESOURCE_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>

class ResourceManager {
public:
    static ResourceManager& getInstance() {
        static ResourceManager instance;
        return instance;
    }

    sf::Font& getFont() {
        return font;
    }

    bool loadResources() {
        // Try multiple standard Windows font locations
        std::vector<std::string> fontPaths = {
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/consolas.ttf",
            "C:/Windows/Fonts/segoeui.ttf",
            "C:/Windows/Fonts/tahoma.ttf",
            "arial.ttf" // Local fallback
        };

        for (const auto& path : fontPaths) {
            if (font.loadFromFile(path)) {
                std::cout << "Successfully loaded font: " << path << std::endl;
                fontLoaded = true;
                return true;
            }
        }

        std::cerr << "Warning: Could not load any system font! UI text rendering might not work." << std::endl;
        fontLoaded = false;
        return false;
    }

    bool isFontLoaded() const {
        return fontLoaded;
    }

private:
    ResourceManager() : fontLoaded(false) {}
    ~ResourceManager() = default;
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;

    sf::Font font;
    bool fontLoaded;
};

#endif // RESOURCE_MANAGER_HPP
