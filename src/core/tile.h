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
#include "core/types.h"

class Tile {
public:
    // constructors
    Tile(int id, std::vector<CellOffset> cells);
    Tile(int id, std::vector<CellOffset> cells, bool isPlaced, Pos position);

    // deconstructors
    ~Tile() = default;

    // getters
    int getId() const { return id; };
    std::vector<CellOffset>& getCells() const { return cells; };
    bool getIsPlaced() const { return isPlaced; };
    Pos getPosition() const { return position; };

    // setters
    void setPosition(); // set position to 0,0
    void setPosition(Pos position);

private:
    int id;
    std::vector<CellOffset> cells;
    bool isPlaced;
    Pos position;
};
