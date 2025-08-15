#pragma once
#include <SFML/Graphics.hpp>

class Particle
{
public:
    Particle(sf::Vector2f position, sf::Vector2f velocity, sf::Time lifetime);
    void update(sf::Time dt);

    sf::Vector2f getPosition() const; 
    sf::Time getRemainingLifetime() const; 
    sf::Time getTotalLifetime() const; 

private:
    sf::Vector2f m_Position;
    sf::Vector2f m_Velocity;
    sf::Time m_TotalLifetime;
    sf::Time m_RemainingLifetime;
};
