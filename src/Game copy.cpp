// File: Game.cpp | Module: Features #7, #8 & #10 - Game Loop, Screens, Hangar UI & Visuals (Proposal)

// Collective Efforts of TeamMembers
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#include "../include/Game.hpp"

#include <cstdlib>
#include <ctime>
#include <sstream>
#include <iomanip>

const float WINDOW_WIDTH = 1000.0f;
const float WINDOW_HEIGHT = 700.0f;
const float BOSS_MAX_HEALTH = 500.0f;

const sf::Color COLOR_BG_DEEP(6, 18, 44);
const sf::Color COLOR_PANEL_BG(10, 28, 62, 232);
const sf::Color COLOR_CARD_NORMAL(16, 46, 84);
const sf::Color COLOR_CARD_SELECTED(24, 102, 148);
const sf::Color COLOR_REEF_CYAN(0, 220, 240);
const sf::Color COLOR_GOLD_ACCENT(255, 215, 70);
const sf::Color COLOR_EMERALD_OK(65, 225, 125);
const sf::Color COLOR_CORAL_DANGER(240, 70, 85);
const sf::Color COLOR_TEXT_MUTED(180, 210, 235);

Game::Game()
    : window(sf::VideoMode({1000, 700}), "Sky Defender: Kryptonian Reef"),
      fontLoaded(false),
      hasBackgroundTexture(false),
      hasPlayerTexture(false),
      hasDroneTexture(false),
      hasZigZagTexture(false),
      hasBossTexture(false),
      hasObstacleTexture(false),
      hasEnemyLaserTexture(false),
      hasLifeIconTexture(false),
      state(GameState::MainMenu),
      player(100, 320.0f, 3, 2, 475.0f, 605.0f),
      enemyManager(WINDOW_WIDTH, WINDOW_HEIGHT),
      stageManager(1, 3, 400),
      menuSelection(0),
      score(0),
      highScore(0),
      credits(1000),
      stage(1),
      hangarMessage("Use UP/DOWN to browse, B or ENTER to buy & equip."),
      bannerText(""),
      nearStarOffset(0.0f),
      farStarOffset(0.0f),
      damageTimer(0.0f),
      hitFlashTimer(0.0f),
      obstacleSpawnTimer(0.0f),
      enemyFireTimer(0.0f),
      powerUpSpawnTimer(0.0f),
      shieldTimer(0.0f),
      rapidFireTimer(0.0f),
      bannerTimer(0.0f),
      bossSpawned(false)
{
    std::srand((unsigned int)std::time(nullptr));
    window.setFramerateLimit(60);
    loadResources();
}

void Game::loadResources()
{
    audio.loadDefaultMusic();
    audio.loadDefaultShootSound();

    fontLoaded = font.openFromFile("assets/kenvector_future.ttf");
    if (!fontLoaded)
    {
        fontLoaded = font.openFromFile("../assets/kenvector_future.ttf");
    }
    if (!fontLoaded)
    {
        fontLoaded = font.openFromFile("L6-G8-SkyDefender-main/assets/kenvector_future.ttf");
    }
    if (!fontLoaded)
    {
        fontLoaded = font.openFromFile("C:/Windows/Fonts/arial.ttf");
    }

    hasBackgroundTexture = backgroundTexture.loadFromFile("assets/images/background.png");
    hasPlayerTexture = playerTexture.loadFromFile("assets/images/player.png");
    hasDroneTexture = droneTexture.loadFromFile("assets/images/drone.png");
    hasZigZagTexture = zigZagTexture.loadFromFile("assets/images/zigzag.png");
    hasBossTexture = bossTexture.loadFromFile("assets/images/boss.png");
    hasObstacleTexture = obstacleTexture.loadFromFile("assets/images/obstacle.png");
    hasEnemyLaserTexture = enemyLaserTexture.loadFromFile("assets/images/enemy_laser.png");
    hasLifeIconTexture = lifeIconTexture.loadFromFile("assets/images/life_icon.png");
}

void Game::run()
{
    while (window.isOpen())
    {
        handleEvents();

        float deltaTime = gameClock.restart().asSeconds();
        if (deltaTime > 0.05f)
        {
            deltaTime = 0.05f;
        }

        update(deltaTime);
        render();
    }
}

void Game::handleEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
            continue;
        }

        if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
        {
            sf::Keyboard::Key key = keyEvent->code;

            if (key == sf::Keyboard::Key::V)
            {
                audio.toggleMute();
                continue;
            }

            if (state == GameState::MainMenu)
            {
                handleMainMenuInput(key);
            }
            else if (state == GameState::Hangar)
            {
                handleHangarInput(key);
            }
            else if (state == GameState::Paused)
            {
                handlePauseInput(key);
            }
            else if (state == GameState::GameOver || state == GameState::Victory)
            {
                handleEndScreenInput(key);
            }
            else if (state == GameState::Controls)
            {
                if (key == sf::Keyboard::Key::Enter || key == sf::Keyboard::Key::Escape)
                {
                    state = GameState::MainMenu;
                }
            }
            else if (state == GameState::Playing)
            {
                if (key == sf::Keyboard::Key::Escape)
                {
                    state = GameState::Paused;
                    audio.pauseMusic();
                }
                else if (key == sf::Keyboard::Key::B)
                {
                    if (player.useBomb())
                    {
                        for (int i = 0; i < enemyManager.getActiveCount(); i++)
                        {
                            Enemy* enemy = enemyManager.getEnemy(i);
                            if (enemy != nullptr)
                            {
                                enemy->takeDamage(120);
                            }
                        }
                        enemyBullets.clear();
                        showBanner("SONIC BOMB DETONATED!", 1.6f);
                    }
                }
            }
        }
    }
}

