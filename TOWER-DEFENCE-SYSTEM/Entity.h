#ifndef ENTITY_H
#define ENTITY_H

#include <SFML/Graphics.hpp>

class entity {
public:
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    virtual ~entity() {}
};

#endif
