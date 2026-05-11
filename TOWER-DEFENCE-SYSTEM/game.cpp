#include "Game.h"

// ================= PATH DEFINITIONS =================
sf::Vector2f normalPath[] = {
    {7,121},{121,119},{229,138},{247,161},{253,205},
    {256,281},{270,382},{302,407},{354,420},{426,416},
    {455,388},{469,350},{471,294},{470,217},{477,143},
    {504,89},{549,80},{609,79},{677,88},{703,124},
    {712,189},{715,253},{731,310},{786,317},{831,318},{885,316}
};
int normalPathSize = 26;

sf::Vector2f flyingPath[] = {
    {42,124},{153,133},{262,157},{341,175},{431,188},
    {522,208},{627,241},{729,276},{827,304},{875,316}
};
int flyingPathSize = 10;

// ================= TYPES CONSTANTS =================
const int NONE = 0;
const int CANNON = 1;
const int SNIPER = 2;
const int MACHINE = 3;
const int SLOW = 4;

// Tower costs
const int CANNON_COST = 120;
const int SNIPER_COST = 200;
const int MACHINE_COST = 70;
const int SLOW_COST = 50;

// ================= PLACEMENT RESTRICTION =================
const float MIN_DISTANCE_FROM_PATH = 50.0f;
const float MIN_TOWER_DISTANCE = 50.0f;