void Game::handleMainMenuInput(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Up)
    {
        menuSelection--;
        if (menuSelection < 0)
        {
            menuSelection = 3;
        }
    }
    else if (key == sf::Keyboard::Key::Down)
    {
        menuSelection++;
        if (menuSelection > 3)
        {
            menuSelection = 0;
        }
    }
    else if (key == sf::Keyboard::Key::Enter)
    {
        if (menuSelection == 0) startNewGame();
        else if (menuSelection == 1) state = GameState::Hangar;
        else if (menuSelection == 2) state = GameState::Controls;
        else if (menuSelection == 3) window.close();
    }
    else if (key == sf::Keyboard::Key::Num1)
    {
        startNewGame();
    }
    else if (key == sf::Keyboard::Key::Num2)
    {
        state = GameState::Hangar;
    }
    else if (key == sf::Keyboard::Key::Num3)
    {
        state = GameState::Controls;
    }
    else if (key == sf::Keyboard::Key::Num4 || key == sf::Keyboard::Key::Escape)
    {
        window.close();
    }
}

void Game::handleHangarInput(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape)
    {
        state = GameState::MainMenu;
    }
    else if (key == sf::Keyboard::Key::Up)
    {
        hangar.selectPrevious();
        hangarMessage = "Press B to Buy & Equip, or E to Equip owned.";
    }
    else if (key == sf::Keyboard::Key::Down)
    {
        hangar.selectNext();
        hangarMessage = "Press B to Buy & Equip, or E to Equip owned.";
    }
    else if (key == sf::Keyboard::Key::Enter)
    {
        int selected = hangar.getSelectedIndex();
        if (hangar.isOwned(selected))
        {
            hangar.equipSelected();
            hangarMessage = "Equipped " + hangar.getWeapon(selected).getName() + "!";
        }
        else if (hangar.buySelected(credits))
        {
            hangarMessage = "Purchased & Equipped " + hangar.getWeapon(selected).getName() + "!";
        }
        else
        {
            hangarMessage = "Not enough credits to unlock this weapon!";
        }
    }
    else if (key == sf::Keyboard::Key::B)
    {
        int selected = hangar.getSelectedIndex();
        if (hangar.isOwned(selected))
        {
            hangarMessage = "Already owned! Press E or ENTER to equip.";
        }
        else if (hangar.buySelected(credits))
        {
            hangarMessage = "Purchased & Equipped " + hangar.getWeapon(selected).getName() + "!";
        }
        else
        {
            hangarMessage = "Not enough credits!";
        }
    }
    else if (key == sf::Keyboard::Key::E)
    {
        int selected = hangar.getSelectedIndex();
        if (hangar.equipSelected())
        {
            hangarMessage = "Equipped " + hangar.getWeapon(selected).getName() + "!";
        }
        else
        {
            hangarMessage = "Buy this weapon first before equipping.";
        }
    }
}

void Game::handlePauseInput(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape || key == sf::Keyboard::Key::Enter)
    {
        state = GameState::Playing;
        audio.resumeMusic();
    }
    else if (key == sf::Keyboard::Key::R)
    {
        startNewGame();
        audio.resumeMusic();
    }
    else if (key == sf::Keyboard::Key::M)
    {
        state = GameState::MainMenu;
        audio.resumeMusic();
    }
}

void Game::handleEndScreenInput(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Enter || key == sf::Keyboard::Key::R)
    {
        startNewGame();
    }
    else if (key == sf::Keyboard::Key::M || key == sf::Keyboard::Key::Escape)
    {
        state = GameState::MainMenu;
        audio.ensureMusicPlaying();
    }
}

void Game::showBanner(const std::string& message, float duration)
{
    bannerText = message;
    bannerTimer = duration;
}

void Game::startNewGame()
{
    player = Aircraft(100, 320.0f, 3, 2, 475.0f, 605.0f);
    enemyManager.clear();
    enemyManager.setStage(1);
    projectiles.clear();
    enemyBullets.clear();
    obstacles.clear();
    powerUps.clear();

    score = 0;
    stage = 1;
    stageManager.reset();

    damageTimer = 0.0f;
    hitFlashTimer = 0.0f;
    obstacleSpawnTimer = 0.0f;
    enemyFireTimer = 0.0f;
    powerUpSpawnTimer = 0.0f;
    shieldTimer = 0.0f;
    rapidFireTimer = 0.0f;
    bossSpawned = false;

    hangar.restoreEquippedFireRate();
    hangar.resetAllAmmo();
    audio.ensureMusicPlaying();

    showBanner("STAGE 1: SHALLOW REEF - DEFEND THE SKY!", 2.2f);
    state = GameState::Playing;
}

void Game::applyPlayerDamage(int amount)
{
    if (amount <= 0)
    {
        return;
    }

    int livesBefore = player.getLives();
    player.takeDamage(amount);

    if (!player.isShieldActive())
    {
        hitFlashTimer = 0.25f;
    }

    if (player.getLives() < livesBefore && player.isAlive())
    {
        enemyBullets.clear();
        damageTimer = 1.25f;
        showBanner("SHIP LOST! REINFORCEMENT DEPLOYED!", 1.8f);
    }

    if (!player.isAlive())
    {
        state = GameState::GameOver;
    }
}

void Game::update(float deltaTime)
{
    nearStarOffset += 55.0f * deltaTime;
    if (nearStarOffset >= WINDOW_HEIGHT)
    {
        nearStarOffset -= WINDOW_HEIGHT;
    }

    farStarOffset += 22.0f * deltaTime;
    if (farStarOffset >= WINDOW_HEIGHT)
    {
        farStarOffset -= WINDOW_HEIGHT;
    }

    if (bannerTimer > 0.0f)
    {
        bannerTimer -= deltaTime;
    }

    if (state == GameState::Playing)
    {
        updateGameplay(deltaTime);
    }
}

