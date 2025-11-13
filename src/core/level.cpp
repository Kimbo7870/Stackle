/*
 * Stuff file does:
 * Functions that from JSON file or string then pulls out following fields:
 *     name  : string (e.g., "level_01")
 *     rows  : int
 *     cols  : int
 *     boardMask : shape of the board. Two supported formats:
 *         A) Array of strings: ["...", "..#", ".##"]
 *            where '.' = playable (1) and '#' = void (0)
 *         B) Array of arrays of 0/1: [[1,1,1],[1,1,0],[1,0,0]]
 *     pieces: array of piece definitions:
 *         { "id": 1, "cells": [[0,0],[0,1],[0,2]], "count": 1 }
 */

#include "core/level.h"
#include "third_party/nlohmann/json.hpp" // JSON library
#include <fstream> // help read files
#include <stdexcept> // for errors

using nlohmann::json; // json library thing

/*
 * Helper function: parseBoardMaskStrLines
 * ---------------------------------------
 * Input:
 *   - lines: a JSON array where each element is a string like "..." or "..#"
 *   - rows, cols: the expected board dimensions from the JSON
 *
 * Output:
 *   a flat std::vector<uint8_t> of length rows*cols where each entry is 1 (playable) or 0 (void).
 */
static std::vector<std::uint8_t> parseBoardMaskStrLines(const json& lines, int rows, int cols) {
    if (!lines.is_array()) throw std::runtime_error("boardMask must be an array of strings"); // check dtype
    if ((int)lines.size() != rows) throw std::runtime_error("boardMask lines != rows"); // check dimensions

    std::vector<std::uint8_t> mask;
    
    mask.reserve(rows * cols); // reserve capacity at start

    for (int r = 0; r < rows; ++r) { // for each row
        if (!lines[r].is_string()) throw std::runtime_error("boardMask line must be string"); // check type
        const std::string line = lines[r].get<std::string>();   // convert JSON -> std::string

        if ((int)line.size() != cols) throw std::runtime_error("boardMask col count mismatch"); // check dimensions

        // convert each character to 1 (playable) or 0 (void)
        for (int c = 0; c < cols; ++c) {
            char ch = line[c];
            // '.' means playable (1)
            // '#' (or any non-dot) means void (0)
            mask.push_back(ch == '.' ? 1u : 0u);
        }
    }
    return mask; // return the filled and flat vector
}

/*
 * LevelLoader::fromJsonString
 * ---------------------------
 * Stuff it do:
 *   Take a JSON text in memory (std::string_view jsonText), 
 *   parse it into a json object, 
 *   and then fills LevelData with required fields.
 */
LevelData LevelLoader::fromJsonString(std::string_view jsonText) {
    json j = json::parse(jsonText); // parse into JSON

    LevelData L;  // the output bag of values

    // Read simple fields
    L.name = j.value("name", std::string{}); // optional: if missing, use empty string
    L.rows = j.at("rows").get<int>(); // note: '.at' throws if missing/not an int
    L.cols = j.at("cols").get<int>();

    // Handle boardMask in two possible formats:
    //   A) ["...", "..#", ".##"] (array of strings)
    //   B) [[1,1,1],[1,1,0],[1,0,0]] (array of arrays of ints)
    if (j.contains("boardMask") && j["boardMask"].is_array() && j["boardMask"].size() > 0 && j["boardMask"][0].is_string()) {

        // lines-of-text form like ["...", "..#", ".##"]
        L.boardMask = parseBoardMaskStrLines(j["boardMask"], L.rows, L.cols);

    } else if (j.contains("boardMask") && j["boardMask"].is_array() && j["boardMask"].size() == (size_t)L.rows) {

        // numeric matrix form: [[1,1,1], [1,1,0], [1,0,0]]
        const auto& arr = j["boardMask"];          // reference to outer array
        L.boardMask.reserve(L.rows * L.cols);      // allocate once

        // Validate each row, each column
        for (int r = 0; r < L.rows; ++r) {
            const auto& row = arr[r];
            if (!row.is_array() || (int)row.size() != L.cols)
                throw std::runtime_error("boardMask row size mismatch");

            for (int c = 0; c < L.cols; ++c) {
                // Any non-zero becomes 1, zero stays 0 (normalize to 0/1)
                L.boardMask.push_back(row[c].get<int>() ? 1u : 0u);
            }
        }

    } else {
        // Neither format detected -> error out with a clear message
        throw std::runtime_error("boardMask missing/invalid");
    }

    // Parse pieces array into L.pieces
    // We expect: pieces: [ {id, cells:[[dr,dc],...], count}, ... ]
    L.pieces.clear();
    for (const auto& p : j.at("pieces")) {
        PieceDef def; // temporary piece definition

        def.id = p.at("id").get<Tile::Id>(); // piece id (integer)

        def.count = p.value("count", 1); // count is optional; default = 1

        // cells is required: array of [dr, dc] pairs
        for (const auto& cell : p.at("cells")) {
            if (!cell.is_array() || cell.size() != 2) // Validate each cell is a 2-element array (dr, dc)
                throw std::runtime_error("piece cell must be [dr,dc]");

            CellOffset off{ cell[0].get<int>(), cell[1].get<int>() }; // Extract the two ints
            def.cells.push_back(off);
        }
        L.pieces.push_back(std::move(def));  // Move the filled def into L.pieces
    }
    return L;
}

/*
 * LevelLoader::fromFile
 * ---------------------
 * Purpose:
 *   Load a JSON file from disk, read all bytes into a std::string, then call fromJsonString()
 */
LevelData LevelLoader::fromFile(const std::filesystem::path& path) {
    std::ifstream f(path); // try to open the file
    if (!f) throw std::runtime_error("Cannot open level file: " + path.string()); // if opening fails, throw with path msg

    // Read whole file into a single std::string named 'text'
    std::string text((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());

    // Reuse the main parser
    return fromJsonString(text);
}
