#include "Particle.h"

Particle::Particle(sf::Vector2f position, sf::Vector2f velocity, sf::Time lifetime)
{
    m_Position = position;
    m_Velocity = velocity;
    m_TotalLifetime = lifetime;
    m_RemainingLifetime = lifetime;
}

void Particle::update(sf::Time dt)
{
    m_RemainingLifetime -= dt;
    m_Velocity.y += 50.0f * dt.asSeconds();
    m_Position += m_Velocity * dt.asSeconds();
}

sf::Vector2f Particle::getPosition() const
{
    return m_Position;
}

sf::Time Particle::getRemainingLifetime() const 
{
    return m_RemainingLifetime;
}

sf::Time Particle::getTotalLifetime() const 
{
    return m_TotalLifetime;
}