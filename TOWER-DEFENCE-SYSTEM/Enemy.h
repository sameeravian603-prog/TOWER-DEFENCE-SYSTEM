#ifndef ENEMY_H
#define ENEMY_H

#include "Entity.h"
#include "SoundManager.h"

// External path arrays (defined in main.cpp)
extern sf::Vector2f normalPath[];
extern int normalPathSize;
extern sf::Vector2f flyingPath[];
extern int flyingPathSize;

class Enemy : public entity {
public:
    sf::Sprite   sprite;
    sf::Texture    texture;
    sf::RectangleShape  hpBar;
    sf::CircleShape  slowEffect;

    sf::Vector2f position;
    int  currentPoint = 0;

    float hp, maxHp;
    float speed, baseSpeed;
    bool  alive = true;
    bool  canBeDamaged = true;
    float damageCooldown = 0.0f;
    bool  reachedEnd = false;

    float slowTimer = 0;
    bool  slowed = false;

    int goldReward;

    SoundManager* soundManager;
    sf::Vector2f* currentPath;
    int            currentPathSize;

    Enemy(float h, float s, int reward,
        sf::Vector2f* path, int pathSize, SoundManager* sm);

    void takeDamage(float d);
    void updateDamageCooldown(float dt);
    bool isDead();
    bool hasReachedEnd();
    void applySlow(float t);
    void move(float dt);
    void render(sf::RenderWindow& w) override;
};

#endif