game::game() :
    window(sf::VideoMode({ 900, 507 }), "TD Game - 5 Waves"),
    bgsprite(bgtexture), stoneSprite(stoneTexture), goldBarSprite(goldBarTexture),
    cannonBtnSprite(cannonBtnTexture), sniperBtnSprite(sniperBtnTexture),
    machineBtnSprite(machineBtnTexture), slowBtnSprite(slowBtnTexture),
    resumeBtnSprite(resumeBtnTexture), menuSprite(menuTexture),
    showMenu(true), showSettings(false),
    scoreText(font), goldText(font), timerText(font),
    notEnoughGoldText(font), livesText(font),
    placementErrorText(font), pauseTitleText(font),
    pauseResumeBtnText(font), pauseRestartBtnText(font), pauseExitMenuBtnText(font),
    waveProgressText(font), startGameText(font),
    settingsText(font), exitText(font)
{
    bgtexture.loadFromFile("bgimageoop.png");
    stoneTexture.loadFromFile("collisionoop.png");
    goldBarTexture.loadFromFile("goldbaroop.png");
    menuTexture.loadFromFile("menupageoop.png");

    cannonBtnTexture.loadFromFile("cplaceoop.png", true);
    sniperBtnTexture.loadFromFile("snplaceoop.png", true);
    machineBtnTexture.loadFromFile("mplaceoop.png", true);
    slowBtnTexture.loadFromFile("splaceoop.png", true);
    resumeBtnTexture.loadFromFile("resumebuttonoop.png", true);

    font.openFromFile("arial.ttf");

    // Initialize waves
    waves[0] = { 5,  1.2f, 1.0f, 1.0f };
    waves[1] = { 7,  1.0f, 1.2f, 1.1f };
    waves[2] = { 9,  0.85f,1.5f, 1.2f };
    waves[3] = { 12, 0.7f, 2.0f, 1.4f };
    waves[4] = { 15, 0.6f, 2.5f, 1.6f };

    settingsPanel = new SettingsPanel(font);
    settingsPanel->syncMusic(soundManager.musicVolume);
    settingsPanel->syncSfx(soundManager.sfxVolume);

    bgsprite.setTexture(bgtexture, true);
    stoneSprite.setTexture(stoneTexture, true);
    menuSprite.setTexture(menuTexture, true);

    soundManager.startBackgroundMusic();

    startGameBtn.setSize({ 180.0f, 50.0f });
    startGameBtn.setPosition({ 360.0f, 220.0f });
    startGameBtn.setFillColor(sf::Color::Transparent);
    startGameBtn.setOutlineThickness(0.0f);

    settingsBtn.setSize({ 100.0f, 35.0f });
    settingsBtn.setPosition({ 400.0f, 313.0f });
    settingsBtn.setFillColor(sf::Color::Transparent);
    settingsBtn.setOutlineThickness(2.0f);
    settingsBtn.setOutlineColor(sf::Color::Transparent);

    exitBtn.setSize({ 100.0f, 30.0f });
    exitBtn.setPosition({ 400.0f, 278.0f });
    exitBtn.setFillColor(sf::Color::Transparent);
    exitBtn.setOutlineThickness(2.0f);
    exitBtn.setOutlineColor(sf::Color::Transparent);

    startGameText.setString("START GAME");
    startGameText.setCharacterSize(20);
    startGameText.setFillColor(sf::Color::Transparent);
    startGameText.setStyle(sf::Text::Bold);
    centerTextInRect(startGameText, startGameBtn);

    settingsText.setString("SETTINGS");
    settingsText.setCharacterSize(20);
    settingsText.setFillColor(sf::Color::Transparent);
    settingsText.setStyle(sf::Text::Bold);
    centerTextInRect(settingsText, settingsBtn);

    exitText.setString("EXIT");
    exitText.setCharacterSize(20);
    exitText.setFillColor(sf::Color::Transparent);
    exitText.setStyle(sf::Text::Bold);
    centerTextInRect(exitText, exitBtn);

    goldBarSprite.setTexture(goldBarTexture, true);
    goldBarSprite.setScale({ 0.5f, 0.5f });
    sf::FloatRect gb = goldBarSprite.getLocalBounds();
    goldBarSprite.setOrigin({ gb.size.x / 2.0f, gb.size.y / 2.0f });
    goldBarSprite.setPosition({ 140.0f, 32.0f });

    stoneSprite.setPosition({ 710.0f, 223.0f });
    stoneSprite.setScale({ 0.5f, 0.5f });

    auto setupBtn = [](sf::Sprite& sp, sf::Texture& tex, float sx, float sy, float px, float py) {
        sp.setTexture(tex, true);
        sp.setScale({ sx, sy });
        sf::FloatRect b = sp.getLocalBounds();
        sp.setOrigin({ b.size.x / 2.0f, b.size.y / 2.0f });
        sp.setPosition({ px, py });
        };
    setupBtn(cannonBtnSprite, cannonBtnTexture, 0.2f, 0.2f, 855.0f, 455.0f);
    setupBtn(sniperBtnSprite, sniperBtnTexture, 0.2f, 0.2f, 770.0f, 455.0f);
    setupBtn(machineBtnSprite, machineBtnTexture, 0.2f, 0.2f, 685.0f, 455.0f);
    setupBtn(slowBtnSprite, slowBtnTexture, 0.2f, 0.2f, 600.0f, 455.0f);
    setupBtn(resumeBtnSprite, resumeBtnTexture, 0.15f, 0.15f, 860.0f, 28.0f);

    waveProgressBarBg.setSize({ 200.0f, 20.0f });
    waveProgressBarBg.setPosition({ 10.0f, 470.0f });
    waveProgressBarBg.setFillColor(sf::Color(50, 50, 50));
    waveProgressBarBg.setOutlineThickness(2); waveProgressBarBg.setOutlineColor(sf::Color::White);

    waveProgressBarFill.setSize({ 0.0f, 20.0f });
    waveProgressBarFill.setPosition({ 10.0f, 470.0f });
    waveProgressBarFill.setFillColor(sf::Color::Green);

    pauseOverlay.setSize({ 900.0f, 507.0f });
    pauseOverlay.setPosition({ 0.0f, 0.0f });
    pauseOverlay.setFillColor(sf::Color(0, 0, 0, 160));

    float pW = 300.0f, pH = 320.0f, pX = (900.0f - pW) / 2.0f, pY = (507.0f - pH) / 2.0f;
    pauseMenuPanel.setSize({ pW, pH }); pauseMenuPanel.setPosition({ pX, pY });
    pauseMenuPanel.setFillColor(sf::Color(20, 20, 40, 230));
    pauseMenuPanel.setOutlineThickness(3.0f); pauseMenuPanel.setOutlineColor(sf::Color(212, 175, 55));

    pauseTitleText.setString("PAUSED");
    pauseTitleText.setCharacterSize(36);
    pauseTitleText.setFillColor(sf::Color(212, 175, 55));
    pauseTitleText.setStyle(sf::Text::Bold);
    sf::FloatRect ptb = pauseTitleText.getLocalBounds();
    pauseTitleText.setOrigin({ ptb.position.x + ptb.size.x / 2.0f, ptb.position.y + ptb.size.y / 2.0f });
    pauseTitleText.setPosition({ pX + pW / 2.0f, pY + 45.0f });

    float bW = 200.0f, bH = 55.0f, bX = pX + (pW - bW) / 2.0f, rY = pY + 95.0f;
    pauseResumeBtn.setSize({ bW,bH }); pauseResumeBtn.setPosition({ bX, rY });
    pauseResumeBtn.setFillColor(sf::Color(34, 139, 34));
    pauseResumeBtn.setOutlineThickness(2.0f); pauseResumeBtn.setOutlineColor(sf::Color(144, 238, 144));
    pauseResumeBtnText.setString("RESUME");
    pauseResumeBtnText.setCharacterSize(22); pauseResumeBtnText.setFillColor(sf::Color::White);
    pauseResumeBtnText.setStyle(sf::Text::Bold);
    centerTextInRect(pauseResumeBtnText, pauseResumeBtn);

    float rstY = rY + bH + 18.0f;
    pauseRestartBtn.setSize({ bW,bH }); pauseRestartBtn.setPosition({ bX, rstY });
    pauseRestartBtn.setFillColor(sf::Color(160, 40, 40));
    pauseRestartBtn.setOutlineThickness(2.0f); pauseRestartBtn.setOutlineColor(sf::Color(220, 100, 100));
    pauseRestartBtnText.setString("RESTART GAME");
    pauseRestartBtnText.setCharacterSize(20); pauseRestartBtnText.setFillColor(sf::Color::White);
    pauseRestartBtnText.setStyle(sf::Text::Bold);
    centerTextInRect(pauseRestartBtnText, pauseRestartBtn);

    float exitMenuY = rstY + bH + 18.0f;
    pauseExitMenuBtn.setSize({ bW, bH }); pauseExitMenuBtn.setPosition({ bX, exitMenuY });
    pauseExitMenuBtn.setFillColor(sf::Color(60, 60, 130));
    pauseExitMenuBtn.setOutlineThickness(2.0f); pauseExitMenuBtn.setOutlineColor(sf::Color(130, 130, 220));
    pauseExitMenuBtnText.setString("EXIT TO MENU");
    pauseExitMenuBtnText.setCharacterSize(20); pauseExitMenuBtnText.setFillColor(sf::Color::White);
    pauseExitMenuBtnText.setStyle(sf::Text::Bold);
    centerTextInRect(pauseExitMenuBtnText, pauseExitMenuBtn);

    waveProgressText.setString("Wave 0: 0/0 enemies");
    waveProgressText.setCharacterSize(12); waveProgressText.setFillColor(sf::Color::White);
    waveProgressText.setPosition({ 10.0f, 495.0f });

    scoreText.setString("0");
    scoreText.setCharacterSize(15); scoreText.setFillColor(sf::Color::Yellow);
    scoreText.setPosition({ 229.0f, 23.0f });

    goldText.setString("150");
    goldText.setCharacterSize(15); goldText.setFillColor(sf::Color::Yellow);
    goldText.setPosition({ 144.5f, 23.0f });

    livesText.setString("10");
    livesText.setCharacterSize(20); livesText.setFillColor(sf::Color::Yellow);
    livesText.setPosition({ 65.0f, 21.0f });

    timerText.setString("Wave In Progress");
    timerText.setCharacterSize(20); timerText.setFillColor(sf::Color::Cyan);
    timerText.setPosition({ 10.0f, 100.0f });

    notEnoughGoldText.setString("Not Enough Gold!");
    notEnoughGoldText.setCharacterSize(24); notEnoughGoldText.setFillColor(sf::Color::Red);
    notEnoughGoldText.setPosition({ 300.0f, 250.0f });

    placementErrorText.setString("Cannot place on path!\nPlace away from path");
    placementErrorText.setCharacterSize(20); placementErrorText.setFillColor(sf::Color::Red);
    placementErrorText.setPosition({ 250.0f, 280.0f });
    placementErrorText.setStyle(sf::Text::Bold);

    for (int i = 0; i < maxEnemies; i++) enemies[i] = nullptr;
    for (int i = 0; i < 5000; i++)       bullets[i] = nullptr;
    for (int i = 0; i < 50; i++)         towers[i] = nullptr;
}

