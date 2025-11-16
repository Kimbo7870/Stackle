/*
 * level.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent levels.
 */

#pragma once
#include <vector>
#include "core/types.h"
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
    Board getBoard() const { return board; }
    std::vector<Tile> getPieces() const { return pieces; }

    // setters
    void addTileToBoard(Tile tile);
    void removeTileFromBoard(int tileId);
    void saveLevel();

private:
    int id;
    Board board;
    std::vector<Tile> pieces;
};
