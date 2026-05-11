#include "Bullet.h"
#include <cmath>

bullet::bullet(sf::Vector2f p, float dmg, int type) {
    shape.setRadius(3.0f);
    shape.setOrigin({ 3.0f, 3.0f });
    position = p;
    shape.setPosition(position);
    damage = dmg;
    towerType = type;
    isSlowBullet = false;

    if (type == 4) { // SLOW constant
        shape.setFillColor(sf::Color::Cyan);
        isSlowBullet = true;
    }
    else {
        shape.setFillColor(sf::Color::Yellow);
    }
}

void bullet::update(float dt, Enemy* e[], int n) {
    Enemy* target = nullptr;
    float  minDist = 99999.0f;

    for (int i = 0; i < n; i++) {
        if (!e[i] || e[i]->isDead())
            continue;
        float dx = e[i]->position.x - position.x;
        float dy = e[i]->position.y - position.y;
        float d = std::sqrt(dx * dx + dy * dy);
        if (d < minDist) {
            minDist = d;
            target = e[i];
        }
    }

    if (!target) {
        active = false;
        return;
    }

    sf::Vector2f dir = target->position - position;
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (len > 0.0f) {
        dir /= len;
        position += dir * speed * dt;
    }
    shape.setPosition(position);

    for (int i = 0; i < n; i++) {
        if (!e[i] || e[i]->isDead())
            continue;
        float dx = e[i]->position.x - position.x;
        float dy = e[i]->position.y - position.y;
        if (std::sqrt(dx * dx + dy * dy) < 15.0f) {
            if (!isSlowBullet)
                e[i]->takeDamage(damage);
            active = false;
            return;
        }
    }
}

void bullet::render(sf::RenderWindow& w) { w.draw(shape); }