void Game::updateGameplay(float deltaTime)
{
    Weapon& activeWeapon = hangar.getEquippedWeapon();

    player.handleInput(deltaTime, WINDOW_WIDTH, WINDOW_HEIGHT);
    activeWeapon.update(deltaTime);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && activeWeapon.canFire())
    {
        sf::FloatRect bounds = player.getBounds();
        float fireX = bounds.position.x + bounds.size.x / 2.0f - 3.0f;
        float fireY = bounds.position.y;
        activeWeapon.fire(fireX, fireY, projectiles);
        audio.playShoot();
    }

    enemyManager.update(deltaTime);

    float fireCooldown = 1.55f;
    if (stage == 2)
    {
        fireCooldown = 1.25f;
    }
    else if (stage >= 3)
    {
        fireCooldown = 1.05f;
    }

    enemyFireTimer += deltaTime;
    if (enemyFireTimer >= fireCooldown)
    {
        enemyFireTimer = 0.0f;
        fireEnemyWeapons();
    }

    int i = 0;
    while (i < (int)projectiles.size())
    {
        projectiles[i].update(deltaTime);
        if (!projectiles[i].isActive())
        {
            projectiles.erase(projectiles.begin() + i);
        }
        else
        {
            i++;
        }
    }

    int b = 0;
    while (b < (int)enemyBullets.size())
    {
        enemyBullets[b].x += enemyBullets[b].vx * deltaTime;
        enemyBullets[b].y += enemyBullets[b].vy * deltaTime;

        if (!enemyBullets[b].active ||
            enemyBullets[b].y > WINDOW_HEIGHT + 20.0f ||
            enemyBullets[b].x < -20.0f ||
            enemyBullets[b].x > WINDOW_WIDTH + 20.0f)
        {
            enemyBullets.erase(enemyBullets.begin() + b);
        }
        else
        {
            b++;
        }
    }

    float obstacleInterval = 3.2f - 0.4f * (float)(stage - 1);
    if (obstacleInterval < 1.6f)
    {
        obstacleInterval = 1.6f;
    }

    obstacleSpawnTimer += deltaTime;
    if (obstacleSpawnTimer >= obstacleInterval)
    {
        obstacleSpawnTimer = 0.0f;
        spawnObstacle();
    }

    int o = 0;
    while (o < (int)obstacles.size())
    {
        obstacles[o].update(deltaTime, WINDOW_HEIGHT);
        if (!obstacles[o].isActive())
        {
            obstacles.erase(obstacles.begin() + o);
        }
        else
        {
            o++;
        }
    }

    powerUpSpawnTimer += deltaTime;
    if (powerUpSpawnTimer >= 10.0f)
    {
        powerUpSpawnTimer = 0.0f;
        spawnPowerUp();
    }

    for (int k = 0; k < (int)powerUps.size(); k++)
    {
        powerUps[k].update(deltaTime, WINDOW_HEIGHT);
    }

    checkCollisions();
    if (state != GameState::Playing)
    {
        return;
    }

    for (int e = 0; e < enemyManager.getActiveCount(); e++)
    {
        Enemy* enemy = enemyManager.getEnemy(e);
        if (enemy != nullptr && enemy->isAlive() && enemy->isOffScreen(WINDOW_HEIGHT))
        {
            applyPlayerDamage(15);
            if (state != GameState::Playing)
            {
                return;
            }
        }
    }

    int pointsEarned = enemyManager.removeDefeated();
    score += pointsEarned;
    credits += pointsEarned / 4;

    if (score > highScore)
    {
        highScore = score;
    }

    if (damageTimer > 0.0f) damageTimer -= deltaTime;
    if (hitFlashTimer > 0.0f) hitFlashTimer -= deltaTime;
    if (shieldTimer > 0.0f) shieldTimer -= deltaTime;
    if (rapidFireTimer > 0.0f) rapidFireTimer -= deltaTime;

    if (shieldTimer <= 0.0f && player.isShieldActive())
    {
        player.setShield(false);
    }

    if (rapidFireTimer <= 0.0f)
    {
        hangar.restoreEquippedFireRate();
    }

    updateStage();
}

