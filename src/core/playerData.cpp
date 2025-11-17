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

// other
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
