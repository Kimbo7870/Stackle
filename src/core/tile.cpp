// #include "core/tile.h"

// Tile::Tile(Id id_, std::vector<CellOffset> cells_)
//     : id(id_), cells(std::move(cells_)) {}

// int Tile::getId() const {
//     return id;
// }

// const std::vector<CellOffset>& Tile::getCells() const {
//     return cells;
// }

// // 90° rotation in-place: (dr, dc) -> (-dc, dr)
// void Tile::rotate() {
//     for (auto& v : cells) {
//         CellOffset n{ -v.dc, v.dr };
//         v = n;
//     }
// }

#include "tile.h"

struct CellOffset {
	int x;
	int y;
};

Tile::Tile(Id id, std::vector<CellOffset> cells)
	: id(id), cells(std::move(cells)) {
}

int Tile::getId() {
	return id;
}

std::vector<CellOffset> Tile::getCells() {
	return cells;
}

void Tile::rotate() {

	// (x, y) -> (y, -x)
	for (auto& cell : cells) {
		int oldX = cell.x;
		cell.x = cell.y;
		cell.y = -oldX;
	}

	// Normalize (put 0,0 in the top left)
	int minX = cells[0].x;
	int minY = cells[0].y;
	for (const auto& c : cells) {
		if (c.x < minX) minX = c.x;
		if (c.y < minY) minY = c.y;
	}
	for (auto& c : cells) {
		c.x -= minX;
		c.y -= minY;
	}
}