void Game::checkCollisions()
{
    sf::FloatRect playerBounds = player.getBounds();

    for (int p = 0; p < (int)projectiles.size(); p++)
    {
        if (!projectiles[p].isActive())
        {
            continue;
        }

        for (int e = 0; e < enemyManager.getActiveCount(); e++)
        {
            Enemy* enemy = enemyManager.getEnemy(e);
            if (enemy == nullptr || !enemy->isAlive())
            {
                continue;
            }

            sf::FloatRect enemyBounds(
                {enemy->getLeft(), enemy->getTop()},
                {enemy->getWidth(), enemy->getHeight()});

            if (projectiles[p].getBounds().findIntersection(enemyBounds).has_value())
            {
                enemy->takeDamage(projectiles[p].getDamage());
                projectiles[p].deactivate();
                break;
            }
        }
    }

    for (int b = 0; b < (int)enemyBullets.size(); b++)
    {
        if (!enemyBullets[b].active)
        {
            continue;
        }

        sf::FloatRect bulletBounds({enemyBullets[b].x, enemyBullets[b].y}, {8.0f, 18.0f});
        if (playerBounds.findIntersection(bulletBounds).has_value())
        {
            enemyBullets[b].active = false;
            if (damageTimer <= 0.0f)
            {
                applyPlayerDamage(enemyBullets[b].damage);
                damageTimer = 0.75f;
                if (state != GameState::Playing)
                {
                    return;
                }
            }
        }
    }

    for (int o = 0; o < (int)obstacles.size(); o++)
    {
        if (!obstacles[o].isActive())
        {
            continue;
        }

        if (playerBounds.findIntersection(obstacles[o].getBounds()).has_value())
        {
            int obstacleDamage = obstacles[o].getDamageOnCollision();
            obstacles[o].deactivate();

            if (damageTimer <= 0.0f)
            {
                applyPlayerDamage(obstacleDamage);
                damageTimer = 0.75f;
                if (state != GameState::Playing)
                {
                    return;
                }
            }
        }
    }

    if (damageTimer <= 0.0f)
    {
        for (int e = 0; e < enemyManager.getActiveCount(); e++)
        {
            Enemy* enemy = enemyManager.getEnemy(e);
            if (enemy == nullptr || !enemy->isAlive())
            {
                continue;
            }

            sf::FloatRect enemyBounds(
                {enemy->getLeft(), enemy->getTop()},
                {enemy->getWidth(), enemy->getHeight()});

            if (playerBounds.findIntersection(enemyBounds).has_value())
            {
                int collisionDamage = enemy->getDamageOnCollision() * 3;
                if (collisionDamage < 30)
                {
                    collisionDamage = 30;
                }
                if (enemy->isBoss())
                {
                    collisionDamage = enemy->getDamageOnCollision();
                }

                applyPlayerDamage(collisionDamage);
                damageTimer = 0.85f;

                if (!enemy->isBoss())
                {
                    enemy->takeDamage(999);
                }
                break;
            }
        }
    }

    if (state != GameState::Playing)
    {
        return;
    }

    int i = 0;
    while (i < (int)powerUps.size())
    {
        if (powerUps[i].isActive() &&
            playerBounds.findIntersection(powerUps[i].getBounds()).has_value())
        {
            PowerUpType type = powerUps[i].getType();
            Weapon& activeWeapon = hangar.getEquippedWeapon();
            powerUps[i].applyEffect(player, activeWeapon, rapidFireTimer);

            if (type == PowerUpType::Health)
            {
                showBanner("+25 HP REPAIRED!", 1.5f);
            }
            else if (type == PowerUpType::Shield)
            {
                shieldTimer = 6.0f;
                player.setShield(true);
                showBanner("ENERGY SHIELD ACTIVE (6s)!", 1.6f);
            }
            else if (type == PowerUpType::RapidFire)
            {
                activeWeapon.setFireRate(hangar.getEquippedBaseFireRate() * 0.5f);
                showBanner("RAPID FIRE ACTIVE (6s)!", 1.6f);
            }
        }

        if (!powerUps[i].isActive())
        {
            powerUps.erase(powerUps.begin() + i);
        }
        else
        {
            i++;
        }
    }
}

void Game::fireEnemyWeapons()
{
    int count = enemyManager.getActiveCount();
    if (count <= 0)
    {
        return;
    }

    for (int i = 0; i < count; i++)
    {
        Enemy* enemy = enemyManager.getEnemy(i);
        if (enemy != nullptr && enemy->isAlive() && enemy->isBoss())
        {
            float bx = enemy->getPosition().getX();
            float by = enemy->getBottom();

            EnemyBullet leftShot   = {bx - 42.0f, by, -85.0f, 300.0f, 25, true};
            EnemyBullet centerShot = {bx,         by,   0.0f, 330.0f, 25, true};
            EnemyBullet rightShot  = {bx + 42.0f, by,  85.0f, 300.0f, 25, true};

            enemyBullets.push_back(leftShot);
            enemyBullets.push_back(centerShot);
            enemyBullets.push_back(rightShot);
            return;
        }
    }

    int shooterIndex = std::rand() % count;
    Enemy* shooter = enemyManager.getEnemy(shooterIndex);
    if (shooter != nullptr && shooter->isAlive() && shooter->getPosition().getY() > 40.0f)
    {
        EnemyBullet shot = {
            shooter->getPosition().getX() - 4.0f,
            shooter->getBottom(),
            0.0f,
            270.0f + 35.0f * (float)(stage - 1),
            20,
            true
        };
        enemyBullets.push_back(shot);
    }
}

void Game::spawnObstacle()
{
    float x = 40.0f + (float)(std::rand() % (int)(WINDOW_WIDTH - 100.0f));
    float y = -50.0f;
    float fallSpeed = 160.0f + 25.0f * (float)(stage - 1);

    obstacles.push_back(Obstacle("Meteor", x, y, fallSpeed, 46.0f, 46.0f, 30));
}

void Game::updateStage()
{
    stageManager.update(score);

    if (stageManager.getCurrentStage() != stage)
    {
        stage = stageManager.getCurrentStage();
        enemyManager.setStage(stage);

        if (stage == 2)
        {
            showBanner("STAGE 2: DEEP TRENCH - ZIGZAG DRONES INCOMING!", 2.5f);
        }
        else if (stage == 3)
        {
            showBanner("WARNING: KRYPTONIAN BOSS APPROACHING!", 3.0f);
        }
    }

    if (stage == stageManager.getMaxStages() && !bossSpawned)
    {
        enemyManager.clear();
        enemyManager.spawnBoss();
        bossSpawned = true;
    }

    if (bossSpawned && stageManager.isFinalStageCleared(score) &&
        !enemyManager.isBossAlive() && enemyManager.getActiveCount() == 0)
    {
        state = GameState::Victory;
    }
}

void Game::spawnPowerUp()
{
    int typeNumber = std::rand() % 3;
    float x = 45.0f + (float)(std::rand() % (int)(WINDOW_WIDTH - 90.0f));
    float y = -30.0f;

    PowerUpType type = PowerUpType::Health;
    if (typeNumber == 1)
    {
        type = PowerUpType::Shield;
    }
    else if (typeNumber == 2)
    {
        type = PowerUpType::RapidFire;
    }

    powerUps.push_back(PowerUp(type, x, y));
}

