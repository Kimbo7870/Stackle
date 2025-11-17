// /*
//  * saveData.h
//  *
//  *  Created on: Oct 20, 2025
//  *      Author: jeremy
//  *
//  *      Types of data that can be saved
//  */


// #pragma once
// #include <vector>
// #include <string>

// struct Tile;
// struct Board;

// const string 

// struct LevelData {
//     int levelID;
//     int bestScore;
//     double elapsedSeconds;
//     int stars;
//     bool completed;

//     LevelData(int LevelIDParam, int bestScoreParam = 0, double elapsedSecondsParam = 0.0, int starsParam = 0, bool completedParam = false) :
//         levelID(LevelIDParam), bestScore(bestScoreParam), elapsedSeconds(elapsedSecondsParam), stars(starsParam), completed(completedParam) {}
// };

// struct BoardData {
//     int levelID;
//     int rows;
//     int cols;
//     std::vector<std::string> mask;
//     std::vector<Tile> pieces;

//     BoardData(int LevelIDParam, int rowsParam = 0, int colsParam = 0, std::vector<std::string> maskParam = {}, std::vector<Tile> piecesParam = {}) :
//         levelID(LevelIDParam), rows(rowsParam), cols(colsParam), mask(maskParam), pieces(piecesParam) {}
// };

// struct SaveData {
//     std::string playerName;            
//     int highestLevelUnlocked;
//     int currency;
//     std::vector<LevelData> savedLevels;
//     std::vector<BoardData> savedBoards;

//     SaveData(std::string playerNameParam = "Unknown", int highestLevelUnlockedParam, int currencyParam, std::vector<LevelData> savedLevelsParam = {}, std::vector<BoardData> savedBoardsParam = {}) :
//         playerName(playerNameParam), highestLevelUnlocked(highestLevelUnlockedParam), currency(currencyParam), savedLevels(savedLevelsParam), savedBoards(savedBoardsParam) {}
// };

