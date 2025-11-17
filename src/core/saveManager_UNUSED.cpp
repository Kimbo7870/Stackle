// #include "saveData.h"
// #include <fstream>
// #include <nlohmann/json.hpp>

// // Loads the current save via filename
// SaveData loadSave(const std::string& filename){
//     saveData data;
//     std::ifstream infile(filename);
//     if (!infile.is_open()) return data;

//     // Defines a json variable
//     nlohmann::json j;
//     infile >> j;

//     // Assigning struct values
//     data.playerName = j[playerName];
//     data.highestLevelUnlocked = j[highestLevelUnlocked];
//     data.currency = j[currency];

//     // Loops through the savedLevel attributes
//     for (const auto& levelData :: j["savedLevels"]){
//         data.savedLevels.emplace_back(
//             levelData["levelID"],
//             levelData["bestScore"],
//             levelData["elapsedTime"],
//             levelData["stars"]
//         );
//         data.savedLevels.back().completed = levelData["completed"];
//     }
//     return data;
// }

// // Called when the game is saved
// void saveGame(const SaveData& data, const std::string& filename){
//     nlohmann::json j;
//     j["playerName"] = data.playerName;
//     j["highestLevelUnlocked"] = data.highestLevelUnlocked;
//     j["currency"] = data.currency;
    
//     // Loops through the saved levels attributes
//     for (const auto& levelData :: data.savedLevels){
//         j["savedLevels"].pushback({
//             {"levelID", levelData.levelID},
//             {"bestScore", levelData.bestScore},
//             {"elapsedTime", levelData.elapsedTime},
//             {"stars", levelData.stars},
//             {"completed", levelData.completed},
//         });
//     }
//     std::ofstream outFile(filename);
//     // 
//     outFile << j.dump(4);
// }