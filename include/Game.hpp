// File: Game.hpp | Module: Features #7, #8 & #10 - Game Screens, Hangar UI & Audio/Visuals // Collective Efforts of TeamMembers
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)
#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

#include "Aircraft.hpp"
#include "EnemyManager.h"
#include "Hangar.hpp"
#include "Obstacle.hpp"
#include "PowerUp.hpp"
#include "StageManager.hpp"
#include "AudioManager.hpp"

enum class GameState
{
    MainMenu,
    Playing,
    Hangar,
    Paused,
    GameOver,
    Victory,
    Controls
};

struct EnemyBullet
{
    float x;
    float y;
    float vx;
    float vy;
    int damage;
    bool active;
};

class Game
{
private:
    sf::RenderWindow window;
    sf::Font font;
    bool fontLoaded;
    AudioManager audio;

    sf::Texture backgroundTexture;
    sf::Texture playerTexture;
    sf::Texture droneTexture;
    sf::Texture zigZagTexture;
    sf::Texture bossTexture;
    sf::Texture obstacleTexture;
    sf::Texture enemyLaserTexture;
    sf::Texture lifeIconTexture;

    bool hasBackgroundTexture;
    bool hasPlayerTexture;
    bool hasDroneTexture;
    bool hasZigZagTexture;
    bool hasBossTexture;
    bool hasObstacleTexture;
    bool hasEnemyLaserTexture;
    bool hasLifeIconTexture;

    GameState state;
    Aircraft player;
    EnemyManager enemyManager;
    StageManager stageManager;
    Hangar hangar;

    std::vector<Projectile> projectiles;
    std::vector<EnemyBullet> enemyBullets;
    std::vector<Obstacle> obstacles;
    std::vector<PowerUp> powerUps;

    int menuSelection;
    int score;
    int highScore;
    int credits;
    int stage;
    std::string hangarMessage;
    std::string bannerText;

    sf::Clock gameClock;
    float nearStarOffset;
    float farStarOffset;
    float damageTimer;
    float hitFlashTimer;
    float obstacleSpawnTimer;
    float enemyFireTimer;
    float powerUpSpawnTimer;
    float shieldTimer;
    float rapidFireTimer;
    float bannerTimer;
    bool bossSpawned;

    void loadResources();

    void handleEvents();
    void handleMainMenuInput(sf::Keyboard::Key key);
    void handleHangarInput(sf::Keyboard::Key key);
    void handlePauseInput(sf::Keyboard::Key key);
    void handleEndScreenInput(sf::Keyboard::Key key);
    void update(float deltaTime);
    void updateGameplay(float deltaTime);
    void render();

    void startNewGame();
    void showBanner(const std::string& message, float duration);
    void applyPlayerDamage(int amount);
    void checkCollisions();
    void updateStage();
    void spawnPowerUp();
    void spawnObstacle();
    void fireEnemyWeapons();

    void drawBackground();
    void drawPanel(float x, float y, float width, float height,
                   sf::Color fillColor, sf::Color borderColor);
    void drawText(const std::string& value, float x, float y,
                  unsigned int size, sf::Color color = sf::Color::White);
    void drawCenteredText(const std::string& value, float y,
                          unsigned int size, sf::Color color = sf::Color::White);
    void drawButton(const std::string& label, float x, float y,
                    float width, float height, bool selected);
    void drawPlayer();
    void drawEnemies();
    void drawObstacles();
    void drawEnemyBullets();
    void drawHUD();
    void drawBossHealthBar();

    void drawMainMenu();
    void drawHangar();
    void drawGameplay();
    void drawPauseMenu();
    void drawEndScreen(bool victory);
    void drawControls();

public:
    Game();
    void run();
};

#endif
