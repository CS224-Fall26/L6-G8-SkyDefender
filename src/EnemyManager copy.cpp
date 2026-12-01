// File: EnemyManager.cpp | Module: Feature #2 - Enemy Management Implementation 
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#include "../include/EnemyManager.h"
#include <cstdlib>

const float SPAWN_Y = -40.0f;
const float SPAWN_MARGIN = 60.0f;
const int MAX_ENEMIES = 50;

EnemyManager::EnemyManager()
    : capacity(MAX_ENEMIES), count(0), enemies(new Enemy*[MAX_ENEMIES]),
      factory(1000.0f), arenaWidth(1000.0f), arenaHeight(700.0f),
      spawnInterval(1.8f), spawnTimer(0.0f), stage(1)
{
}

EnemyManager::EnemyManager(float arenaWidth, float arenaHeight)
    : capacity(MAX_ENEMIES), count(0), enemies(new Enemy*[MAX_ENEMIES]),
      factory(arenaWidth), arenaWidth(arenaWidth), arenaHeight(arenaHeight),
      spawnInterval(1.8f), spawnTimer(0.0f), stage(1)
{
}

EnemyManager::~EnemyManager()
{
    clear();
    delete[] enemies;
}

float EnemyManager::randomX() const
{
    int range = (int)(arenaWidth - 2 * SPAWN_MARGIN);
    return SPAWN_MARGIN + (float)(rand() % (range + 1));
}

Enemy* EnemyManager::spawnDrone(float x, float y)
{
    if (count == capacity)
    {
        return nullptr;
    }
    Enemy* enemy = factory.createDrone(x, y);
    enemies[count] = enemy;
    count++;
    return enemy;
}

Enemy* EnemyManager::spawnDrone()
{
    return spawnDrone(randomX(), SPAWN_Y);
}

Enemy* EnemyManager::spawnZigZagDrone(float x, float y)
{
    if (count == capacity)
    {
        return nullptr;
    }
    Enemy* enemy = factory.createZigZagDrone(x, y);
    enemies[count] = enemy;
    count++;
    return enemy;
}

Enemy* EnemyManager::spawnZigZagDrone()
{
    return spawnZigZagDrone(randomX(), SPAWN_Y);
}

Enemy* EnemyManager::spawnBoss()
{
    if (count == capacity)
    {
        return nullptr;
    }
    Enemy* enemy = factory.createBoss(arenaWidth / 2.0f, -110.0f);
    enemies[count] = enemy;
    count++;
    return enemy;
}

void EnemyManager::update(float deltaTime)
{
    if (!isBossAlive() && stage < 3)
    {
        spawnTimer += deltaTime;
        if (spawnTimer >= spawnInterval)
        {
            spawnTimer = 0.0f;
            bool useZigZag = (stage >= 2) && (rand() % 2 == 1);
            if (useZigZag)
            {
                spawnZigZagDrone();
            }
            else
            {
                spawnDrone();
            }
        }
    }

    for (int i = 0; i < count; i++)
    {
        enemies[i]->update(deltaTime);
    }
}

void EnemyManager::removeAt(int index)
{
    delete enemies[index];
    enemies[index] = enemies[count - 1];
    count--;
}

int EnemyManager::removeDefeated()
{
    int pointsEarned = 0;
    int i = 0;
    while (i < count)
    {
        if (!enemies[i]->isAlive())
        {
            pointsEarned += enemies[i]->getScoreValue();
            removeAt(i);
        }
        else if (enemies[i]->isOffScreen(arenaHeight))
        {
            removeAt(i);
        }
        else
        {
            i++;
        }
    }
    return pointsEarned;
}

void EnemyManager::clear()
{
    for (int i = 0; i < count; i++)
    {
        delete enemies[i];
    }
    count = 0;
}

void EnemyManager::setStage(int newStage)
{
    if (newStage < 1)
    {
        stage = 1;
    }
    else
    {
        stage = newStage;
    }

    spawnInterval = 1.8f - 0.30f * (stage - 1);
    if (spawnInterval < 0.6f)
    {
        spawnInterval = 0.6f;
    }
}

Enemy* EnemyManager::getEnemy(int index) const
{
    if (index < 0 || index >= count)
    {
        return nullptr;
    }
    return enemies[index];
}

int EnemyManager::getActiveCount() const
{
    return count;
}

bool EnemyManager::isBossAlive() const
{
    for (int i = 0; i < count; i++)
    {
        if (enemies[i]->isBoss() && enemies[i]->isAlive())
        {
            return true;
        }
    }
    return false;
}