game::~game() {
    delete settingsPanel;
    delete gameOverScreen;
}

float game::distanceToSegment(sf::Vector2f p, sf::Vector2f a, sf::Vector2f b) {
    sf::Vector2f ab = b - a, ap = p - a;
    float t = (ap.x * ab.x + ap.y * ab.y) / (ab.x * ab.x + ab.y * ab.y);
    t = std::max(0.0f, std::min(1.0f, t));
    sf::Vector2f cl = a + ab * t, diff = p - cl;
    return std::sqrt(diff.x * diff.x + diff.y * diff.y);
}

bool game::isValidTowerPosition(sf::Vector2f pos) {
    for (int i = 0; i < normalPathSize - 1; i++)
        if (distanceToSegment(pos, normalPath[i], normalPath[i + 1]) < MIN_DISTANCE_FROM_PATH)
            return false;
    for (int i = 0; i < towerCount; i++) {
        if (!towers[i])
            continue;
        float dx = pos.x - towers[i]->sprite.getPosition().x;
        float dy = pos.y - towers[i]->sprite.getPosition().y;
        if (std::sqrt(dx * dx + dy * dy) < MIN_TOWER_DISTANCE)
            return false;
    }
    return true;
}

void game::showPlacementError() {
    placementErrorTimer = 2.0f;
}

