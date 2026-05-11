#include "SpecificEnemies.h"

BasicEnemy::BasicEnemy(SoundManager* sm) : Enemy(40.0f, 65.0f, 50, normalPath, normalPathSize, sm) {
    if (texture.loadFromFile("basicenemyoop.png")) {
        sprite.setTexture(texture, true);
        sprite.setScale({ 0.2f, 0.2f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f });
        sprite.setPosition(position);
    }
}
void BasicEnemy::update(float dt) {
    updateDamageCooldown(dt);
    move(dt);
}

FastEnemy::FastEnemy(SoundManager* sm) : Enemy(25.0f, 110.0f, 60, normalPath, normalPathSize, sm) {
    if (texture.loadFromFile("fastenemyoop.png")) {
        sprite.setTexture(texture, true);
        sprite.setScale({ 0.2f, 0.2f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f });
        sprite.setPosition(position);
    }
}
void FastEnemy::update(float dt) { updateDamageCooldown(dt); move(dt); }

TankEnemy::TankEnemy(SoundManager* sm) : Enemy(200.0f, 35.0f, 120, normalPath, normalPathSize, sm) {
    if (texture.loadFromFile("tankenemyoop.png")) {
        sprite.setTexture(texture, true);
        sprite.setScale({ 0.13f, 0.13f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f });
        sprite.setPosition(position);
    }
}
void TankEnemy::update(float dt) {
    updateDamageCooldown(dt);
    move(dt);
}

FlyingEnemy::FlyingEnemy(SoundManager* sm) : Enemy(35.0f, 85.0f, 75, flyingPath, flyingPathSize, sm) {
    if (texture.loadFromFile("flyingenemyoop.png")) {
        sprite.setTexture(texture, true);
        sprite.setScale({ 0.13f, 0.13f });
        sf::FloatRect b = sprite.getLocalBounds();
        sprite.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f });
        sprite.setPosition(position);
    }
}
void FlyingEnemy::update(float dt) { updateDamageCooldown(dt); move(dt); }