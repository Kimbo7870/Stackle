/*
 * level.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent levels states.
 */

#pragma once
#include <vector>
#include "core/types.h"
#include "core/tile.h"
#include "core/board.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Level {
public:
    // constructors
    Level();
    Level(int id, Board board, std::vector<Tile> pieces);

    // deconstructors
    ~Level() = default;

    // getters
    int getId() const { return id; };
    Board getBoard() const { return board; }
    std::vector<Tile> getPieces() const { return pieces; }
    double getBestTime() const { return bestTime; }
    int getHighScore() const { return highScore; }

    // setters
    void setBestTime(double time);
    void setHighScore(int score);
    bool addTileToBoard(int tileId, Pos position);
    bool removeTileFromBoard(int tileId);

    // other
    bool hasTile(int tileId) const;
    Tile* getTile(int tileId);
    bool saveLevel();
    static Level loadLevel(int id);

private:
    int id;
    Board board;
    std::vector<Tile> pieces;
    double bestTime = 0.0;
    int highScore = 0;
};