void game::showNotEnoughGold() {
    notEnoughGoldTimer = 2.0f;
}

void game::updateWaveProgressBar() {
    int total = enemiesKilledInWave + enemiesReachedEndInWave;
    if (enemiesInCurrentWave > 0)
        waveProgressBarFill.setSize({ 200.0f * ((float)total / enemiesInCurrentWave), 20.0f });
    waveProgressText.setString("Wave " + std::to_string(currentWave) + ": " +
        std::to_string(enemiesKilledInWave) + "/" + std::to_string(enemiesInCurrentWave) + " enemies");
}

void game::centerTextInRect(sf::Text& text, const sf::RectangleShape& rect) {
    sf::FloatRect tb = text.getLocalBounds();
    sf::FloatRect rb = rect.getGlobalBounds();
    text.setOrigin({ tb.position.x + tb.size.x / 2.0f, tb.position.y + tb.size.y / 2.0f });
    text.setPosition({ rb.position.x + rb.size.x / 2.0f, rb.position.y + rb.size.y / 2.0f });
}

void game::createGameOverScreen(bool win) {
    delete gameOverScreen;
    gameOverScreen = new GameOverScreen(win, font);
}

void game::handleSettingsMousePressed(sf::Vector2f mp) {
    if (settingsPanel->backClicked(mp)) {
        soundManager.playMenuSound();
        showSettings = false;
        return;
    }
    if (settingsPanel->musicHandleClicked(mp)) {
        settingsPanel->draggingMusic = true;
        applyMusicDrag(mp.x);
    }
    else if (settingsPanel->sfxHandleClicked(mp)) {
        settingsPanel->draggingSfx = true;
        applySfxDrag(mp.x);
    }
}

