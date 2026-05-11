#include "Enemy.h"
#include <cmath>

Enemy::Enemy(float h, float s, int reward,
    sf::Vector2f* path, int pathSize, SoundManager* sm)
    : sprite(texture), soundManager(sm)
{
    hp = maxHp = h;
    speed = baseSpeed = s;
    goldReward = reward;
    currentPath = path;
    currentPathSize = pathSize;

    hpBar.setSize({ 20.0f, 4.0f });
    hpBar.setFillColor(sf::Color::Red);
    position = currentPath[0];

    slowEffect.setRadius(15.0f);
    slowEffect.setFillColor(sf::Color(100, 100, 255, 100));
    slowEffect.setOutlineColor(sf::Color::Cyan);
    slowEffect.setOutlineThickness(2.0f);
    slowEffect.setOrigin({ 15.0f, 15.0f });
}

void Enemy::takeDamage(float d) {
    if (!canBeDamaged) return;
    hp -= d;
    if (hp <= 0) {
        alive = false;
        if (soundManager) soundManager->playPopSound();
    }
    else {
        if (soundManager) soundManager->playHitSound();
    }
    canBeDamaged = false;
    damageCooldown = 0.2f;
}

void Enemy::updateDamageCooldown(float dt) {
    if (!canBeDamaged) {
        damageCooldown -= dt;
        if (damageCooldown <= 0)
            canBeDamaged = true;
    }
}

bool Enemy::isDead() {
    return !alive;
}

bool Enemy::hasReachedEnd() {
    return reachedEnd;
}

void Enemy::applySlow(float t) {
    slowed = true;
    slowTimer = t;
    speed = baseSpeed * 0.5f;
}

void Enemy::move(float dt) {
    if (!alive) return;

    if (slowed) {
        slowTimer -= dt;
        if (slowTimer <= 0) { slowed = false; speed = baseSpeed; }
    }

    if (currentPoint >= currentPathSize) {
        reachedEnd = true;
        alive = false;
        return;
    }

    sf::Vector2f target = currentPath[currentPoint];
    sf::Vector2f dir = target - position;
    float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (len < 5.0f) {
        currentPoint++;
    }
    else {
        dir /= len;
        position += dir * speed * dt;
    }

    sprite.setPosition(position);
    slowEffect.setPosition(position);

    hpBar.setSize({ 20.0f * (hp / maxHp), 4.0f });
    hpBar.setPosition({ position.x - 10.0f, position.y - 20.0f });

    if (slowed) {
        float pulse = 0.5f + std::sin(slowTimer * 15.0f) * 0.3f;
        slowEffect.setRadius(12.0f + (1.0f - pulse) * 8.0f);
        slowEffect.setOrigin({ slowEffect.getRadius(), slowEffect.getRadius() });
    }
}

void Enemy::render(sf::RenderWindow& w) {
    if (!alive) return;
    if (slowed) w.draw(slowEffect);
    w.draw(sprite);
    w.draw(hpBar);
}