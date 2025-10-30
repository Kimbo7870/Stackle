/*
 * level.h
 *
 *  Created on: Oct 29, 2025
 *      Author: jyeun
 *
 *      Converts level json files 
 */

#ifndef LEVEL_H_
#define LEVEL_H_
#pragma once
#include "core/tile.h" 
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

struct PieceDef {
    Tile::Id id;                      // the ID in the JSON
    std::vector<CellOffset> cells;      // the shape (relative offsets; include {0,0})
    int count{1};                       // how many copies of this piece in the level
};

struct LevelData {
    std::string name;                   // e.g., "level_3"
    int rows{0}, cols{0};               // board dimensions

    // For each board cell, is it playable? (1) or void (0). Size = rows * cols.
    std::vector<std::uint8_t> boardMask;

    // The set of pieces available in this level (by definition, not placement).
    std::vector<PieceDef> pieces;
};

struct LevelLoader {
    static LevelData fromJsonString(std::string_view jsonText);          // parse from in-memory text
    static LevelData fromFile(const std::filesystem::path& path);        // parse from disk file
};



#endif /* LEVEL_H_ */