void Game::drawBackground()
{
    window.clear(COLOR_BG_DEEP);

    if (hasBackgroundTexture)
    {
        sf::Sprite bgSprite(backgroundTexture);
        sf::Vector2u texSize = backgroundTexture.getSize();
        bgSprite.setScale({WINDOW_WIDTH / (float)texSize.x, WINDOW_HEIGHT / (float)texSize.y});
        window.draw(bgSprite);
        return;
    }

    for (int i = 0; i < 45; i++)
    {
        float x = (float)((i * 173) % (int)WINDOW_WIDTH);
        float y = (float)((i * 97) % (int)WINDOW_HEIGHT) + farStarOffset;
        if (y >= WINDOW_HEIGHT)
        {
            y -= WINDOW_HEIGHT;
        }

        sf::CircleShape dimStar(1.2f);
        dimStar.setPosition({x, y});
        dimStar.setFillColor(sf::Color(95, 135, 185));
        window.draw(dimStar);
    }

    for (int i = 0; i < 45; i++)
    {
        float x = (float)((i * 211 + 50) % (int)WINDOW_WIDTH);
        float y = (float)((i * 131 + 30) % (int)WINDOW_HEIGHT) + nearStarOffset;
        if (y >= WINDOW_HEIGHT)
        {
            y -= WINDOW_HEIGHT;
        }

        sf::CircleShape brightStar(2.0f);
        brightStar.setPosition({x, y});
        brightStar.setFillColor(sf::Color(165, 225, 245));
        window.draw(brightStar);
    }
}

void Game::drawPanel(float x, float y, float width, float height,
                     sf::Color fillColor, sf::Color borderColor)
{
    sf::RectangleShape box({width, height});
    box.setPosition({x, y});
    box.setFillColor(fillColor);
    box.setOutlineThickness(2.0f);
    box.setOutlineColor(borderColor);
    window.draw(box);
}

void Game::drawText(const std::string& value, float x, float y,
                    unsigned int size, sf::Color color)
{
    if (!fontLoaded)
    {
        return;
    }

    sf::Text text(font, value, size);
    text.setFillColor(color);
    text.setPosition({x, y});
    window.draw(text);
}

void Game::drawCenteredText(const std::string& value, float y,
                            unsigned int size, sf::Color color)
{
    if (!fontLoaded)
    {
        return;
    }

    sf::Text text(font, value, size);
    text.setFillColor(color);
    sf::FloatRect bounds = text.getLocalBounds();
    float x = (WINDOW_WIDTH - bounds.size.x) / 2.0f - bounds.position.x;
    text.setPosition({x, y});
    window.draw(text);
}

void Game::drawButton(const std::string& label, float x, float y,
                      float width, float height, bool selected)
{
    sf::Color fill = COLOR_CARD_NORMAL;
    sf::Color border = COLOR_REEF_CYAN;
    sf::Color textColor = sf::Color::White;

    if (selected)
    {
        fill = COLOR_CARD_SELECTED;
        border = COLOR_GOLD_ACCENT;
        textColor = COLOR_GOLD_ACCENT;
    }

    drawPanel(x, y, width, height, fill, border);

    if (fontLoaded)
    {
        sf::Text text(font, label, 16);
        text.setFillColor(textColor);
        sf::FloatRect tb = text.getLocalBounds();
        float tx = x + (width - tb.size.x) / 2.0f - tb.position.x;
        float ty = y + (height - tb.size.y) / 2.0f - tb.position.y;
        text.setPosition({tx, ty});
        window.draw(text);
    }
}

void Game::drawPlayer()
{
    if (hasPlayerTexture)
    {
        sf::FloatRect bounds = player.getBounds();
        sf::Sprite sprite(playerTexture);
        sf::Vector2u texSize = playerTexture.getSize();

        sprite.setPosition({bounds.position.x, bounds.position.y});
        sprite.setScale({bounds.size.x / (float)texSize.x, bounds.size.y / (float)texSize.y});
        window.draw(sprite);

        if (player.isShieldActive())
        {
            sf::CircleShape shieldRing(bounds.size.x * 0.68f);
            shieldRing.setOrigin({shieldRing.getRadius(), shieldRing.getRadius()});
            shieldRing.setPosition({bounds.position.x + bounds.size.x / 2.0f,
                                    bounds.position.y + bounds.size.y / 2.0f});
            shieldRing.setFillColor(sf::Color(0, 220, 240, 45));
            shieldRing.setOutlineThickness(2.5f);
            shieldRing.setOutlineColor(COLOR_REEF_CYAN);
            window.draw(shieldRing);
        }
    }
    else
    {
        player.render(window);
    }
}

void Game::drawEnemies()
{
    for (int i = 0; i < enemyManager.getActiveCount(); i++)
    {
        Enemy* enemy = enemyManager.getEnemy(i);
        if (enemy == nullptr)
        {
            continue;
        }

        float w = enemy->getWidth();
        float h = enemy->getHeight();
        float cx = enemy->getPosition().getX();
        float cy = enemy->getPosition().getY();

        const sf::Texture* chosenTexture = nullptr;
        if (enemy->isBoss() && hasBossTexture)
        {
            chosenTexture = &bossTexture;
        }
        else if (!enemy->isBoss() && enemy->getScoreValue() > 100 && hasZigZagTexture)
        {
            chosenTexture = &zigZagTexture;
        }
        else if (!enemy->isBoss() && hasDroneTexture)
        {
            chosenTexture = &droneTexture;
        }

        if (chosenTexture != nullptr)
        {
            sf::Sprite sprite(*chosenTexture);
            sf::Vector2u texSize = chosenTexture->getSize();
            sprite.setOrigin({(float)texSize.x / 2.0f, (float)texSize.y / 2.0f});
            sprite.setPosition({cx, cy});
            sprite.setScale({w / (float)texSize.x, h / (float)texSize.y});
            window.draw(sprite);
        }
        else
        {
            sf::RectangleShape enemyShape({w, h});
            enemyShape.setOrigin({w / 2.0f, h / 2.0f});
            enemyShape.setPosition({cx, cy});

            if (enemy->isBoss())
            {
                enemyShape.setFillColor(COLOR_CORAL_DANGER);
                enemyShape.setOutlineColor(COLOR_GOLD_ACCENT);
            }
            else if (enemy->getScoreValue() > 100)
            {
                enemyShape.setFillColor(sf::Color(175, 75, 220));
                enemyShape.setOutlineColor(COLOR_REEF_CYAN);
            }
            else
            {
                enemyShape.setFillColor(sf::Color(235, 105, 65));
                enemyShape.setOutlineColor(COLOR_GOLD_ACCENT);
            }

            enemyShape.setOutlineThickness(2.0f);
            window.draw(enemyShape);
        }
    }
}