void game::handleSettingsMouseMoved(sf::Vector2f mp) {
    settingsPanel->updateHover(mp);
    if (settingsPanel->draggingMusic) applyMusicDrag(mp.x);
    if (settingsPanel->draggingSfx)   applySfxDrag(mp.x);
}

void game::handleSettingsMouseReleased() {
    settingsPanel->draggingMusic = false;
    settingsPanel->draggingSfx = false;
}

void game::applyMusicDrag(float mx) {
    soundManager.musicVolume = settingsPanel->mouseToVol(mx);
    soundManager.applyMusicVolume();
    settingsPanel->syncMusic(soundManager.musicVolume);
}

void game::applySfxDrag(float mx) {
    soundManager.sfxVolume = settingsPanel->mouseToVol(mx);
    soundManager.applySfxVolume();
    settingsPanel->syncSfx(soundManager.sfxVolume);
}

void game::loseLife() {
    if (lives > 0 && !gameLost) {
        lives--;
        livesText.setString(std::to_string(lives));
        if (lives <= 0) {
            gameLost = true; gameWon = false;
            waveInProgress = false; waitingForNextWave = false;
            createGameOverScreen(false);
        }
    }
}

void game::goToMenu() {
    for (int i = 0; i < maxEnemies; i++) { delete enemies[i]; enemies[i] = nullptr; }
    for (int i = 0; i < bulletCount; i++) { delete bullets[i]; bullets[i] = nullptr; }
    bulletCount = 0;
    for (int i = 0; i < towerCount; i++) { delete towers[i]; towers[i] = nullptr; }
    towerCount = 0;

    score = 0; gold = 150; lives = 10; currentWave = 0;
    gameWon = false; gameLost = false; waveInProgress = false;
    waitingForNextWave = false; selectedTower = NONE; isPaused = false;
    enemiesKilledInWave = 0; enemiesReachedEndInWave = 0;
    spawnIndex = 0; spawnTimer = 0.0f;

    scoreText.setString("0"); goldText.setString("150"); livesText.setString("10");

    delete gameOverScreen;
    gameOverScreen = nullptr;

    showMenu = true;
    soundManager.bgMusic.play();
}

void game::restartGame() {
    for (int i = 0; i < maxEnemies; i++) { delete enemies[i]; enemies[i] = nullptr; }
    for (int i = 0; i < bulletCount; i++) { delete bullets[i]; bullets[i] = nullptr; }
    bulletCount = 0;
    for (int i = 0; i < towerCount; i++) { delete towers[i];  towers[i] = nullptr; }
    towerCount = 0;

    score = 0; gold = 150; lives = 10; currentWave = 0;
    gameWon = false; gameLost = false; waveInProgress = false;
    waitingForNextWave = false; selectedTower = NONE; isPaused = false;
    enemiesKilledInWave = 0; enemiesReachedEndInWave = 0;
    spawnIndex = 0; spawnTimer = 0.0f;

    scoreText.setString("0"); goldText.setString("150"); livesText.setString("10");

    delete gameOverScreen;
    gameOverScreen = nullptr;

    startNextWave();
}

void game::togglePause() {
    isPaused = !isPaused;
    if (isPaused) soundManager.bgMusic.pause();
    else          soundManager.bgMusic.play();
}

void game::addGold(int amount) {
    gold += amount;
    goldText.setString(std::to_string(gold));
}

bool game::canAfford(int cost) { return gold >= cost; }

void game::startNextWave() {
    if (currentWave >= 5) {
        gameWon = true;
        createGameOverScreen(true);
        return;
    }
    currentWave++;
    waveInProgress = true; waitingForNextWave = false;
    spawnIndex = 0; spawnTimer = 0.0f;
    enemiesInCurrentWave = waves[currentWave - 1].enemyCount;
    enemiesKilledInWave = 0; enemiesReachedEndInWave = 0;
    waveTimer = 0.0f;
    timerText.setString("Wave " + std::to_string(currentWave) + " In Progress");
    updateWaveProgressBar();
}

