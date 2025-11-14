/*
 * board.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      Save data tyoes
 */

#pragma once
#include <vector>
#include <string>

struct SaveData {
    int highestLevelUnlocked = 1;      // player can play 1..highestLevelUnlocked
    int softCurrency = 0;              // coins, stars, whatever
    int bestScore = 0;                 // global best, maybe change this to best score for each level
    std::vector<int> levelStars;       // index = level-1, value = 0..3 stars
    std::string playerName;            
};
