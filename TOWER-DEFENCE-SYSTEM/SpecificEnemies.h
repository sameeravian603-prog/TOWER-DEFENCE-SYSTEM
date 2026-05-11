#ifndef SPECIFICENEMIES_H
#define SPECIFICENEMIES_H

#include "Enemy.h"

class BasicEnemy : public Enemy {
public:
    BasicEnemy(SoundManager* sm);
    void update(float dt) override;
};

class FastEnemy : public Enemy {
public:
    FastEnemy(SoundManager* sm);
    void update(float dt) override;
};

class TankEnemy : public Enemy {
public:
    TankEnemy(SoundManager* sm);
    void update(float dt) override;
};

class FlyingEnemy : public Enemy {
public:
    FlyingEnemy(SoundManager* sm);
    void update(float dt) override;
};

#endif
