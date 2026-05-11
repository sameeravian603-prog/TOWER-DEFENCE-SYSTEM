#ifndef TOWER_H
#define TOWER_H

#include <SFML/Graphics.hpp>
#include "Enemy.h"
#include "Bullet.h"

class Tower {
public:
    sf::Sprite  sprite;
    sf::Texture texture;
    float range, fireRate, timer = 0.0f;
    int   towerType;
    int   cost;

    Tower(sf::Vector2f p, float r, float f, int type, int towerCost);
    virtual void shoot(Enemy* e[], int n, bullet* b[], int& bc) = 0;
    void update(float dt);
    void render(sf::RenderWindow& w);
    virtual ~Tower() {}
};

#endif
