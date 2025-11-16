/*
 * saveData.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jeremy
 *
 *      Types of data that can be saved
 */


#pragma once
#include <vector>
#include <string>

struct Tile;
struct Board;

struct SavedLevelData {
    int levelID;
    int bestScore;
    double elapsedSeconds;
    int stars;
    bool completed;

    SavedLevelData(int LevelID, int bestScore = 0, double elapsedSeconds = 0.0, int stars = 0, bool completed = false) :
        levelID(LevelID), bestScore(bestScore), elapsedSeconds(elapsedSeconds), stars(stars), completed(completed) {}
};

struct SavedBoardData {
    int levelID;
    int rows;
    int cols;
    std::vector<std::string> mask;
    std::vector<Tile> pieces;

    SavedLevelData(int LevelID, int rows = 0, int cols = 0, std::vector<std::string> mask = {}, std::vector<Tile> pieces = {}) :
        levelID(LevelID), rows(rows), cols(cols), mask(mask), pieces(pieces) {}
};

struct SaveData {
    std::string playerName;            
    int highestLevelUnlocked;
    int currency;
    std::vector<SavedLevelData> savedLevels;
    std::vector<SavedBoardData> savedBoards;

    SaveData(std::string playerName = "Unknown", int highestLevelUnlocked, int currency, std::vector<std::string> savedLevels = {}, std::vector<Tile> savedBoards = {}) :
        playerName(playerName), highestLevelUnlocked(highestLevelUnlocked), currency(currency), savedLevels(savedLevels), savedBoards(savedBoards) {}
};

