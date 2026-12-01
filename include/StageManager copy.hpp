// File: StageManager.hpp | Module: Feature #9 - Stage Progression (Proposal)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#ifndef STAGEMANAGER_HPP
#define STAGEMANAGER_HPP

class StageManager
{
private:
    int currentStage;
    int maxStages;
    int pointsPerStage;

public:
    StageManager(int startStage = 1, int totalStages = 3, int stageThreshold = 400);

    void reset();
    void update(int currentScore);

    int getCurrentStage() const;
    int getMaxStages() const;
    bool isStageCompleted(int currentScore) const;
    bool isFinalStageCleared(int currentScore) const;
};

#endif
