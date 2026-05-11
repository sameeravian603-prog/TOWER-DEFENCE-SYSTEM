#ifndef SPECIFICTOWERS_H
#define SPECIFICTOWERS_H

#include "Tower.h"

class CannonTower : public Tower {
public:
    CannonTower(sf::Vector2f p);
    void shoot(Enemy* e[], int n, bullet* b[], int& bc) override;
};

class SniperTower : public Tower {
public:
    SniperTower(sf::Vector2f p);
    void shoot(Enemy* e[], int n, bullet* b[], int& bc) override;
};

class MachineGunTower : public Tower {
public:
    MachineGunTower(sf::Vector2f p);
    void shoot(Enemy* e[], int n, bullet* b[], int& bc) override;
};

class SlowTower : public Tower {
public:
    SlowTower(sf::Vector2f p);
    void shoot(Enemy* e[], int n, bullet* b[], int& bc) override;
};

#endif
