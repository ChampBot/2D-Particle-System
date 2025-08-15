#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <cstdint> 
#include "Particle.h"

float randomFloat(float min, float max) {
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
}

int main()
{
    srand(static_cast<unsigned int>(time(0)));

    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "Particle System"); 
    window.setFramerateLimit(60);

    std::vector<Particle> particles;
    sf::CircleShape particleShape(2.f);
    sf::Vector2f emitterPosition(window.getSize().x / 2.f, window.getSize().y - 50.f);
    sf::Clock clock;

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        sf::Time dt = clock.restart();
        int particlesToEmitThisFrame = 5;
        for (int i = 0; i < particlesToEmitThisFrame; ++i)
        {
            float angle = randomFloat(250.f, 290.f);
            float speed = randomFloat(150.f, 250.f);
            sf::Vector2f velocity = {
                std::cos(angle * 3.14159f / 180.f) * speed,
                std::sin(angle * 3.14159f / 180.f) * speed
            };
            sf::Time lifetime = sf::seconds(randomFloat(1.5f, 3.0f));
            particles.emplace_back(emitterPosition, velocity, lifetime);
        }

        for (auto& p : particles)
        {
            p.update(dt);
        }

        particles.erase(
            std::remove_if(particles.begin(), particles.end(), [](const Particle& p) {
                return p.getRemainingLifetime() <= sf::Time::Zero;
                }),
            particles.end()
        );
        window.clear(sf::Color(10, 10, 20));

        for (auto& p : particles)
        {
            particleShape.setPosition(p.getPosition());

            float lifeRatio = p.getRemainingLifetime().asSeconds() / p.getTotalLifetime().asSeconds();
            uint8_t alpha = static_cast<uint8_t>(lifeRatio * 255);
            particleShape.setFillColor(sf::Color(255, 200, 150, alpha));

            window.draw(particleShape);
        }

        window.display();
    }

    return 0;
}