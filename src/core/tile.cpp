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

#include "core/tile.h"

Tile::Tile(Id id_, std::vector<CellOffset> cells_)
    : id(id_), cells(std::move(cells_)) {}

int Tile::getId() const {
    return id;
}

const std::vector<CellOffset>& Tile::getCells() const {
    return cells;
}

// 90° clockwise in-place: (dr, dc) -> (-dc, dr)
// (Purely optional utility; Board does rotation itself when placing.)
void Tile::rotate() {
    for (auto& v : cells) {
        CellOffset n{ -v.dc, v.dr };
        v = n;
    }
}