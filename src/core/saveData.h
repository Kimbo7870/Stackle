/*
 * saveData.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jeremy
 *
 *      Save data tyoes
 */


#pragma once
#include <vector>
#include <string>

struct SavedLevelData {
    int levelID;
    int bestScore;
    double elapsedSeconds;
    int stars;
    bool completed;
    SavedLevelData(int LevelID, int bestScore = 0, double elapsedSeconds = 0.0, int stars = 0) :
        levelID(LevelID), bestScore(bestScore), elapsedSeconds(elapsedSeconds), stars(stars) {}
};

struct SaveData {
    std::string playerName;            
    int highestLevelUnlocked;
    int currency;
    std::vector<SavedLevelData> savedLevels;
    SaveData(std::string playerNameParam = "Unknown", int highestLevelUnlockedParam, int currencyParam) :
        playerName(playerNameParam), highestLevelUnlocked(highestLevelUnlockedParam), currency(currencyParam) {}
};