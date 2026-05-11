#include "SettingsPanel.h"
#include <string>

SettingsPanel::SettingsPanel(sf::Font& font) :
    titleText(font),
    musicLabel(font), musicValText(font),
    sfxLabel(font), sfxValText(font),
    backText(font)
{
    overlay.setSize({ 900.0f, 507.0f });
    overlay.setPosition({ 0.0f, 0.0f });
    overlay.setFillColor(sf::Color(0, 0, 0, 190));

    panel.setSize({ 400.0f, 300.0f });
    panel.setPosition({ 250.0f, 100.0f });
    panel.setFillColor(sf::Color(15, 15, 35, 240));
    panel.setOutlineThickness(3.0f);
    panel.setOutlineColor(sf::Color(212, 175, 55));

    titleText.setString("SETTINGS");
    titleText.setCharacterSize(30);
    titleText.setFillColor(sf::Color(212, 175, 55));
    titleText.setStyle(sf::Text::Bold);

    sf::FloatRect tb = titleText.getLocalBounds();
    titleText.setOrigin({ tb.position.x + tb.size.x / 2.0f, tb.position.y + tb.size.y / 2.0f });
    titleText.setPosition({ 450.0f, 130.0f });

    musicLabel.setString("Music Volume");
    musicLabel.setCharacterSize(16);
    musicLabel.setFillColor(sf::Color::White);
    musicLabel.setPosition({ TRACK_X, MUSIC_Y - 35.0f });

    buildTrack(musicTrack, MUSIC_Y);
    buildFill(musicFill, MUSIC_Y);
    buildHandle(musicHandle, MUSIC_Y);
    musicHandle.setFillColor(sf::Color(212, 175, 55));

    musicValText.setCharacterSize(14);
    musicValText.setFillColor(sf::Color::White);
    musicValText.setPosition({ TRACK_X + TRACK_W + 14.0f, MUSIC_Y - 8.0f });

    sfxLabel.setString("SFX Volume");
    sfxLabel.setCharacterSize(16);
    sfxLabel.setFillColor(sf::Color::White);
    sfxLabel.setPosition({ TRACK_X, SFX_Y - 35.0f });

    buildTrack(sfxTrack, SFX_Y);
    buildFill(sfxFill, SFX_Y);
    buildHandle(sfxHandle, SFX_Y);
    sfxHandle.setFillColor(sf::Color(100, 200, 255));

    sfxValText.setCharacterSize(14);
    sfxValText.setFillColor(sf::Color::White);
    sfxValText.setPosition({ TRACK_X + TRACK_W + 14.0f, SFX_Y - 8.0f });

    backBtn.setSize({ 130.0f, 42.0f });
    backBtn.setPosition({ 385.0f, 355.0f });
    backBtn.setFillColor(sf::Color(160, 40, 40));
    backBtn.setOutlineThickness(2.0f);
    backBtn.setOutlineColor(sf::Color(220, 100, 100));

    backText.setString("BACK");
    backText.setCharacterSize(20);
    backText.setFillColor(sf::Color::White);
    backText.setStyle(sf::Text::Bold);

    sf::FloatRect bb = backText.getLocalBounds();
    backText.setOrigin({ bb.position.x + bb.size.x / 2.0f, bb.position.y + bb.size.y / 2.0f });
    backText.setPosition({ 450.0f, 376.5f });
}

void SettingsPanel::buildTrack(sf::RectangleShape& track, float cy) {
    track.setSize({ TRACK_W, TRACK_H });
    track.setPosition({ TRACK_X, cy - TRACK_H / 2.0f });
    track.setFillColor(sf::Color(70, 70, 90));
    track.setOutlineThickness(1.0f);
    track.setOutlineColor(sf::Color(120, 120, 150));
}

void SettingsPanel::buildFill(sf::RectangleShape& fill, float cy) {
    fill.setSize({ 0.0f, TRACK_H });
    fill.setPosition({ TRACK_X, cy - TRACK_H / 2.0f });
    fill.setFillColor(sf::Color(212, 175, 55, 200));
}

void SettingsPanel::buildHandle(sf::CircleShape& handle, float cy) {
    handle.setRadius(HANDLE_R);
    handle.setOrigin({ HANDLE_R, HANDLE_R });
    handle.setPosition({ TRACK_X, cy });
    handle.setOutlineThickness(2.0f);
    handle.setOutlineColor(sf::Color::White);
}

void SettingsPanel::syncMusic(float vol) {
    float t = vol / 100.0f;
    musicFill.setSize({ TRACK_W * t, TRACK_H });
    musicHandle.setPosition({ TRACK_X + TRACK_W * t, MUSIC_Y });
    musicValText.setString(std::to_string((int)vol));
}

void SettingsPanel::syncSfx(float vol) {
    float t = vol / 100.0f;
    sfxFill.setSize({ TRACK_W * t, TRACK_H });
    sfxHandle.setPosition({ TRACK_X + TRACK_W * t, SFX_Y });
    sfxValText.setString(std::to_string((int)vol));
}

float SettingsPanel::mouseToVol(float mx) {
    float t = (mx - TRACK_X) / TRACK_W;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return t * 100.0f;
}

bool SettingsPanel::backClicked(sf::Vector2f mp) {
    return backBtn.getGlobalBounds().contains(mp);
}

bool SettingsPanel::musicHandleClicked(sf::Vector2f mp) {
    sf::Vector2f hPos = musicHandle.getPosition();
    float dx = mp.x - hPos.x;
    float dy = mp.y - hPos.y;
    return (std::sqrt(dx * dx + dy * dy) < HANDLE_R + 6.0f) || musicTrack.getGlobalBounds().contains(mp);
}

bool SettingsPanel::sfxHandleClicked(sf::Vector2f mp) {
    sf::Vector2f hPos = sfxHandle.getPosition();
    float dx = mp.x - hPos.x;
    float dy = mp.y - hPos.y;
    return (std::sqrt(dx * dx + dy * dy) < HANDLE_R + 6.0f) || sfxTrack.getGlobalBounds().contains(mp);
}

void SettingsPanel::updateHover(sf::Vector2f mp) {
    if (backBtn.getGlobalBounds().contains(mp)) {
        backBtn.setFillColor(sf::Color(200, 60, 60));
    }
    else {
        backBtn.setFillColor(sf::Color(160, 40, 40));
    }
}

void SettingsPanel::draw(sf::RenderWindow& w) {
    w.draw(overlay);
    w.draw(panel);
    w.draw(titleText);
    w.draw(musicLabel);
    w.draw(musicTrack);
    w.draw(musicFill);
    w.draw(musicHandle);
    w.draw(musicValText);
    w.draw(sfxLabel);
    w.draw(sfxTrack);
    w.draw(sfxFill);
    w.draw(sfxHandle);
    w.draw(sfxValText);
    w.draw(backBtn);
    w.draw(backText);
}