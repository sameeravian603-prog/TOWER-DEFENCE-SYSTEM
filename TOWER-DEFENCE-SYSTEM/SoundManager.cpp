#include "SoundManager.h"

SoundManager::SoundManager()
    : hitSound(hitSoundBuffer), popSound(popSoundBuffer),
    bgMusic(bgMusicBuffer), menuSound(menuSoundBuffer)
{
    if (hitSoundBuffer.loadFromFile("attach.wav")) {
        hitSound.setBuffer(hitSoundBuffer);
        hitSound.setVolume(sfxVolume);
    }
    if (popSoundBuffer.loadFromFile("pop.wav")) {
        popSound.setBuffer(popSoundBuffer);
        popSound.setVolume(sfxVolume);
    }
    if (bgMusicBuffer.loadFromFile("bg.wav")) {
        bgMusic.setBuffer(bgMusicBuffer);
        bgMusic.setLooping(true);
        bgMusic.setVolume(musicVolume);
    }
    if (menuSoundBuffer.loadFromFile("menu.wav")) {
        menuSound.setBuffer(menuSoundBuffer);
        menuSound.setVolume(sfxVolume);
    }
}

void SoundManager::playHitSound() { hitSound.play(); }
void SoundManager::playPopSound() { popSound.play(); }
void SoundManager::playMenuSound() { menuSound.play(); }
void SoundManager::startBackgroundMusic() { bgMusic.play(); }
void SoundManager::stopBackgroundMusic() { bgMusic.stop(); }
void SoundManager::applyMusicVolume() { bgMusic.setVolume(musicVolume); }
void SoundManager::applySfxVolume() {
    hitSound.setVolume(sfxVolume);
    popSound.setVolume(sfxVolume);
    menuSound.setVolume(sfxVolume);
}