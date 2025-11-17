// /*
//  * saver.cpp
//  *
//  *  Created on: Nov 16, 2025
//  *      Author: jeremy
//  *
//  *      Implements the saving functions.
//  */

// #include "core/saver.h"
// #include <fstream>
// #include <nlohmann/json.hpp>

// using json = nlohmann:json;

// // Save to a file
// bool Saver::saveToFile(const SaveData& data, const std::string& filename) {
//     json j;
//     to_json(j, data);

//     std::ofstream file(filename);
//     if (!file.is_open())
//         return false;

//     file << j.dump(4);  // pretty printing
//     return true;
// }

// // Read from a file
// bool Saver::loadFromFile(SaveData& outData, const std::string& filename) {
//     std::ifstream file(filename);
//     if (!file.is_open())
//         return false; // file not found

//     json j;
//     file >> j;

//     from_json(j, outData);
//     return true;
// }


// // LevelData
// void Saver::to_json(json& j, const LevelData& d) {
//     j = {
//         {"levelID", d.levelID},
//         {"bestScore", d.bestScore},
//         {"elapsedSeconds", d.elapsedSeconds},
//         {"stars", d.stars},
//         {"completed", d.completed}
//     };
// }

// void Saver::from_json(const json& j, LevelData& d) {
//     d.levelID        = j.value("levelID", 0);
//     d.bestScore      = j.value("bestScore", 0);
//     d.elapsedSeconds = j.value("elapsedSeconds", 0.0);
//     d.stars          = j.value("stars", 0);
//     d.completed      = j.value("completed", false);
// }


// // BoardData
// void Saver::to_json(json& j, const BoardData& d) {
//     j = {
//         {"levelID", d.levelID},
//         {"rows", d.rows},
//         {"cols", d.cols},
//         {"mask", d.mask},
//         {"pieces", json::array()}
//     };

//     for (const auto& p : d.pieces) {
//         json pieceJson;
//         to_json(pieceJson, p);
//         j["pieces"].push_back(pieceJson);
//     }
// }

// void Saver::from_json(const json& j, BoardData& d) {
//     d.levelID = j.value("levelID", 0);
//     d.rows    = j.value("rows", 0);
//     d.cols    = j.value("cols", 0);
//     d.mask    = j.value("mask", std::vector<std::string>{});

//     d.pieces.clear();
//     for (auto& p : j.at("pieces")) {
//         Tile t(0, {}); 
//         from_json(p, t);
//         d.pieces.push_back(t);
//     }
// }


// // SaveData
// void Saver::to_json(json& j, const SaveData& d) {
//     j = {
//         {"playerName", d.playerName},
//         {"highestLevelUnlocked", d.highestLevelUnlocked},
//         {"currency", d.currency},
//         {"savedLevels", json::array()},
//         {"savedBoards", json::array()}
//     };

//     for (const auto& lvl : d.savedLevels) {
//         json obj;
//         to_json(obj, lvl);
//         j["savedLevels"].push_back(obj);
//     }

//     for (const auto& b : d.savedBoards) {
//         json obj;
//         to_json(obj, b);
//         j["savedBoards"].push_back(obj);
//     }
// }

// void Saver::from_json(const json& j, SaveData& d) {
//     d.playerName          = j.value("playerName", "Unknown");
//     d.highestLevelUnlocked = j.value("highestLevelUnlocked", 1);
//     d.currency             = j.value("currency", 0);

//     d.savedLevels.clear();
//     for (auto& lvl : j.at("savedLevels")) {
//         SavedLevelData s;
//         from_json(lvl, s);
//         d.savedLevels.push_back(s);
//     }

//     d.savedBoards.clear();
//     for (auto& bd : j.at("savedBoards")) {
//         SavedBoardData b;
//         from_json(bd, b);
//         d.savedBoards.push_back(b);
//     }
// }