void game::EnemyReachedEnd() {
    enemiesReachedEndInWave++;
    updateWaveProgressBar();
    if (spawnIndex >= enemiesInCurrentWave &&
        (enemiesKilledInWave + enemiesReachedEndInWave) >= enemiesInCurrentWave) {
        waveInProgress = false;
        if (currentWave >= 5) {
            gameWon = true;
            createGameOverScreen(true);
        }
        else startNextWave();
    }
}

Enemy* game::createScaledEnemy(int type, float hpM, float spM) {
    Enemy* e = nullptr;
    switch (type % 4) {
    case 0: e = new BasicEnemy(&soundManager);  break;
    case 1: e = new FastEnemy(&soundManager);   break;
    case 2: e = new TankEnemy(&soundManager);   break;
    case 3: e = new FlyingEnemy(&soundManager); break;
    }
    if (e) { e->hp *= hpM; e->maxHp = e->hp; e->baseSpeed *= spM; e->speed = e->baseSpeed; }
    return e;
}

void game::spawnWaveEnemies(float dt) {
    if (!waveInProgress || gameLost) return;
    spawnTimer += dt;
    Wave& wd = waves[currentWave - 1];
    if (spawnIndex < enemiesInCurrentWave && spawnTimer > wd.spawnDelay) {
        for (int i = 0; i < maxEnemies; i++) {
            if (!enemies[i]) {
                enemies[i] = createScaledEnemy(spawnIndex, wd.enemyHealthMultiplier, wd.enemySpeedMultiplier);
                break;
            }
        }
        spawnIndex++; spawnTimer = 0.0f;
    }
}

void game::updateButtonHover(sf::Vector2f mp) {
    pauseResumeBtn.setFillColor(pauseResumeBtn.getGlobalBounds().contains(mp)
        ? sf::Color(50, 180, 50) : sf::Color(34, 139, 34));
    pauseRestartBtn.setFillColor(pauseRestartBtn.getGlobalBounds().contains(mp)
        ? sf::Color(200, 60, 60) : sf::Color(160, 40, 40));
    pauseExitMenuBtn.setFillColor(pauseExitMenuBtn.getGlobalBounds().contains(mp)
        ? sf::Color(90, 90, 180) : sf::Color(60, 60, 130));
}