void Game::drawObstacles()
{
    for (int i = 0; i < (int)obstacles.size(); i++)
    {
        if (!obstacles[i].isActive())
        {
            continue;
        }

        sf::FloatRect bounds = obstacles[i].getBounds();
        if (hasObstacleTexture)
        {
            sf::Sprite sprite(obstacleTexture);
            sf::Vector2u texSize = obstacleTexture.getSize();
            sprite.setPosition({bounds.position.x, bounds.position.y});
            sprite.setScale({bounds.size.x / (float)texSize.x, bounds.size.y / (float)texSize.y});
            window.draw(sprite);
        }
        else
        {
            sf::CircleShape rock(bounds.size.x / 2.0f);
            rock.setPosition({bounds.position.x, bounds.position.y});
            rock.setFillColor(sf::Color(145, 95, 60));
            rock.setOutlineThickness(2.0f);
            rock.setOutlineColor(sf::Color(210, 170, 130));
            window.draw(rock);
        }
    }
}

void Game::drawEnemyBullets()
{
    for (int i = 0; i < (int)enemyBullets.size(); i++)
    {
        if (!enemyBullets[i].active)
        {
            continue;
        }

        if (hasEnemyLaserTexture)
        {
            sf::Sprite sprite(enemyLaserTexture);
            sf::Vector2u texSize = enemyLaserTexture.getSize();
            sprite.setPosition({enemyBullets[i].x, enemyBullets[i].y});
            sprite.setScale({8.0f / (float)texSize.x, 18.0f / (float)texSize.y});
            window.draw(sprite);
        }
        else
        {
            sf::RectangleShape bolt({8.0f, 18.0f});
            bolt.setPosition({enemyBullets[i].x, enemyBullets[i].y});
            bolt.setFillColor(COLOR_CORAL_DANGER);
            window.draw(bolt);
        }
    }
}

void Game::drawBossHealthBar()
{
    for (int i = 0; i < enemyManager.getActiveCount(); i++)
    {
        Enemy* enemy = enemyManager.getEnemy(i);
        if (enemy != nullptr && enemy->isBoss() && enemy->isAlive())
        {
            float ratio = (float)enemy->getHealth() / BOSS_MAX_HEALTH;
            if (ratio < 0.0f) ratio = 0.0f;
            if (ratio > 1.0f) ratio = 1.0f;

            drawPanel(300.0f, 74.0f, 400.0f, 16.0f, sf::Color(45, 16, 24), sf::Color::White);

            sf::RectangleShape barFill({396.0f * ratio, 12.0f});
            barFill.setPosition({302.0f, 76.0f});
            barFill.setFillColor(COLOR_CORAL_DANGER);
            window.draw(barFill);

            drawText("BOSS HP: " + std::to_string(enemy->getHealth()),
                     150.0f, 73.0f, 13, COLOR_CORAL_DANGER);
            break;
        }
    }
}

