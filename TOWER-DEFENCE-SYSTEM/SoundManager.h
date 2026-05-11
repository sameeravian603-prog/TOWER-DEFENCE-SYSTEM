#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include <SFML/Audio.hpp>

class SoundManager {
public:
    sf::SoundBuffer hitSoundBuffer;
    sf::SoundBuffer popSoundBuffer;
    sf::SoundBuffer bgMusicBuffer;
    sf::SoundBuffer menuSoundBuffer;

    sf::Sound hitSound;
    sf::Sound popSound;
    sf::Sound bgMusic;
    sf::Sound menuSound;

    float musicVolume = 50.0f;
    float sfxVolume = 75.0f;

    SoundManager();
    void playHitSound();
    void playPopSound();
    void playMenuSound();
    void startBackgroundMusic();
    void stopBackgroundMusic();
    void applyMusicVolume();
    void applySfxVolume();
};

#endif