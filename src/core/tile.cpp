/*
 * tile.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of Tiles.
 */
 
#include "core/tile.h"

// constructors
Tile::Tile(int idParam, std::vector<CellOffset> cellsParam) :
	id(idParam), cells(std::move(cellsParam), isPlaced(false), position({0,0})) {}

Tile::Tile(int idParam, std::vector<CellOffset> cellsParam, bool isPlacedParam, Pos positionParam) :
	id(idParam), cells(std::move(cellsParam), isPlaced(isPlacedParam), position(positionParam)) {}

// setters
void Tile::setPosition() {
    position = {0, 0};
    isPlaced = false;
}

void Tile::setPosition(Pos positionParam) {
    position = positionParam;
    isPlaced = true;
}

// other
void Tile::rotate90() {
    for (auto& cell : cells) {
        int oldDr = cell.dr;
        int oldDc = cell.dc;

        // (dr, dc) → (-dc, dr)
        cell.dr = -oldDc;
        cell.dc = oldDr;
    }
}

json Tile::toJson() const {
    json j;
    j["id"] = id;
    j["isPlaced"] = isPlaced;

    j["position"] = {
        {"row", position.row},
        {"col", position.col}
    };

    json cellsJson = json::array();
    for (const auto& cell : cells) {
        cellsJson.push_back({
            {"dr", cell.dr},
            {"dc", cell.dc}
        });
    }

    j["cells"] = cellsJson;

    return j;
}

Tile Tile::fromJson(const json& j) {
    int id = j.at("id").get<int>();
    bool isPlaced = j.at("isPlaced").get<bool>();

    Pos pos;
    pos.row = j.at("position").at("row").get<int>();
    pos.col = j.at("position").at("col").get<int>();

    std::vector<CellOffset> cells;
    for (const auto& c : j.at("cells")) {
        CellOffset off;
        off.dr = c.at("dr").get<int>();
        off.dc = c.at("dc").get<int>();
        cells.push_back(off);
    }

    return Tile(id, cells, isPlaced, pos);
}
