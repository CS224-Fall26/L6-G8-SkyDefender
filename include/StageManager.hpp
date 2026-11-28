#ifndef STAGEMANAGER_HPP
#define STAGEMANAGER_HPP

class StageManager
{
private:
    int currentStage;
    int maxStages;
    int pointsPerStage;

public:
    StageManager(int startStage = 1, int totalStages = 3, int stageThreshold = 500);

    void reset();
    void update(int currentScore);

    int getCurrentStage() const;
    int getMaxStages() const;
    bool isStageCompleted(int currentScore) const;
    bool isFinalStageCleared(int currentScore) const;
};

#endif