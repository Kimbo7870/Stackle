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

#include <algorithm>

 // constructors
PlayerData::PlayerData() : username("Player1"), highestLevelUnlocked(1), stars(DEFAULT_LEVEL_COUNT, 0), totalScore(0), levelCompleted(DEFAULT_LEVEL_COUNT, false) {}

PlayerData::PlayerData(std::string username) : username(username), highestLevelUnlocked(1), stars(DEFAULT_LEVEL_COUNT, 0), totalScore(0), levelCompleted(DEFAULT_LEVEL_COUNT, false) {}

// third ctor
    // : username(username), highestLevelUnlocked(1), stars(10, 0) {}

PlayerData::PlayerData(std::string username, int highestLevelUnlocked, int currency) : username(username), highestLevelUnlocked(highestLevelUnlocked), stars(DEFAULT_LEVEL_COUNT, 0), totalScore(0), levelCompleted(DEFAULT_LEVEL_COUNT, false) {}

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

void PlayerData::setStars(const int levelId, const int stars) {
	this->stars[levelId - 1] = stars;
}

// save
json PlayerData::toJson() const {
    json j;
    j["username"] = username;
    j["highestLevelUnlocked"] = highestLevelUnlocked;

    json starsJson = json::array();
    for (size_t i = 0; i < stars.size(); ++i) starsJson.push_back(stars[i]);
    j["stars"] = starsJson;

    // track score/currencyData
    j["totalScore"] = totalScore; 
    json completed = json::array();
    size_t n = std::max(levelCompleted.size(), (size_t)DEFAULT_LEVEL_COUNT);
    for (size_t i = 0; i < n; ++i) {
        bool v = (i < levelCompleted.size()) ? levelCompleted[i] : false;
        completed.push_back(v);
    }
    j["levelCompleted"] = completed;
    return j;
}

PlayerData PlayerData::fromJson(const json& j) {
    PlayerData data;

	data.username = j.at("username").get<std::string>();
    data.highestLevelUnlocked = j.at("highestLevelUnlocked").get<int>();
    const auto& stars = j.at("stars");

    data.stars.assign(DEFAULT_LEVEL_COUNT, 0);
    try {
        const auto& sj = j.at("stars");                                
        size_t limit = std::min((size_t)DEFAULT_LEVEL_COUNT, sj.size());
        for (size_t i = 0; i < limit; ++i) data.stars[i] = sj[i].get<int>();
    } catch (...) {}// check if data disappears


    data.totalScore = 0;
    if (j.contains("totalScore")) {
        try { data.totalScore = std::max(0, j["totalScore"].get<int>()); } catch (...) {}
    }
    data.levelCompleted.assign(DEFAULT_LEVEL_COUNT, false);
    if (j.contains("levelCompleted")) { 
        try { 
            const auto& lc = j["levelCompleted"]; 
            size_t limit = std::min((size_t)DEFAULT_LEVEL_COUNT, lc.size());
            for (size_t i = 0; i < limit; ++i) data.levelCompleted[i] = lc[i].get<bool>();
        } catch (...) {}
    } 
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
        defaultData.save();
        return;
    }

    json j;
    file >> j;
    const auto temp = PlayerData::fromJson(j);
	username = temp.username;
	highestLevelUnlocked = temp.highestLevelUnlocked;
	stars = temp.stars;

    totalScore = temp.totalScore;
    levelCompleted = temp.levelCompleted;
}
