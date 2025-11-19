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
#include <vector>

using json = nlohmann::json;

constexpr int DEFAULT_LEVEL_COUNT = 10; // If add more levels, dynamic adjustment knob almost here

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
    int getTotalStars() const; // currency = sum of stars earned
	int getStars(const int levelId) const { return stars[levelId - 1]; };

    // setters
    void setUsername(std::string text);
    void setHighestLevelUnlocked(int value);
	void setStars(const int levelId, const int stars);

    // save
    json toJson() const;
    static PlayerData fromJson(const json& j);
    bool save() const;
    void load();


    // points/currency functions
    int getTotalScore() const { return totalScore; }
    bool isLevelCompleted(int levelId) const { return (levelId>=1 && levelId<= (int)levelCompleted.size()) ? levelCompleted[levelId-1] : false; }
    void addScore(int delta) { totalScore += delta; if (totalScore < 0) totalScore = 0; }
    void setLevelCompleted(int levelId, bool v) { if (levelId>=1){ if((int)levelCompleted.size()<DEFAULT_LEVEL_COUNT) levelCompleted.resize(DEFAULT_LEVEL_COUNT,false); if (levelId-1 < (int)levelCompleted.size()) levelCompleted[levelId-1]=v; } }

private:
    std::string username;
    int highestLevelUnlocked;
	std::vector<int> stars;

    // points/currency functions
    int totalScore = 0;
    std::vector<bool> levelCompleted;
};
