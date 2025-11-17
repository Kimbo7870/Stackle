/*
 * playerData.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent player data.
 */

#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>

using json = nlohmann::json;

class PlayerData {
public:
    // constructors
    PlayerData();
    PlayerData(std::string username);
    PlayerData(std::string username, int highestLevelUnlocked, int currency);

    // deconstructors
    ~PlayerData() = default;

    // getters
    std::string getUsername() const { return username; };
    int getHighestLevelUnlocked() const { return highestLevelUnlocked; };
    int getCurrency() const { return currency; };

    // setters
    void setUsername(std::string text);
    void setHighestLevelUnlocked(int value);
    void setCurrency(int value);
    void addCurrency(int value);
    void subCurrency(int value);

    // save
    json toJson() const;
    static PlayerData fromJson(const json& j);
    bool save() const;
    static PlayerData load(const std::string& username);

private:
    std::string username;
    int highestLevelUnlocked;
    int currency;
};
