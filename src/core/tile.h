/*
 * tile.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      Class to represent tiles. Basicaly an id as well as a set of coordinates.
 */

#pragma once
#include <vector>
#include "core/types.h"   // brings in CellOffset { int dr; int dc; }

class Tile {
public:
    using Id = int;

    // constructor
    Tile(Id id, std::vector<CellOffset> cells);

    // getters (const so they work with const Tile&)
    int getId() const;
    const std::vector<CellOffset>& getCells() const;

    // optional: rotate the internal shape 90° clockwise (not required by Board)
    // NOTE: we do NOT "normalize to top-left" here; we keep offsets as-is.
    void rotate();

private:
    Id id;
    std::vector<CellOffset> cells;
};