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
    float getMusicVolume() const { return musicVolume; }
    float getSfxVolume() const { return sfxVolume; }

    // setters
    void setUsername(std::string text);
    void setHighestLevelUnlocked(int value);
	void setStars(const int levelId, const int stars);
    void setMusicVolume(float volume) { musicVolume = volume; }
    void setSfxVolume(float volume) { sfxVolume = volume; }

    // save
    json toJson() const;
    static PlayerData fromJson(const json& j);
    bool save() const;
    void load();

private:
    std::string username;
    int highestLevelUnlocked;
	std::vector<int> stars;

    float musicVolume;
    float sfxVolume;
};
