// /*
//  * board.cpp — live grid logic for Stackle
//  *
//  * Mental model:
//  * -------------
//  * - The Board represents the current state of the playfield.
//  * - We store two parallel 1D arrays (vectors), each of size rows * cols:
//  *      mask[r*cols + c] : 1 = playable cell, 0 = void (holes you can't fill)
//  *      grid[r*cols + c] : -1 = empty, otherwise >=0 = id of the piece stamped there
//  *
//  * - Placement workflow:
//  *      canPlace(tile, anchor, rotation)  -> check if all covered cells are in-bounds, playable, and empty
//  *      place(tile, anchor, rotation, id) -> write id into those cells (throws if invalid)
//  *      remove(tile, anchor, rotation)    -> set those cells back to -1
//  *
//  * - Rotation is applied to each CellOffset (dr, dc) around (0,0):
//  *      rot0  : ( dr,  dc)
//  *      rot90 : (-dc,  dr)
//  *      rot180: (-dr, -dc)
//  *      rot270: ( dc, -dr)
//  */

// #include "core/board.h"
// #include <stdexcept>
// #include <algorithm> // for std::fill

// // mask is if playable or not, grid is the id of piece and no piece means -1
// Board::Board(int rows, int cols) :
// 	m_rows(rows), m_cols(cols), mask(rows*cols, 1u), grid(rows*cols, -1) {}

// // Constructor: copy dimension/mask of level, init grid, and check mask size
// Board::Board(const LevelData& level) :
// 	m_rows(level.rows), m_cols(level.cols), mask(level.boardMask), grid(level.rows*level.cols, -1) {
//     if ((int)mask.size() != m_rows * m_cols)
//         throw std::runtime_error("Level mask size mismatch");
// }

// // isPlayable(p): if p is out of bounds or mask is not 1, return false, if mask is 1 (playable), return true
// bool Board::isPlayable(Pos p) const {
//     if (!inBounds(p)) return false;
//     return mask[index(p)] == 1u;
// }

// // isEmpty(p): if p is out of bounds or mask is not -1, return false, if grid is -1 (no tile taking up space)
// bool Board::isEmpty(Pos p) const {
//     if (!inBounds(p)) return false;
//     return grid[index(p)] == -1;
// }

// // rot(v, rotation): Rotation helper used by canPlace/place/remove
// CellOffset Board::rot(CellOffset v, int rotation) {
//     int r = ((rotation % 4) + 4) % 4;  // normalized into {0,1,2,3}
//     switch (r) {
//         case 0: return v;                // 0°
//         case 1: return { -v.dc,  v.dr }; // 90°
//         case 2: return { -v.dr, -v.dc }; // 180°
//         case 3: return {  v.dc, -v.dr }; // 270°
//     }
//     return v; // Should be unreachable
// }

// // canPlace(t, anchor, rotation):
// // Tile t holds id and shape
// // Pos anchor holds one row and one col value
// // rotation is 0, 1, 2, 3 depending on degree
// // function checks for each tile position, converts each position to rotated position, and checks if valid
// bool Board::canPlace(const Tile& t, Pos anchor, int rotation) const {
//     for (auto off : t.getCells()) {
//         auto roff = rot(off, rotation);
//         Pos p{ anchor.r + roff.dr, anchor.c + roff.dc };
//         if (!inBounds(p) || !isPlayable(p) || !isEmpty(p)) return false;
//     }
//     return true;
// }

// // writes piece onto the board
// void Board::place(const Tile& t, Pos anchor, int rotation, Tile::Id marker) {
// 	// First, check if all cells are valid.
//     for (auto off : t.getCells()) {
//         auto roff = rot(off, rotation);
//         Pos p{ anchor.r + roff.dr, anchor.c + roff.dc };
//         if (!inBounds(p) || !isPlayable(p) || !isEmpty(p)) {
//             throw std::runtime_error("place(): invalid placement");
//         }
//     }
// 	// If check passes, stamp the tile.
//     for (auto off : t.getCells()) {
//         auto roff = rot(off, rotation);
//         Pos p{ anchor.r + roff.dr, anchor.c + roff.dc };
//         grid[index(p)] = marker;
//     }
// }

// // remove(t, anchor, rotation):
// // for a tile, by default it is rotation of degree 0, so we calculate the current rotated degree to get current tile coords then for those coords, remove the tile from grid
// // we don't update 'mask' because mask's role is to have the initial board data, grid holds tile on top of board data
// void Board::remove(const Tile& t, Pos anchor, int rotation) {
//     for (auto off : t.getCells()) {
//         auto roff = rot(off, rotation);
//         Pos p{ anchor.r + roff.dr, anchor.c + roff.dc };
//         if (inBounds(p)) grid[index(p)] = -1;
//     }
// }

// // isSolved(): if every playable cell (mask==1) is non-empty (grid != -1), because board is full
// bool Board::isSolved() const {
//     for (int i = 0; i < m_rows * m_cols; ++i) {
//         if (mask[i] == 1u && grid[i] == -1) return false;
//     }
//     return true;
// }

// // clearBoard():
// // Reset just the grid (current pieces) to empty (-1).
// // Does not touch the mask
// void Board::clearBoard() {
//     std::fill(grid.begin(), grid.end(), -1);
// }
