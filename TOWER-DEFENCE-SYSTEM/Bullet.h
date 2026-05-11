#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.hpp>
#include "Enemy.h"

class bullet {
public:
    sf::CircleShape shape;
    sf::Vector2f    position;
    float    speed = 350.0f;
    bool   active = true;
    float   damage;
    int      towerType;
    bool    isSlowBullet;

    bullet(sf::Vector2f p, float dmg, int type);
    void update(float dt, Enemy* e[], int n);
    void render(sf::RenderWindow& w);
};

#endif
