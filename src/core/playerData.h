/*
 * playerData.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Manages player profile data including username, level progress, stars earned,
 *      theme ownership, and currency balance. Handles persistence via JSON file I/O.
 */

#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

constexpr int DEFAULT_LEVEL_COUNT = 8; // If add more levels, dynamic adjustment knob almost here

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

    // points/currency functions
    int getTotalScore() const { return totalScore; }
    bool isLevelCompleted(int levelId) const { return (levelId>=1 && levelId<= (int)levelCompleted.size()) ? levelCompleted[levelId-1] : false; }
    void addScore(int delta) { totalScore += delta; if (totalScore < 0) totalScore = 0; }
    void setLevelCompleted(int levelId, bool v) { if (levelId>=1){ if((int)levelCompleted.size()<DEFAULT_LEVEL_COUNT) levelCompleted.resize(DEFAULT_LEVEL_COUNT,false); if (levelId-1 < (int)levelCompleted.size()) levelCompleted[levelId-1]=v; } }

    // Theme
    bool canAfford(int cost) const { return totalScore >= cost; }
    bool spendPoints(int cost) { if (totalScore >= cost){ totalScore -= cost; return true; } return false; } 

    void addOwnedTheme(const std::string& id) { if (!ownsTheme(id)) ownedThemes.push_back(id); } 
    bool ownsTheme(const std::string& id) const { for (auto& s : ownedThemes) if (s == id) return true; return false; } 
    void setSelectedTheme(const std::string& id) { selectedTheme = id; } 
    const std::string& getSelectedTheme() const { return selectedTheme; } 
    const std::vector<std::string>& getOwnedThemes() const { return ownedThemes; } 

private:
    std::string username;
    int highestLevelUnlocked;
	std::vector<int> stars;

    // points/currency functions
    int totalScore = 0;
    std::vector<bool> levelCompleted;

    // Theme
    std::vector<std::string> ownedThemes;  // persisted list
    std::string selectedTheme = "classic";  // persisted chosen theme

    float musicVolume;
    float sfxVolume;
};