void Game::drawHUD()
{
    sf::RectangleShape topBar({WINDOW_WIDTH, 64.0f});
    topBar.setFillColor(COLOR_PANEL_BG);
    window.draw(topBar);

    sf::RectangleShape divider({WINDOW_WIDTH, 2.0f});
    divider.setPosition({0.0f, 64.0f});
    divider.setFillColor(COLOR_REEF_CYAN);
    window.draw(divider);

    drawText("SCORE: " + std::to_string(score), 18.0f, 10.0f, 13, sf::Color::White);
    drawText("HIGH: " + std::to_string(highScore), 195.0f, 10.0f, 13, COLOR_GOLD_ACCENT);
    drawText("STAGE: " + std::to_string(stage) + "/3", 18.0f, 36.0f, 13, COLOR_REEF_CYAN);
    drawText("CREDITS: " + std::to_string(credits), 195.0f, 36.0f, 13, COLOR_EMERALD_OK);

    const Weapon& activeWeapon = hangar.getEquippedWeapon();
    std::string ammoText = "INF";
    if (activeWeapon.getAmmo() >= 0)
    {
        ammoText = std::to_string(activeWeapon.getAmmo());
    }
    drawText(activeWeapon.getName() + " [" + ammoText + "]", 400.0f, 10.0f, 13, COLOR_REEF_CYAN);
    drawText("BOMBS: " + std::to_string(player.getBombs()), 400.0f, 36.0f, 13, sf::Color::White);

    int hp = player.getHealth();
    int maxHp = player.getMaxHealth();
    float hpRatio = (float)hp / (float)maxHp;
    if (hpRatio < 0.0f) hpRatio = 0.0f;

    sf::Color hpColor = COLOR_EMERALD_OK;
    if (hpRatio <= 0.25f)
    {
        hpColor = COLOR_CORAL_DANGER;
    }
    else if (hpRatio <= 0.50f)
    {
        hpColor = COLOR_GOLD_ACCENT;
    }

    drawText("HP " + std::to_string(hp) + "/" + std::to_string(maxHp),
             715.0f, 10.0f, 13, sf::Color::White);

    sf::RectangleShape hpBg({130.0f, 13.0f});
    hpBg.setPosition({848.0f, 11.0f});
    hpBg.setFillColor(sf::Color(35, 35, 45));
    hpBg.setOutlineThickness(1.5f);
    hpBg.setOutlineColor(sf::Color::White);
    window.draw(hpBg);

    sf::RectangleShape hpFill({130.0f * hpRatio, 13.0f});
    hpFill.setPosition({848.0f, 11.0f});
    hpFill.setFillColor(hpColor);
    window.draw(hpFill);

    drawText("LIVES:", 715.0f, 36.0f, 13, sf::Color::White);
    for (int l = 0; l < player.getLives(); l++)
    {
        float iconX = 800.0f + (float)l * 30.0f;
        if (hasLifeIconTexture)
        {
            sf::Sprite lifeSprite(lifeIconTexture);
            sf::Vector2u sz = lifeIconTexture.getSize();
            lifeSprite.setPosition({iconX, 34.0f});
            lifeSprite.setScale({22.0f / (float)sz.x, 20.0f / (float)sz.y});
            window.draw(lifeSprite);
        }
        else
        {
            sf::RectangleShape pip({18.0f, 14.0f});
            pip.setPosition({iconX, 37.0f});
            pip.setFillColor(COLOR_REEF_CYAN);
            window.draw(pip);
        }
    }

    if (player.isShieldActive())
    {
        std::ostringstream ss;
        ss << "SHIELD: " << std::fixed << std::setprecision(1) << shieldTimer << "s";
        drawText(ss.str(), 18.0f, 74.0f, 13, COLOR_REEF_CYAN);
    }
    if (rapidFireTimer > 0.0f)
    {
        std::ostringstream ss;
        ss << "RAPID FIRE: " << std::fixed << std::setprecision(1) << rapidFireTimer << "s";
        drawText(ss.str(), 18.0f, 94.0f, 13, COLOR_GOLD_ACCENT);
    }

    drawBossHealthBar();

    if (bannerTimer > 0.0f && !bannerText.empty())
    {
        drawPanel(200.0f, 118.0f, 600.0f, 38.0f, COLOR_PANEL_BG, COLOR_GOLD_ACCENT);
        drawCenteredText(bannerText, 128.0f, 14, COLOR_GOLD_ACCENT);
    }

    sf::RectangleShape bottomBar({WINDOW_WIDTH, 24.0f});
    bottomBar.setPosition({0.0f, WINDOW_HEIGHT - 24.0f});
    bottomBar.setFillColor(COLOR_PANEL_BG);
    window.draw(bottomBar);

    std::string bottomHint = "ARROWS/WASD: MOVE   |   SPACE: FIRE   |   B: BOMB   |   ESC: PAUSE   |   V: MUTE";
    if (audio.isMuted())
    {
        bottomHint = "ARROWS/WASD: MOVE   |   SPACE: FIRE   |   B: BOMB   |   ESC: PAUSE   |   V: UNMUTE (MUTED)";
    }
    drawCenteredText(bottomHint, WINDOW_HEIGHT - 19.0f, 11, COLOR_TEXT_MUTED);
}

void Game::drawMainMenu()
{
    drawPanel(220.0f, 65.0f, 560.0f, 560.0f, COLOR_PANEL_BG, COLOR_REEF_CYAN);

    drawCenteredText("SKY DEFENDER", 95.0f, 40, COLOR_REEF_CYAN);
    drawCenteredText("KRYPTONIAN REEF", 150.0f, 20, sf::Color::White);

    drawButton("1. START MISSION", 310.0f, 225.0f, 380.0f, 48.0f, menuSelection == 0);
    drawButton("2. WEAPONS HANGAR", 310.0f, 289.0f, 380.0f, 48.0f, menuSelection == 1);
    drawButton("3. FLIGHT CONTROLS", 310.0f, 353.0f, 380.0f, 48.0f, menuSelection == 2);
    drawButton("4. EXIT GAME", 310.0f, 417.0f, 380.0f, 48.0f, menuSelection == 3);

    drawCenteredText("UP/DOWN + ENTER  OR  PRESS 1 - 4", 505.0f, 13, COLOR_GOLD_ACCENT);
    drawCenteredText("HIGH SCORE: " + std::to_string(highScore) +
                     "     |     CREDITS: " + std::to_string(credits),
                     545.0f, 14, COLOR_TEXT_MUTED);
}

void Game::drawHangar()
{
    drawCenteredText("WEAPONS HANGAR", 22.0f, 30, COLOR_REEF_CYAN);

    drawPanel(70.0f, 68.0f, 860.0f, 38.0f, COLOR_PANEL_BG, COLOR_REEF_CYAN);
    drawText("AVAILABLE CREDITS: " + std::to_string(credits), 90.0f, 78.0f, 15, COLOR_GOLD_ACCENT);
    drawText("EQUIPPED: " + hangar.getEquippedWeapon().getName(),
             520.0f, 78.0f, 15, COLOR_EMERALD_OK);

    for (int i = 0; i < hangar.getWeaponCount(); i++)
    {
        const Weapon& w = hangar.getWeapon(i);
        bool isSelected = (i == hangar.getSelectedIndex());

        float cardX = 70.0f;
        float cardY = 122.0f + (float)i * 84.0f;
        float cardW = 860.0f;
        float cardH = 72.0f;

        sf::Color fill = COLOR_CARD_NORMAL;
        sf::Color border = COLOR_REEF_CYAN;
        if (isSelected)
        {
            fill = COLOR_CARD_SELECTED;
            border = COLOR_GOLD_ACCENT;
        }
        drawPanel(cardX, cardY, cardW, cardH, fill, border);

        drawText(w.getName(), cardX + 20.0f, cardY + 11.0f, 17, sf::Color::White);

        std::string statusLabel = "[LOCKED]";
        sf::Color statusColor = COLOR_TEXT_MUTED;
        if (i == hangar.getEquippedIndex())
        {
            statusLabel = "[EQUIPPED]";
            statusColor = COLOR_EMERALD_OK;
        }
        else if (hangar.isOwned(i))
        {
            statusLabel = "[OWNED]";
            statusColor = COLOR_REEF_CYAN;
        }
        drawText(statusLabel, cardX + 695.0f, cardY + 12.0f, 15, statusColor);

        std::string ammoLabel = "INF";
        if (w.getAmmo() >= 0)
        {
            ammoLabel = std::to_string(w.getAmmo());
        }

        std::ostringstream rateStream;
        rateStream << std::fixed << std::setprecision(2) << w.getFireRate() << "s";

        std::string stats = "DAMAGE: " + std::to_string(w.getDamage()) +
                            "      COOLDOWN: " + rateStream.str() +
                            "      AMMO: " + ammoLabel +
                            "      COST: " + std::to_string(w.getCost());
        drawText(stats, cardX + 20.0f, cardY + 42.0f, 13, sf::Color(225, 240, 175));
    }

    drawCenteredText(hangarMessage, 565.0f, 15, COLOR_REEF_CYAN);
    drawCenteredText("UP/DOWN: SELECT   |   B / ENTER: BUY & EQUIP   |   E: EQUIP   |   ESC: MENU",
                     615.0f, 13, COLOR_GOLD_ACCENT);
}

