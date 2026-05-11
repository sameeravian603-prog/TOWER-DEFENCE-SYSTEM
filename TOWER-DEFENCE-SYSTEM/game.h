#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "SoundManager.h"
#include "SpecificEnemies.h"
#include "SpecificTowers.h"
#include "SettingsPanel.h"
#include "GameOverScreen.h"

struct Wave {
    int   enemyCount;
    float spawnDelay;
    float enemyHealthMultiplier;
    float enemySpeedMultiplier;
};

class game {
    sf::RenderWindow window;

    sf::Texture bgtexture, stoneTexture, goldBarTexture;
    sf::Sprite  bgsprite, stoneSprite, goldBarSprite;

    sf::Texture cannonBtnTexture, sniperBtnTexture, machineBtnTexture,
        slowBtnTexture, resumeBtnTexture;
    sf::Sprite  cannonBtnSprite, sniperBtnSprite, machineBtnSprite,
        slowBtnSprite, resumeBtnSprite;

    sf::Texture menuTexture;
    sf::Sprite  menuSprite;
    bool showMenu;

    sf::RectangleShape startGameBtn, settingsBtn, exitBtn;
    sf::Text startGameText, settingsText, exitText;

    bool showSettings;

    SettingsPanel* settingsPanel = nullptr;
    GameOverScreen* gameOverScreen = nullptr;

    Enemy* enemies[200];
    bullet* bullets[5000];
    Tower* towers[50];

    SoundManager soundManager;

    int  maxEnemies = 200;
    int  bulletCount = 0;
    int  towerCount = 0;
    int  selectedTower = 0; // NONE = 0
    int  score = 0;
    int  gold = 150;
    int  currentWave = 0;
    int  lives = 10;
    bool waveInProgress = false;
    bool gameWon = false;
    bool gameLost = false;
    bool isPaused = false;

    sf::RectangleShape waveProgressBarBg, waveProgressBarFill;
    sf::Text  waveProgressText;

    sf::RectangleShape pauseOverlay, pauseMenuPanel;
    sf::Text pauseTitleText;
    sf::RectangleShape pauseResumeBtn, pauseRestartBtn, pauseExitMenuBtn;
    sf::Text pauseResumeBtnText, pauseRestartBtnText, pauseExitMenuBtnText;

    sf::Font font;
    sf::Text scoreText, goldText, timerText,
        notEnoughGoldText, livesText, placementErrorText;

    sf::Clock clock;
    float spawnTimer = 0.0f;
    int   spawnIndex = 0;
    int   enemiesInCurrentWave = 0;
    int   enemiesKilledInWave = 0;
    int   enemiesReachedEndInWave = 0;

    float waveTimer = 0.0f;
    float waveDelay = 0.0f;
    bool  waitingForNextWave = false;

    float notEnoughGoldTimer = 0.0f;
    float placementErrorTimer = 0.0f;

    Wave waves[5];

    float distanceToSegment(sf::Vector2f p, sf::Vector2f a, sf::Vector2f b);
    bool isValidTowerPosition(sf::Vector2f pos);
    void showPlacementError();
    void showNotEnoughGold();
    void updateWaveProgressBar();
    void centerTextInRect(sf::Text& text, const sf::RectangleShape& rect);
    void createGameOverScreen(bool win);

public:
    game();
    ~game();

    void handleSettingsMousePressed(sf::Vector2f mp);
    void handleSettingsMouseMoved(sf::Vector2f mp);
    void handleSettingsMouseReleased();
    void applyMusicDrag(float mx);
    void applySfxDrag(float mx);
    void loseLife();
    void goToMenu();
    void restartGame();
    void togglePause();
    void addGold(int amount);
    bool canAfford(int cost);
    void startNextWave();
    void EnemyReachedEnd();
    Enemy* createScaledEnemy(int type, float hpM, float spM);
    void spawnWaveEnemies(float dt);
    void updateButtonHover(sf::Vector2f mp);
    void run();
    void render();
};

#endif
