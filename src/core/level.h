// /*
//  * level.h
//  *
//  *  Created on: Nov 16, 2025
//  *      Author: jeremy
//  *
//  *      Class to represent levels.
//  */

// // #pragma once
// // #include <vector>
// // #include "core/types.h"   // brings in CellOffset { int dr; int dc; }

// // class Level {
// // public:
// //     using Id = int;

// //     Tile(Id id, std::vector<CellOffset> cells);
// //     Tile(Id id, std::vector<CellOffset> cells, bool isPlaced, Pos position);

// //     // getters (const so they work with const Tile&)
// //     int getId() const;
// //     const std::vector<CellOffset>& getCells() const;
// //     bool getIsPlaced() const;
// //     Pos getPosition() const;

// //     //setters
// //     void setPosition();
// //     void setPosition(Pos position);

// // private:
// //     Id id;
// //     std::vector<Tile> tiles;
// //     std::
// // };




// // Important things
// // 1) LevelData: plain struct with all level information the game needs (dimensions, playable cells, set of available pieces in level)
// // 2) LevelLoader: two static functions to create a LevelData from a JSON file on disk or JSON string in memory

// // How game uses level.h:
// //   GameState loads the level once at the beginning: LevelData L = LevelLoader::fromFile("levels/exampleLevel.json");
// //   Then it constructs a Board with that data, and the Board handles the live/interactive part (placing tiles, checking solved, etc.).

// #pragma once

// #include <cstdint>        // for std::uint8_t
// #include <filesystem>     // for std::filesystem::path
// #include <string>         // for std::string
// #include <string_view>    // for std::string_view (non-owning string)
// #include <vector>         // for std::vector

// #include "core/types.h"   // Pos, CellOffset
// #include "core/tile.h"    // Tile::Id (an integer type for piece IDs)


// // PieceDef - the struct for a type of piece that exists
// struct PieceDef {
//     Tile::Id id;                    // pieces.id in JSON (seems to be an int)
//     std::vector<CellOffset> cells;  // shape represented by list (starting from {0,0})
//     int count{1};                   // count of the piece
// };


// // LevelData - information about a level that gets passed thru the program
// struct LevelData {
//     std::string name; // name, example "level_01"
//     int rows{0}; // how many rows there are on the board
//     int cols{0}; // how many cols there are on the board

//     // size of board is rows * cols
//     // r is index variable for rows and c is index variable for cols
//     // boardMask[r*cols + c] == 1 -> playable cell (valid spot where piece could go)
//     // boardMask[r*cols + c] == 0 -> void cell (space can't be played on)
//     // with all this, boardMask is the flattened board represented as a vector/list
//     std::vector<std::uint8_t> boardMask;

//     std::vector<PieceDef> pieces; // the list of pieces available at the start of each level
// };


// // LevelLoader - function to build LevelData struct from JSON string or a JSON file
// struct LevelLoader {
//     // Parse a JSON document from an in-memory string (e.g., for tests).
//     static LevelData fromJsonString(std::string_view jsonText);

//     // Parse a JSON document from a file
//     static LevelData fromFile(const std::filesystem::path& path);
// };