void Game::drawGameplay()
{
    drawObstacles();
    drawEnemies();
    drawEnemyBullets();

    for (int i = 0; i < (int)powerUps.size(); i++)
    {
        powerUps[i].render(window);
    }

    for (int i = 0; i < (int)projectiles.size(); i++)
    {
        projectiles[i].render(window);
    }

    drawPlayer();

    if (hitFlashTimer > 0.0f)
    {
        sf::RectangleShape flash({WINDOW_WIDTH, WINDOW_HEIGHT});
        flash.setFillColor(sf::Color(240, 40, 55, 70));
        window.draw(flash);
    }

    drawHUD();
}

void Game::drawPauseMenu()
{
    drawGameplay();

    sf::RectangleShape overlay({WINDOW_WIDTH, WINDOW_HEIGHT});
    overlay.setFillColor(sf::Color(0, 0, 0, 175));
    window.draw(overlay);

    drawPanel(260.0f, 165.0f, 480.0f, 340.0f, COLOR_PANEL_BG, COLOR_REEF_CYAN);

    drawCenteredText("GAME PAUSED", 195.0f, 34, COLOR_REEF_CYAN);
    drawCenteredText("ENTER / ESC  :  RESUME FLIGHT", 280.0f, 16, sf::Color::White);
    drawCenteredText("R  :  RESTART MISSION", 325.0f, 16, sf::Color::White);
    drawCenteredText("M  :  RETURN TO MAIN MENU", 370.0f, 16, sf::Color::White);
    drawCenteredText("V  :  TOGGLE AUDIO MUTE", 415.0f, 16, COLOR_GOLD_ACCENT);
}

void Game::drawEndScreen(bool victory)
{
    drawPanel(230.0f, 130.0f, 540.0f, 410.0f, COLOR_PANEL_BG,
              victory ? COLOR_EMERALD_OK : COLOR_CORAL_DANGER);

    if (victory)
    {
        drawCenteredText("MISSION VICTORY!", 165.0f, 36, COLOR_EMERALD_OK);
    }
    else
    {
        drawCenteredText("GAME OVER", 165.0f, 38, COLOR_CORAL_DANGER);
    }

    drawCenteredText("FINAL SCORE : " + std::to_string(score), 255.0f, 19, sf::Color::White);
    drawCenteredText("HIGH SCORE  : " + std::to_string(highScore), 300.0f, 17, COLOR_GOLD_ACCENT);
    drawCenteredText("CREDITS     : " + std::to_string(credits), 342.0f, 16, COLOR_REEF_CYAN);

    drawCenteredText("ENTER / R  :  PLAY AGAIN", 425.0f, 16, sf::Color::White);
    drawCenteredText("M / ESC    :  MAIN MENU", 465.0f, 16, COLOR_TEXT_MUTED);
}

void Game::drawControls()
{
    drawPanel(160.0f, 75.0f, 680.0f, 535.0f, COLOR_PANEL_BG, COLOR_REEF_CYAN);

    drawCenteredText("FLIGHT CONTROLS", 105.0f, 30, COLOR_REEF_CYAN);
    drawCenteredText("ARROW KEYS / WASD  :  MOVE AIRCRAFT", 190.0f, 15, sf::Color::White);
    drawCenteredText("SPACE  :  FIRE EQUIPPED WEAPON", 240.0f, 15, sf::Color::White);
    drawCenteredText("B  :  DETONATE SONIC BOMB (CLEARS ENEMIES & SHOTS)", 290.0f, 15, sf::Color::White);
    drawCenteredText("ESC  :  PAUSE GAME / RETURN BACK", 340.0f, 15, sf::Color::White);
    drawCenteredText("V  :  MUTE / UNMUTE AUDIO", 390.0f, 15, sf::Color::White);
    drawCenteredText("HANGAR  :  UP/DOWN SELECT, B/ENTER BUY, E EQUIP", 445.0f, 15, COLOR_GOLD_ACCENT);
    drawCenteredText("PRESS ENTER OR ESC TO RETURN", 530.0f, 15, COLOR_REEF_CYAN);
}

void Game::render()
{
    drawBackground();

    if (state == GameState::MainMenu)
    {
        drawMainMenu();
    }
    else if (state == GameState::Hangar)
    {
        drawHangar();
    }
    else if (state == GameState::Playing)
    {
        drawGameplay();
    }
    else if (state == GameState::Paused)
    {
        drawPauseMenu();
    }
    else if (state == GameState::GameOver)
    {
        drawEndScreen(false);
    }
    else if (state == GameState::Victory)
    {
        drawEndScreen(true);
    }
    else if (state == GameState::Controls)
    {
        drawControls();
    }

    window.display();
}
