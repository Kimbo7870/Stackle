/*
 * saver.h
 *
 *  Created on: Nov 16, 2025
 *      Author: jeremy
 *
 *      Saves and recalls data between games.
 */

#pragma once
#include "core/saveData.h"
#include <string>

class Saver {
public:
    static bool saveToFile(const SaveData& data, const std::string& filename);
    static bool loadFromFile(const SaveData& data, const std::string& filename);

private:
    // Level Data
    static void to_json(json& j, const LevelData& d);
    static void from_json(const json& j, LevelData& d);

    // Board Data
    static void to_json(json& j, const BoardData& d);
    static void from_json(const json& j, BoardData& d);

    // Save Data
    static void to_json(json& j, const SaveData& d);
    static void from_json(const json& j, SaveData& d);
};
