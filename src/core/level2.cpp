/*
 * level.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of level states.
 */
 
#include "core/level2.h"

// constructors
Level::Level() : id(0), board(Board(0)), pieces({}) {}

Level::Level(int id, Board board, std::vector<Tile> pieces)
    : id(id), board(board), pieces(pieces) {}


// setters
bool Level::addTileToBoard(Tile tile) {
    Pos anchor = tile.getPosition();

    // 1. Validate placement (inside bounds and no collisions)
    for (const auto& offset : tile.getCells()) {
        int r = anchor.r + offset.dr;
        int c = anchor.c + offset.dc;

        // Check bounds
        if (r < 0 || r >= board.getRows() ||
            c < 0 || c >= board.getCols()) {
            return false; // out of board
        }

        // Check collision
        if (board.getValue({r, c}) != 0) {
            return false; // space already occupied
        }
    }

    // 2. Placement is valid → write tile id into board cells
    for (const auto& offset : tile.getCells()) {
        int r = anchor.r + offset.dr;
        int c = anchor.c + offset.dc;
        board.setValue({r, c}, tile.getId());
    }

    // 3. Mark tile as placed inside vector
    for (auto& t : pieces) {
        if (t.getId() == tile.getId()) {
            t.setPosition(anchor);
            return true;
        }
    }

    return true;
}

bool Level::removeTileFromBoard(Tile tile) {
    Pos anchor = tile.getPosition();
    bool removedSomething = false;

    // Set any matching tile-id cells back to 0
    for (const auto& offset : tile.getCells()) {
        int r = anchor.r + offset.dr;
        int c = anchor.c + offset.dc;

        // Bounds check
        if (r < 0 || r >= board.getRows() ||
            c < 0 || c >= board.getCols()) {
            continue;
        }

        // Clear if this tile occupies this cell
        if (board.getValue({r, c}) == tile.getId()) {
            board.setValue({r, c}, 0);
            removedSomething = true;
        }
    }

    // Reset stored tile data
    for (auto& t : pieces) {
        if (t.getId() == tile.getId()) {
            t.setPosition(); // resets to 0,0
            break;
        }
    }

    return removedSomething;
}

// other
bool Level::saveLevel() {
    try {
        json j;

        j["id"] = id;
        j["board"] = board.toJson();

        json piecesJson = json::array();
        for (const auto& t : pieces) {
            piecesJson.push_back(t.toJson());
        }

        j["pieces"] = piecesJson;

        std::ofstream file("src/levels/level_" + std::to_string(id) + ".json");
        if (!file.is_open())
            return false;

        file << j.dump(4);
        return true;
    }
    catch (...) {
        return false;
    }
}

Level Level::loadLevel(int id) {
    std::ifstream file("src/levels/level_" + std::to_string(id) + ".json");
    if (!file.is_open()) {
        throw std::runtime_error("Could not open level file");
    }

    json j;
    file >> j;

    int levelId = j.at("id").get<int>();

    // Deserialize board
    Board board = Board::fromJson(j.at("board"));

    // Deserialize tiles
    std::vector<Tile> pieces;
    for (const auto& tileJson : j.at("pieces")) {
        pieces.push_back(Tile::fromJson(tileJson));
    }

    return Level(levelId, board, pieces);
}
