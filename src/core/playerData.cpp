/*
 * playerData.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of player data.
 */

#include "core/playerData.h"

 // constructors
PlayerData::PlayerData()
    : username("Player1"), highestLevelUnlocked(1), currency(0) {}

PlayerData::PlayerData(std::string username)
    : username(username), highestLevelUnlocked(1), currency(0) {}

PlayerData::PlayerData(std::string username, int highestLevelUnlocked, int currency)
    : username(username), highestLevelUnlocked(highestLevelUnlocked), currency(currency) {}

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

// save
json PlayerData::toJson() const {
    json j;
    j["username"] = username;
    j["highestLevelUnlocked"] = highestLevelUnlocked;
    j["currency"] = currency;
    return j;
}

PlayerData PlayerData::fromJson(const json& j) {
    PlayerData data;

    data.username = j.value("username", "Player1");
    data.highestLevelUnlocked = j.value("highestLevelUnlocked", 1);
    data.currency = j.value("currency", 0);

    return data;
}

bool PlayerData::save() const {
    try {
        std::string path = "app/saves/player_" + username + ".json";

        std::ofstream file(path);
        if (!file.is_open())
            return false;

        file << toJson().dump(4);
        return true;
    }
    catch (...) {
        return false;
    }
}

PlayerData PlayerData::load(const std::string& username) {
    std::string path = "app/saves/player_" + username + ".json";
    std::ifstream file(path);

    if (!file.is_open()) {
        // If file doesn't exist, create a default save
        PlayerData defaultData(username);
        defaultData.save();
        return defaultData;
    }

    json j;
    file >> j;

    return PlayerData::fromJson(j);
}
