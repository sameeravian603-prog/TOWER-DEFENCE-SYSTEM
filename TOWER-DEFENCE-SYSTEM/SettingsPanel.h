#ifndef SETTINGSPANEL_H
#define SETTINGSPANEL_H

#include <SFML/Graphics.hpp>

class SettingsPanel {
public:
    sf::RectangleShape panel;
    sf::RectangleShape overlay;
    sf::Text titleText;
    sf::Text musicLabel;
    sf::RectangleShape musicTrack;
    sf::RectangleShape musicFill;
    sf::CircleShape musicHandle;
    sf::Text musicValText;
    sf::Text sfxLabel;
    sf::RectangleShape sfxTrack;
    sf::RectangleShape sfxFill;
    sf::CircleShape sfxHandle;
    sf::Text sfxValText;
    sf::RectangleShape backBtn;
    sf::Text backText;

    static constexpr float TRACK_X = 310.0f;
    static constexpr float TRACK_W = 280.0f;
    static constexpr float TRACK_H = 8.0f;
    static constexpr float HANDLE_R = 10.0f;
    static constexpr float MUSIC_Y = 220.0f;
    static constexpr float SFX_Y = 310.0f;

    bool draggingMusic = false;
    bool draggingSfx = false;

    SettingsPanel(sf::Font& font);
    void buildTrack(sf::RectangleShape& track, float cy);
    void buildFill(sf::RectangleShape& fill, float cy);
    void buildHandle(sf::CircleShape& handle, float cy);
    void syncMusic(float vol);
    void syncSfx(float vol);
    float mouseToVol(float mx);
    bool backClicked(sf::Vector2f mp);
    bool musicHandleClicked(sf::Vector2f mp);
    bool sfxHandleClicked(sf::Vector2f mp);
    void updateHover(sf::Vector2f mp);
    void draw(sf::RenderWindow& w);
};

#endif