void game::run() {
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.033f) dt = 0.033f;

        if (notEnoughGoldTimer > 0) notEnoughGoldTimer -= dt;
        if (placementErrorTimer > 0) placementErrorTimer -= dt;

        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        if (showSettings) {
            handleSettingsMouseMoved(mousePos);
        }
        else if ((gameWon || gameLost) && gameOverScreen) {
            gameOverScreen->updateHover(mousePos);
        }
        else if (isPaused && !gameWon && !gameLost) {
            updateButtonHover(mousePos);
        }

        while (auto e = window.pollEvent()) {
            if (e->is<sf::Event::Closed>()) window.close();

            if (e->is<sf::Event::MouseMoved>() && showSettings) {
                sf::Vector2f mp = window.mapPixelToCoords(
                    { e->getIf<sf::Event::MouseMoved>()->position.x,
                      e->getIf<sf::Event::MouseMoved>()->position.y });
                handleSettingsMouseMoved(mp);
            }

            if (e->is<sf::Event::MouseButtonReleased>() && showSettings) {
                handleSettingsMouseReleased();
            }

            if (e->is<sf::Event::KeyPressed>()) {
                auto kev = e->getIf<sf::Event::KeyPressed>();
                if (kev) {
                    if (kev->code == sf::Keyboard::Key::R) {
                        restartGame();
                        if (showMenu) { showMenu = false; startNextWave(); }
                    }
                    if (kev->code == sf::Keyboard::Key::Escape
                        && !gameWon && !gameLost && !showMenu && !showSettings) {
                        togglePause();
                    }
                }
            }

            if (e->is<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f mp = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                if (showSettings) {
                    handleSettingsMousePressed(mp);
                    continue;
                }

                if (showMenu) {
                    soundManager.playMenuSound();
                    if (startGameBtn.getGlobalBounds().contains(mp)) {
                        showMenu = false; startNextWave(); continue;
                    }
                    else if (settingsBtn.getGlobalBounds().contains(mp)) {
                        showSettings = true; continue;
                    }
                    else if (exitBtn.getGlobalBounds().contains(mp)) {
                        window.close(); return;
                    }
                    continue;
                }

                if ((gameWon || gameLost) && gameOverScreen) {
                    if (gameOverScreen->playAgainClicked(mp)) {
                        soundManager.playMenuSound();
                        restartGame();
                    }
                    continue;
                }

                if (isPaused) {
                    if (pauseResumeBtn.getGlobalBounds().contains(mp)) {
                        soundManager.playMenuSound(); togglePause(); continue;
                    }
                    if (pauseRestartBtn.getGlobalBounds().contains(mp)) {
                        soundManager.playMenuSound(); restartGame(); continue;
                    }
                    if (pauseExitMenuBtn.getGlobalBounds().contains(mp)) {
                        soundManager.playMenuSound(); goToMenu(); continue;
                    }
                    continue;
                }

                if (resumeBtnSprite.getGlobalBounds().contains(mp)) {
                    soundManager.playMenuSound(); togglePause(); continue;
                }
                if (cannonBtnSprite.getGlobalBounds().contains(mp)) {
                    soundManager.playMenuSound(); selectedTower = CANNON;
                }
                else if (sniperBtnSprite.getGlobalBounds().contains(mp)) {
                    soundManager.playMenuSound(); selectedTower = SNIPER;
                }
                else if (machineBtnSprite.getGlobalBounds().contains(mp)) {
                    soundManager.playMenuSound(); selectedTower = MACHINE;
                }
                else if (slowBtnSprite.getGlobalBounds().contains(mp)) {
                    soundManager.playMenuSound(); selectedTower = SLOW;
                }
                else {
                    if (!isValidTowerPosition(mp)) { showPlacementError(); continue; }

                    int cost = 0;
                    Tower* newTower = nullptr;
                    if (selectedTower == CANNON) { cost = CANNON_COST;  if (canAfford(cost)) newTower = new CannonTower(mp); }
                    else if (selectedTower == SNIPER) { cost = SNIPER_COST;  if (canAfford(cost)) newTower = new SniperTower(mp); }
                    else if (selectedTower == MACHINE) { cost = MACHINE_COST; if (canAfford(cost)) newTower = new MachineGunTower(mp); }
                    else if (selectedTower == SLOW) { cost = SLOW_COST;    if (canAfford(cost)) newTower = new SlowTower(mp); }

                    if (newTower && towerCount < 50) {
                        towers[towerCount++] = newTower;
                        gold -= cost;
                        goldText.setString(std::to_string(gold));
                    }
                    else if (selectedTower != NONE && !canAfford(cost)) {
                        showNotEnoughGold();
                    }
                }
            }
        }

        if (!showMenu && !showSettings && !gameWon && !gameLost && !isPaused) {
            spawnWaveEnemies(dt);

            for (int i = 0; i < maxEnemies; i++) {
                if (!enemies[i]) continue;
                enemies[i]->update(dt);

                if (enemies[i]->hasReachedEnd()) {
                    loseLife(); EnemyReachedEnd();
                    delete enemies[i]; enemies[i] = nullptr;
                }
                else if (enemies[i]->isDead()) {
                    addGold(enemies[i]->goldReward);
                    score += 10;
                    scoreText.setString(std::to_string(score));
                    enemiesKilledInWave++;
                    updateWaveProgressBar();
                    delete enemies[i]; enemies[i] = nullptr;
                }
            }

            if (waveInProgress && spawnIndex >= enemiesInCurrentWave &&
                (enemiesKilledInWave + enemiesReachedEndInWave) >= enemiesInCurrentWave) {
                waveInProgress = false;
                if (currentWave >= 5) {
                    gameWon = true;
                    createGameOverScreen(true);
                }
                else startNextWave();
            }

            for (int i = 0; i < towerCount; i++) {
                towers[i]->update(dt);
                towers[i]->shoot(enemies, maxEnemies, bullets, bulletCount);
            }

            for (int i = 0; i < bulletCount; i++) {
                if (!bullets[i]) continue;
                bullets[i]->update(dt, enemies, maxEnemies);
                if (!bullets[i]->active) { delete bullets[i]; bullets[i] = nullptr; }
            }
        }

        render();
    }
}

