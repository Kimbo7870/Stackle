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

 // constructors
PlayerData::PlayerData()
    : username("Player1"), highestLevelUnlocked(1), currency(0), stars(10, 0) {}

PlayerData::PlayerData(std::string username)
    : username(username), highestLevelUnlocked(1), currency(0), stars(10, 0) {}

PlayerData::PlayerData(std::string username, int highestLevelUnlocked, int currency)
    : username(username), highestLevelUnlocked(highestLevelUnlocked), currency(currency), stars(10, 0) {}

// setters
void PlayerData::setUsername(std::string text) {
    username = text;
}

void PlayerData::setHighestLevelUnlocked(int value) {
    highestLevelUnlocked = value;
}

void PlayerData::setCurrency(int value) {
    currency = value;
}

void PlayerData::addCurrency(int value) {
    currency += value;
}

void PlayerData::subCurrency(int value) {
    currency -= value;
}

void PlayerData::setStars(const int levelId, const int stars) {
	this->stars[levelId - 1] = stars;
}

// save
json PlayerData::toJson() const {
    json j;
    j["username"] = username;
    j["highestLevelUnlocked"] = highestLevelUnlocked;
    j["currency"] = currency;

    json starsJson = json::array();
    for (int i = 0; i < 10; ++i)
        starsJson.push_back(stars[i]);
    j["stars"] = starsJson;
    return j;
}

PlayerData PlayerData::fromJson(const json& j) {
    PlayerData data;

	data.username = j.at("username").get<std::string>();
    data.highestLevelUnlocked = j.at("highestLevelUnlocked").get<int>();
    data.currency = j.at("currency").get<int>();
    const auto& stars = j.at("stars");
    for (int i = 0; i < 10; ++i)
		data.stars[i] = stars[i].get<int>();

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
	currency = temp.currency;
	highestLevelUnlocked = temp.highestLevelUnlocked;
	stars = temp.stars;
}
