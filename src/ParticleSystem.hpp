#ifndef PARTICLE_SYSTEM_HPP
#define PARTICLE_SYSTEM_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <cmath>

struct Particle {
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;
    float maxLifetime;
    float size;
};

class ParticleSystem {
public:
    void emit(sf::Vector2f position, sf::Color color, int count = 5, float speed = 80.f, float size = 4.f) {
        for (int i = 0; i < count; ++i) {
            float angle = (std::rand() % 360) * 3.14159f / 180.f;
            float rSpeed = (std::rand() % 50 + 50) / 100.f * speed;
            
            Particle p;
            p.position = position;
            p.velocity = {std::cos(angle) * rSpeed, std::sin(angle) * rSpeed};
            p.color = color;
            p.lifetime = 0.f;
            p.maxLifetime = (std::rand() % 100 + 50) / 100.f * 0.8f; // 0.4 to 1.2 seconds
            p.size = size;
            
            particles.push_back(p);
        }
    }

    void update(float dt) {
        for (auto it = particles.begin(); it != particles.end();) {
            it->lifetime += dt;
            if (it->lifetime >= it->maxLifetime) {
                it = particles.erase(it);
            } else {
                it->position += it->velocity * dt;
                // Fade out
                float ratio = it->lifetime / it->maxLifetime;
                it->color.a = static_cast<sf::Uint8>((1.f - ratio) * 255.f);
                
                // Slow down slightly (drag)
                it->velocity *= (1.f - 0.5f * dt);
                ++it;
            }
        }
    }

    void draw(sf::RenderTarget& target) {
        sf::RectangleShape shape;
        for (const auto& p : particles) {
            shape.setSize({p.size, p.size});
            shape.setOrigin(p.size / 2.f, p.size / 2.f);
            shape.setPosition(p.position);
            shape.setFillColor(p.color);
            target.draw(shape);
        }
    }

    void clear() {
        particles.clear();
    }

private:
    std::vector<Particle> particles;
};

#endif // PARTICLE_SYSTEM_HPP