void game::render() {
    window.clear();

    if (showMenu) {
        window.draw(menuSprite);
        window.draw(startGameBtn);   window.draw(startGameText);
        window.draw(settingsBtn);    window.draw(settingsText);
        window.draw(exitBtn);        window.draw(exitText);

        if (showSettings) settingsPanel->draw(window);
    }
    else {
        window.draw(bgsprite);
        window.draw(stoneSprite);
        window.draw(goldBarSprite);

        if (!gameWon && !gameLost) {
            window.draw(cannonBtnSprite);  window.draw(sniperBtnSprite);
            window.draw(machineBtnSprite); window.draw(slowBtnSprite);
            window.draw(resumeBtnSprite);
            window.draw(waveProgressBarBg); window.draw(waveProgressBarFill);
            window.draw(waveProgressText);

            auto makeLabel = [&](const std::string& s, float x, float y) {
                sf::Text t(font); t.setString(s); t.setCharacterSize(9);
                t.setFillColor(sf::Color(212, 175, 55)); t.setStyle(sf::Text::Bold);
                t.setPosition({ x, y }); window.draw(t);
                };
            makeLabel("CANNON", 834.0f, 408.5f);
            makeLabel("SNIPER", 750.7f, 408.0f);
            makeLabel("MACHINE", 661.7f, 409.0f);
            makeLabel("SLOW", 584.0f, 406.0f);

            auto makeCost = [&](int cost, float x, float y) {
                sf::Text t(font); t.setString(std::to_string(cost)); t.setCharacterSize(12);
                t.setFillColor(sf::Color(212, 175, 55)); t.setStyle(sf::Text::Bold);
                t.setPosition({ x, y }); window.draw(t);
                };
            makeCost(CANNON_COST, 849.0f, 484.4f);
            makeCost(SNIPER_COST, 764.5f, 484.4f);
            makeCost(MACHINE_COST, 679.3f, 483.8f);
            makeCost(SLOW_COST, 600.0f, 483.3f);
        }

        for (int i = 0; i < maxEnemies; i++) if (enemies[i]) enemies[i]->render(window);
        for (int i = 0; i < towerCount; i++)  if (towers[i])  towers[i]->render(window);
        for (int i = 0; i < bulletCount; i++) if (bullets[i]) bullets[i]->render(window);

        window.draw(scoreText); window.draw(goldText);
        window.draw(livesText); window.draw(timerText);

        if (notEnoughGoldTimer > 0) window.draw(notEnoughGoldText);
        if (placementErrorTimer > 0) window.draw(placementErrorText);

        if (isPaused && !gameWon && !gameLost) {
            window.draw(pauseOverlay);  window.draw(pauseMenuPanel);
            window.draw(pauseTitleText);
            window.draw(pauseResumeBtn);  window.draw(pauseResumeBtnText);
            window.draw(pauseRestartBtn); window.draw(pauseRestartBtnText);
            window.draw(pauseExitMenuBtn); window.draw(pauseExitMenuBtnText);
        }

        if ((gameWon || gameLost) && gameOverScreen) {
            gameOverScreen->draw(window);
        }
    }

    window.display();
}

int main() {
    game g;
    g.run();
    return 0;
}