#include "../include/StageManager.hpp"

StageManager::StageManager(int startStage, int totalStages, int stageThreshold)
    : currentStage(startStage), maxStages(totalStages), pointsPerStage(stageThreshold)
{
    if (currentStage < 1)
        currentStage = 1;
    if (maxStages < 1)
        maxStages = 1;
    if (pointsPerStage <= 0)
        pointsPerStage = 500;
}

void StageManager::reset()
{
    currentStage = 1;
}

void StageManager::update(int currentScore)
{
    while (currentStage < maxStages && currentScore >= currentStage * pointsPerStage)
    {
        currentStage++;
    }
}

int StageManager::getCurrentStage() const
{
    return currentStage;
}

int StageManager::getMaxStages() const
{
    return maxStages;
}

bool StageManager::isStageCompleted(int currentScore) const
{
    return currentScore >= currentStage * pointsPerStage;
}

bool StageManager::isFinalStageCleared(int currentScore) const
{
    return currentStage >= maxStages && currentScore >= maxStages * pointsPerStage;
}