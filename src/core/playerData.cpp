/*
 * playerData.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of player data.
 */

#include "core/playerData.h"
#include <fstream>
#include <filesystem>
#include <algorithm> ///

// constructors
PlayerData::PlayerData() : username("Player1"), highestLevelUnlocked(1), stars(DEFAULT_LEVEL_COUNT, 0), totalScore(0), levelCompleted(DEFAULT_LEVEL_COUNT, false) {}
    // : username("Player1"), highestLevelUnlocked(1), stars(10, 0) {}

PlayerData::PlayerData(std::string username) : username(username), highestLevelUnlocked(1), stars(DEFAULT_LEVEL_COUNT, 0), totalScore(0), levelCompleted(DEFAULT_LEVEL_COUNT, false) {}

// third ctor
    // : username(username), highestLevelUnlocked(1), stars(10, 0) {}

PlayerData::PlayerData(std::string username, int highestLevelUnlocked, int currency) : username(username), highestLevelUnlocked(highestLevelUnlocked), stars(DEFAULT_LEVEL_COUNT, 0), totalScore(0), levelCompleted(DEFAULT_LEVEL_COUNT, false) {}
    // : username(username), highestLevelUnlocked(highestLevelUnlocked), stars(10, 0) {}

int PlayerData::getTotalStars() const {
	int sum = 0;
	for (const auto& star : stars)
		sum += star;
	return sum;
}

// setters
void PlayerData::setUsername(std::string text) {
    username = text;
}

void PlayerData::setHighestLevelUnlocked(int value) {
    if(value > highestLevelUnlocked){
        highestLevelUnlocked = value;
    }
}

void PlayerData::setStars(const int levelId, const int starsVal) {              ///
	if (levelId >= 1 && levelId <= (int)stars.size())                           ///
        this->stars[levelId - 1] = starsVal;                                    ///
}

// save
json PlayerData::toJson() const {
    json j;
    j["username"] = username;
    j["highestLevelUnlocked"] = highestLevelUnlocked;

    json starsJson = json::array();                                             /// FIX: declare
    for (size_t i = 0; i < stars.size(); ++i) starsJson.push_back(stars[i]);    /// FIX: remove duplicate push
    j["stars"] = starsJson;

    j["totalScore"] = totalScore;                                               ///
    json completed = json::array();                                             ///
    size_t n = std::max(levelCompleted.size(), (size_t)DEFAULT_LEVEL_COUNT);    ///
    for (size_t i = 0; i < n; ++i) {                                            ///
        bool v = (i < levelCompleted.size()) ? levelCompleted[i] : false;       ///
        completed.push_back(v);                                                 ///
    }                                                                           ///
    j["levelCompleted"] = completed;                                            ///

    // Persist themes                                                          ///
    json owned = json::array();                                                 ///
    for (const auto& s : ownedThemes) owned.push_back(s);                       ///
    j["ownedThemes"] = owned;                                                   ///
    j["selectedTheme"] = selectedTheme;                                         ///
    return j;
}

PlayerData PlayerData::fromJson(const json& j) {
    PlayerData data;

	data.username = j.value("username", std::string("Player1"));               ///
    data.highestLevelUnlocked = j.value("highestLevelUnlocked", 1);            ///

    // Stars
    data.stars.assign(DEFAULT_LEVEL_COUNT, 0);
    if (j.contains("stars") && j["stars"].is_array()) {                         ///
        const auto& sj = j["stars"];                                            ///
        size_t limit = std::min((size_t)DEFAULT_LEVEL_COUNT, sj.size());        ///
        for (size_t i = 0; i < limit; ++i) {                                    ///
            try { data.stars[i] = sj[i].get<int>(); } catch (...) {}            ///
        }                                                                       ///
    }                                                                           ///

    // Score
    data.totalScore = 0;                                                        ///
    if (j.contains("totalScore")) {                                            ///
        try { data.totalScore = std::max(0, j["totalScore"].get<int>()); }     ///
        catch (...) {}                                                          ///
    }                                                                           ///

    // Level completed
    data.levelCompleted.assign(DEFAULT_LEVEL_COUNT, false);                     ///
    if (j.contains("levelCompleted") && j["levelCompleted"].is_array()) {       ///
        const auto& lc = j["levelCompleted"];                                   ///
        size_t limit = std::min((size_t)DEFAULT_LEVEL_COUNT, lc.size());        ///
        for (size_t i = 0; i < limit; ++i) {                                    ///
            try { data.levelCompleted[i] = lc[i].get<bool>(); } catch (...) {}  ///
        }                                                                       ///
    }                                                                           ///

    // Themes: owned + selected                                                 ///
    data.ownedThemes.clear();                                                   ///
    if (j.contains("ownedThemes") && j["ownedThemes"].is_array()) {             ///
        for (const auto& v : j["ownedThemes"]) {                                ///
            try { data.ownedThemes.push_back(v.get<std::string>()); }           ///
            catch (...) {}                                                      ///
        }                                                                       ///
    }                                                                           ///
    data.selectedTheme = j.value("selectedTheme", std::string("classic"));      ///

    // Ensure "classic" is always owned and selection is valid                  ///
    bool hasClassic = false;                                                    ///
    for (const auto& s : data.ownedThemes) if (s == "classic") { hasClassic = true; break; } ///
    if (!hasClassic) data.ownedThemes.push_back("classic");                     ///
    if (data.selectedTheme.empty()) data.selectedTheme = "classic";             ///
    { bool hasSelected = false; for (const auto& s : data.ownedThemes) if (s == data.selectedTheme) { hasSelected = true; break; } ///
      if (!hasSelected) data.ownedThemes.push_back(data.selectedTheme); }       ///

    return data;
}

bool PlayerData::save() const {
    try {
        std::filesystem::create_directories("src/saves");
		std::ofstream file("src/saves/save.json");
        if (!file.is_open())
            return false;

        file << toJson().dump(4);
        return true;
    }
    catch (...) {
        return false;
    }
}

void PlayerData::load() {
    std::ifstream file("src/saves/save.json");

    if (!file.is_open()) {
        // If file doesn't exist, create a default save
        PlayerData defaultData;
        // Ensure default save owns classic and selects it                     ///
        defaultData.selectedTheme = "classic";                                  ///
        defaultData.addOwnedTheme("classic");                                    ///
        defaultData.save();
        *this = defaultData;                                                    /// ensure this object gets defaults
        return;
    }

    json j;
    file >> j;
    const auto temp = PlayerData::fromJson(j);
	username = temp.username;
	highestLevelUnlocked = temp.highestLevelUnlocked;
	stars = temp.stars;

    totalScore = temp.totalScore;                                               ///
    levelCompleted = temp.levelCompleted;                                       ///
    ownedThemes   = temp.ownedThemes;                                           ///
    selectedTheme = temp.selectedTheme;                                         ///
}
