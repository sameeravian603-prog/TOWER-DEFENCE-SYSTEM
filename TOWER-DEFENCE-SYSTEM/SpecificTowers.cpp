#include "SpecificTowers.h"
#include <cmath>

CannonTower::CannonTower(sf::Vector2f p) : Tower(p, 180.0f, 1.2f, 1, 120) {
    if (texture.loadFromFile("canontoweroop.png")) {
        sprite.setTexture(texture, true);
        sprite.setScale({ 0.15f, 0.15f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f });
        sprite.setPosition(p);
    }
}

void CannonTower::shoot(Enemy* e[], int n, bullet* b[], int& bc) {
    if (timer < fireRate)
        return;
    for (int i = 0; i < n; i++) {
        if (!e[i] || e[i]->isDead())
            continue;
        float dx = e[i]->position.x - sprite.getPosition().x;
        float dy = e[i]->position.y - sprite.getPosition().y;
        if (std::sqrt(dx * dx + dy * dy) < range) {
            if (bc < 5000)
                b[bc++] = new bullet(sprite.getPosition(), 15.0f, 1);
            timer = 0.0f;
            break;
        }
    }
}

SniperTower::SniperTower(sf::Vector2f p) : Tower(p, 400.0f, 2.0f, 2, 200) {
    if (texture.loadFromFile("snipertoweroop.png")) {
        sprite.setTexture(texture, true); sprite.setScale({ 0.15f, 0.15f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f }); sprite.setPosition(p);
    }
}

void SniperTower::shoot(Enemy* e[], int n, bullet* b[], int& bc) {
    if (timer < fireRate)
        return;
    for (int i = 0; i < n; i++) {
        if (!e[i] || e[i]->isDead())
            continue;
        if (bc < 5000) {
            b[bc++] = new bullet(sprite.getPosition(), 25.0f, 2);
            timer = 0.0f;
            break;
        }
    }
}

MachineGunTower::MachineGunTower(sf::Vector2f p) : Tower(p, 150.0f, 0.4f, 3, 70) {
    if (texture.loadFromFile("machinetoweropp.png")) {
        sprite.setTexture(texture, true); sprite.setScale({ 0.15f, 0.15f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f }); sprite.setPosition(p);
    }
}

void MachineGunTower::shoot(Enemy* e[], int n, bullet* b[], int& bc) {
    if (timer < fireRate)
        return;
    for (int i = 0; i < n; i++) {
        if (!e[i] || e[i]->isDead()) continue;
        float dx = e[i]->position.x - sprite.getPosition().x;
        float dy = e[i]->position.y - sprite.getPosition().y;
        if (std::sqrt(dx * dx + dy * dy) < range) {
            if (bc < 5000)
                b[bc++] = new bullet(sprite.getPosition(), 5.0f, 3);
            timer = 0.0f;
            break;
        }
    }
}

SlowTower::SlowTower(sf::Vector2f p) : Tower(p, 140.0f, 2.5f, 4, 50) {
    if (texture.loadFromFile("ssnipertoweroop.png")) {
        sprite.setTexture(texture, true); sprite.setScale({ 0.15f, 0.15f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f }); sprite.setPosition(p);
    }
}

void SlowTower::shoot(Enemy* e[], int n, bullet* b[], int& bc) {
    if (timer < fireRate) return;
    for (int i = 0; i < n; i++) {
        if (!e[i] || e[i]->isDead()) continue;
        float dx = e[i]->position.x - sprite.getPosition().x;
        float dy = e[i]->position.y - sprite.getPosition().y;
        if (std::sqrt(dx * dx + dy * dy) < range) {
            e[i]->applySlow(4.0f);
            if (bc < 5000) b[bc++] = new bullet(sprite.getPosition(), 0.0f, 4);
            timer = 0.0f; break;
        }
    }
}