// File: EnemyManager.h | Module: Feature #2 - Enemy Management Container (Proposal)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#ifndef ENEMYMANAGER_H
#define ENEMYMANAGER_H

#include "Enemy.h"
#include "EnemyFactory.h"

class EnemyManager {
private:
    int capacity;
    int count;
    Enemy** enemies;

    EnemyFactory factory;
    float arenaWidth;
    float arenaHeight;
    float spawnInterval;
    float spawnTimer;
    int stage;

    float randomX() const;
    void removeAt(int index);

public:
    EnemyManager();
    EnemyManager(float arenaWidth, float arenaHeight);

    ~EnemyManager();
    EnemyManager(const EnemyManager&) = delete;
    EnemyManager& operator=(const EnemyManager&) = delete;

    Enemy* spawnDrone(float x, float y);
    Enemy* spawnDrone();
    Enemy* spawnZigZagDrone(float x, float y);
    Enemy* spawnZigZagDrone();
    Enemy* spawnBoss();

    void update(float deltaTime);
    int removeDefeated();
    void clear();

    void setStage(int newStage);

    Enemy* getEnemy(int index) const;
    int getActiveCount() const;
    bool isBossAlive() const;
};

#endif
