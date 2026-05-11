#include "GameOverScreen.h"

GameOverScreen::GameOverScreen(bool win, sf::Font& font) : overlaySprite(overlayTexture), playAgainSprite(playAgainTexture) {
    isWin = win;

    if (isWin) {
        overlayTexture.loadFromFile("gamewon.png");
    }
    else {
        overlayTexture.loadFromFile("gamelost.png");
    }
    overlaySprite.setTexture(overlayTexture, true);

    sf::FloatRect ob = overlaySprite.getLocalBounds();
    float scaleX = 900.0f / ob.size.x;
    float scaleY = 507.0f / ob.size.y;
    overlaySprite.setScale({ scaleX, scaleY });
    overlaySprite.setPosition({ 0.0f, 0.0f });

    playAgainTexture.loadFromFile("playagain.png");
    playAgainSprite.setTexture(playAgainTexture, true);

    sf::FloatRect pb = playAgainSprite.getLocalBounds();
    float btnScale = 200.0f / pb.size.x;
    playAgainSprite.setScale({ btnScale, btnScale });
    playAgainSprite.setOrigin({ pb.size.x / 2.0f, pb.size.y / 2.0f });
    playAgainSprite.setPosition({ 450.0f, 430.0f });
}

bool GameOverScreen::playAgainClicked(sf::Vector2f mp) {
    return playAgainSprite.getGlobalBounds().contains(mp);
}

void GameOverScreen::updateHover(sf::Vector2f mp) {
    if (playAgainSprite.getGlobalBounds().contains(mp)) {
        playAgainSprite.setColor(sf::Color(255, 255, 150));
    }
    else {
        playAgainSprite.setColor(sf::Color::White);
    }
}

void GameOverScreen::draw(sf::RenderWindow& w) {
    w.draw(overlaySprite);
    w.draw(playAgainSprite);
}