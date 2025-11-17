/*
 * tile.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent tiles. Basicaly an id as well as a set of coordinates.
 */

#pragma once
#include "core/types.h"
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class Tile {
public:
    // constructors
    Tile(int id, std::vector<CellOffset> cells);
    Tile(int id, std::vector<CellOffset> cells, bool isPlaced, Pos position);

    // deconstructors
    ~Tile() = default;

    // getters
    int getId() const { return id; };
    const std::vector<CellOffset>& getCells() const { return cells; };
    bool getIsPlaced() const { return isPlaced; };
    Pos getPosition() const { return position; };

    // setters
    void setPosition(); // set position to 0,0
    void setPosition(Pos position);

    // rotate
    void rotate90CW();
    void rotate90CCW();
    void mirrorHorizontal();
    void mirrorVertical();

    // other
    void normalize();
    nlohmann::json toJson() const;
    static Tile fromJson(const nlohmann::json& j);

private:
    int id;
    std::vector<CellOffset> cells;
    bool isPlaced;
    Pos position;
};
