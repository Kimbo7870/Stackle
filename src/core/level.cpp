// /*
//  * Stuff file does:
//  * Functions that from JSON file or string then pulls out following fields:
//  *     name  : string (e.g., "level_01")
//  *     rows  : int
//  *     cols  : int
//  *     boardMask : shape of the board. Two supported formats:
//  *         A) Array of strings: ["...", "..#", ".##"]
//  *            where '.' = playable (1) and '#' = void (0)
//  *         B) Array of arrays of 0/1: [[1,1,1],[1,1,0],[1,0,0]]
//  *     pieces: array of piece definitions:
//  *         { "id": 1, "cells": [[0,0],[0,1],[0,2]], "count": 1 }
//  */

// #include "core/level.h"
// #include "third_party/nlohmann/json.hpp"
// #include <fstream>
// #include <stdexcept>
// #include <string>

// using nlohmann::json;

// /*
//  * Helper function: parseBoardMaskStrLines
//  * ---------------------------------------
//  * Input:
//  *   - lines: a JSON array where each element is a string like "..." or "..#"
//  *   - rows, cols: the expected board dimensions from the JSON
//  *
//  * Output:
//  *   a flat std::vector<uint8_t> of length rows*cols where each entry is 1 (playable) or 0 (void).
//  */
// static std::vector<std::uint8_t> parseBoardMaskStrLines(const json& lines, int rows, int cols) {
//     if (!lines.is_array())
// 		throw std::runtime_error("boardMask must be an array of strings");
//     if ((int)lines.size() != rows)
// 		throw std::runtime_error("boardMask lines != rows");

//     std::vector<std::uint8_t> mask;
    
//     mask.reserve(rows * cols);

//     for (int r = 0; r < rows; ++r) {
//         if (!lines[r].is_string()) throw std::runtime_error("boardMask line must be string");
//         const std::string line = lines[r].get<std::string>();

//         if ((int)line.size() != cols)
// 			throw std::runtime_error("boardMask col count mismatch");

//         // convert each character to 1 (playable) or 0 (void)
//         for (int c = 0; c < cols; ++c) {
//             char ch = line[c];
//             // '.' means playable (1)
//             // '#' (or any non-dot) means void (0)
//             mask.push_back(ch == '.' ? 1u : 0u);
//         }
//     }
//     return mask; // return the filled and flat vector
// }

// LevelData LevelLoader::fromJsonString(std::string_view jsonText) {
//     json j;
//     try {
//         j = json::parse(jsonText);
//     } catch (json::parse_error& e) {
//         throw std::runtime_error(std::string("JSON parse error: ") + e.what());
//     }

//     LevelData L;

//     try {
//         L.name = j.value("name", std::string{});
//         L.rows = j.at("rows").get<int>();
//         L.cols = j.at("cols").get<int>();

//         // Handle boardMask
//         if (!j.contains("boardMask")) throw std::runtime_error("boardMask missing");
        
//         const auto& maskNode = j["boardMask"];
//         if (!maskNode.is_array() || maskNode.empty()) throw std::runtime_error("boardMask must be a non-empty array");

//         if (maskNode[0].is_string()) {
//             // Format A: Array of strings ["...", "..#", ".##"]
//             L.boardMask = parseBoardMaskStrLines(maskNode, L.rows, L.cols);

//         } else if (maskNode[0].is_array()) {
//             // Format B: Array of arrays of ints [[1,1,1], [1,1,0], [1,0,0]]
//             if ((int)maskNode.size() != L.rows) throw std::runtime_error("boardMask row count mismatch");
            
//             L.boardMask.reserve(L.rows * L.cols);
//             for (int r = 0; r < L.rows; ++r) {
//                 const auto& row = maskNode[r];
//                 if (!row.is_array() || (int)row.size() != L.cols)
//                     throw std::runtime_error("boardMask column count mismatch");

//                 for (int c = 0; c < L.cols; ++c) {
//                     L.boardMask.push_back(row[c].get<int>() ? 1u : 0u); // non-zero = 1, zero = 0
//                 }
//             }
//         } else {
//             throw std::runtime_error("boardMask has unknown format");
//         }

//         // Parse pieces array: [ {id, cells:[[dr,dc],...], count}, ... ]
//         L.pieces.clear();
//         for (const auto& p : j.at("pieces")) {
//             PieceDef def;
//             def.id = p.at("id").get<Tile::Id>();
//             def.count = p.value("count", 1); // count is optional; default = 1

//             for (const auto& cell : p.at("cells")) {
//                 if (!cell.is_array() || cell.size() != 2)
//                     throw std::runtime_error("piece cell must be [dr,dc]");

//                 def.cells.push_back({ cell[0].get<int>(), cell[1].get<int>() });
//             }
//             L.pieces.push_back(std::move(def));
//         }
//     } catch (std::exception& e) {
//         // Re-throw nlohmann::json exceptions as std::runtime_error for consistent error type
//         throw std::runtime_error(std::string("JSON data error: ") + e.what());
//     }
    
//     return L;
// }

// /*
//  * LevelLoader::fromFile
//  * ---------------------
//  * Purpose:
//  *   Load a JSON file from disk, read all bytes into a std::string, then call fromJsonString()
//  */
// LevelData LevelLoader::fromFile(const std::filesystem::path& path) {
//     std::ifstream f(path); // try to open the file
//     if (!f) throw std::runtime_error("Cannot open level file: " + path.string()); // if opening fails, throw with path msg

//     // Read whole file into a single std::string named 'text'
//     std::string text((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());

//     // Reuse the main parser
//     return fromJsonString(text);
// }
