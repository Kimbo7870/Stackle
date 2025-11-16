/*
 * tile.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of Tiles.
 */
 
#include "core/tile.h"
#include <utility> // for std::move

Tile::Tile(Id idParam, std::vector<CellOffset> cellsParam) :
	id(idParam), cells(std::move(cellsParam), isPlaced(false), position({0,0})) {}

Tile::Tile(Id idParam, std::vector<CellOffset> cellsParam, bool isPlacedParam, Pos positionParam) :
	id(idParam), cells(std::move(cellsParam), isPlaced(isPlacedParam), position(positionParam)) {}

int Tile::getId() const {
    return id;
}

const std::vector<CellOffset>& Tile::getCells() const {
    return cells;
}

int Tile::getIsPlaced() const {
    return isPlaced;
}

int Tile::getPosition() const {
    return position;
}

void Tile::setPosition() {
    position = {0, 0};
    isPlaced = false;
}

void Tile::setPosition(Pos positionParam) {
    position = positionParam;
    isPlaced = true;
}
