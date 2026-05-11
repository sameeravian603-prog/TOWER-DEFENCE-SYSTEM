#ifndef GAMEOVERSCREEN_H
#define GAMEOVERSCREEN_H

#include <SFML/Graphics.hpp>

class GameOverScreen {
public:
    sf::Texture overlayTexture;
    sf::Sprite  overlaySprite;
    sf::Texture playAgainTexture;
    sf::Sprite  playAgainSprite;
    bool  isWin;

    GameOverScreen(bool win, sf::Font& font);
    bool playAgainClicked(sf::Vector2f mp);
    void updateHover(sf::Vector2f mp);
    void draw(sf::RenderWindow& w);
};

#endif
