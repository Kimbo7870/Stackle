#include "core/tile.h"

Tile::Tile(Id id_, std::vector<CellOffset> cells_)
    : id(id_), cells(std::move(cells_)) {}

int Tile::getId() const {
    return id;
}

const std::vector<CellOffset>& Tile::getCells() const {
    return cells;
}
