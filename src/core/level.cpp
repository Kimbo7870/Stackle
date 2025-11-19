/*
 * level.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of level management and loading.
 */
 
#include <fstream>
#include "core/level.h"

// constructors
Level::Level() : id(0), board(Board(0)), pieces({}) {}

Level::Level(int id, Board board, std::vector<Tile> pieces)
    : id(id), board(board), pieces(pieces) {}


// setters
void Level::setBestTime(double time) { 
    if (bestTime == 0.0 || time < bestTime) 
        bestTime = time; 
}

void Level::setHighScore(int score) {
    if (score > highScore)
        highScore = score;
}

bool Level::addTileToBoard(int tileId, Pos position) {
    // 1. Verify tile exists
    Tile* tile = getTile(tileId);
    if (!tile)
        return false;

    // 2. Validate placement
    for (const auto& offset : tile->getCells()) {
        int r = position.r + offset.dr;
        int c = position.c + offset.dc;

        // Bounds check
        if (r < 0 || r >= board.getRows() ||
            c < 0 || c >= board.getCols()) {
            return false;
        }

        // Collision check
        if (board.getValue({r, c}) != 0) {
            return false;
        }
    }

    // 3. Apply placement
    for (const auto& offset : tile->getCells()) {
        int r = position.r + offset.dr;
        int c = position.c + offset.dc;
        board.setValue({r, c}, tileId);
    }

    // 4. Update tile state
    tile->setPosition(position);

    return true;
}

bool Level::removeTileFromBoard(int tileId) {
    // 1. Verify tile exists
    Tile* tile = getTile(tileId);
    if (!tile)
        return false;

    Pos anchor = tile->getPosition();
    bool cleared = false;

    // 2. Clear cells occupied by this tile
    for (const auto& offset : tile->getCells()) {
        int r = anchor.r + offset.dr;
        int c = anchor.c + offset.dc;

        if (r < 0 || r >= board.getRows() ||
            c < 0 || c >= board.getCols()) {
            continue;
        }

        if (board.getValue({r, c}) == tileId) {
            board.setValue({r, c}, 0);
            cleared = true;
        }
    }

    // 3. Reset tile state
    tile->setPosition(); // reset to (0,0)

    return cleared;
}

// other
bool Level::hasTile(int tileId) const {
    for (const auto& t : pieces) {
        if (t.getId() == tileId)
            return true;
    }
    return false;
}

Tile* Level::getTile(int tileId) {
    for (auto& t : pieces)
        if (t.getId() == tileId)
            return &t;
    return nullptr;
}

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
        j["bestTime"] = bestTime;
        j["highScore"] = highScore;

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
    Level lvl(id, board, pieces);

    // Load best time and high score
    if (j.contains("bestTime")) lvl.bestTime = j["bestTime"];
    if (j.contains("highScore")) lvl.highScore = j["highScore"];

    return lvl;
}
