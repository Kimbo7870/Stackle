/*
 * tile.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent tiles. Basicaly an id as well as a set of coordinates.
 */

#pragma once
#include <vector>
#include "core/types.h"   // brings in CellOffset { int dr; int dc; }

class Tile {
public:
    using Id = int;

    Tile(Id id, std::vector<CellOffset> cells);
    Tile(Id id, std::vector<CellOffset> cells, bool isPlaced, Pos position);

    // getters (const so they work with const Tile&)
    int getId() const;
    const std::vector<CellOffset>& getCells() const;
    bool getIsPlaced() const;
    Pos getPosition() const;

    //setters
    void setPosition();
    void setPosition(Pos position);

private:
    Id id;
    std::vector<CellOffset> cells;
    bool isPlaced;
    Pos position;
};
