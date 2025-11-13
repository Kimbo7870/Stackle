#pragma once
#include <set>

// NOTE: Currently, this level tracking resets each time the program runs

// ProgressManager - data class that tracks which levels are incomplete/complete (the unlock feature) using a set
// - At init, Level ids and highestUnlockedLevel set to 1
// - function completeLevel(id) marks id as completed and unlocks next level (if next highest level exists)

class ProgressManager {
public:
    static ProgressManager& getInstance() {
        static ProgressManager instance;
        return instance;
    }

    // helper function, check if certain level is completed
    bool isLevelCompleted(int levelId) const {
        return completedLevels.find(levelId) != completedLevels.end();
    }

    // If user completes level, mark a level as completed and unlock the next level (if any).
    void completeLevel(int levelId) {
        if (levelId < 1) return;
        completedLevels.insert(levelId); // mark completed level as completed by adding to set
        constexpr int FINAL_LEVEL_ID = 4; // **NOTE THAT FINAL_LEVEL_ID IS CURRENTLY HARDCODED, IF ADD MORE LEVELS CHANGE HERE**
        if (levelId >= highestUnlockedLevel && levelId < FINAL_LEVEL_ID) {
            highestUnlockedLevel = levelId + 1; // unlock next level by incrementing 'highestUnlockedLevel' variable
        }
    }

    // helper function, get the highest unlocked level (example use case: show which level u can access or not in level selector)
    int getHighestUnlockedLevel() const {
        return highestUnlockedLevel;
    }

    // helper function, level is considered unlocked if it is between 1 and highestUnlockedLevel
    bool isLevelUnlocked(int levelId) const {
        if (levelId < 1) return false;
        return levelId <= highestUnlockedLevel;
    }

    // reset, just in case, i don't think there is current use case for this rn
    void reset() {
        completedLevels.clear();
        highestUnlockedLevel = 1;
    }

private:
    ProgressManager() = default;

    std::set<int> completedLevels;  // SET THAT TRACKS WHICH LEVELS HAVE BEEN COMPLETE
    int highestUnlockedLevel = 1; 

    // No copying
    ProgressManager(const ProgressManager&) = delete;
    ProgressManager& operator=(const ProgressManager&) = delete;
};
