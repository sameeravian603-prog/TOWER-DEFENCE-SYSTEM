#include "Tower.h"

Tower::Tower(sf::Vector2f p, float r, float f, int type, int towerCost) : sprite(texture) {
    range = r; fireRate = f; towerType = type; cost = towerCost;
    sprite.setPosition(p);
    sf::FloatRect b = sprite.getLocalBounds();
    sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f });
}

void Tower::update(float dt) { timer += dt; }

void Tower::render(sf::RenderWindow& w) {
    w.draw(sprite);
}