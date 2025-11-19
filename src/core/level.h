/*
 * level.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent levels states with board state, pieces, and progression tracking.
 *         -  loading from files and tracks best times and high scores
 */

#pragma once
#include <vector>
#include "core/tile.h"
#include "core/board.h"

class Level {
public:
    // constructors
    Level();
    Level(int id, Board board, std::vector<Tile> pieces);

    // deconstructors
    ~Level() = default;

    // getters
    int getId() const { return id; };
    const Board& getBoard() const { return board; }
    const std::vector<Tile>& getPieces() const { return pieces; }
    std::vector<Tile>& getPiecesMutable() { return pieces; }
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
