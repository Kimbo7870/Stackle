#include "core/tile.h"
#include <utility> // for std::move

Tile::Tile(Id idParam, std::vector<CellOffset> cellsParam) :
	id(idParam), cells(std::move(cellsParam), isPlaced(false), position({0,0})) {}

Tile::Tile(Id idParam, std::vector<CellOffset> cellsParam, bool isPlaced, Pos position) :
	id(idParam), cells(std::move(cellsParam), isPlaced(isPlaced), position(position)) {}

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
