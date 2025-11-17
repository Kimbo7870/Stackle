// /*
//  * board.h
//  *
//  *  Created on: Oct 20, 2025
//  *      Author: jyeun
//  *
//  *      Board logic
//  */

// /*
//  * board.h
//  *      -------------------
//  *      - The "Board" is the live grid the player is filling with pieces.
//  *      - It knows:
//  *          (1) the board dimensions (rows, cols)
//  *          (2) which cells are playable vs void (mask, from LevelData.boardMask)
//  *          (3) what is currently on each cell (grid: -1 means empty, >=0 means a piece id)
//  *      - It can answer questions like:
//  *          - "Is this position in bounds?"
//  *          - "Is this cell playable?"
//  *          - "Is this placement valid for this piece at this anchor with rotation?"
//  *      - It can also modify the grid:
//  *          - place()   -> stamp an id onto cells
//  *          - remove()  -> clear those cells back to empty
//  *          - clearBoard() -> wipe everything to empty
//  *
//  *
//  *      Rotation convention:
//  *      --------------------
//  *      - rotation is an int in {0,1,2,3}
//  *          0 -> 0 degrees
//  *          1 -> 90 degrees
//  *          2 -> 180 degrees
//  *          3 -> 270 degrees
//  *      - Rotation is applied to each CellOffset (dr, dc) around the anchor (0,0):
//  *          rot90(dr, dc) = (-dc, dr)
//  *          rot180(dr, dc) = (-dr, -dc)
//  *          rot270(dr, dc) = ( dc, -dr)
//  *
//  *      How game uses board.h:
//  *      ----------------------
//  *      - GameState constructs a Board from a LevelData once at start of the level:
//  *            LevelData L = LevelLoader::fromFile("levels/exampleLevel.json");
//  *            Board board(L);
//  *      - Then it queries/updates the Board as the player moves/places/removes pieces.
//  */

// #pragma once
// #include <vector>
// #include <cstdint>

// // These give us the small helper structs and types we need.
// // Pos      = { int r; int c; }           -> a grid coordinate
// // CellOffset = { int dr; int dc; }       -> offset from anchor
// #include "core/types.h"
// #include "core/tile.h"
// #include "core/level.h" // For LevelData constructor

// class Board {
// public:
//     /*
//      * Constructors
//      * ------------
//      * Board(int rows, int cols):
//      *   - Create a blank board with all cells marked playable (mask=1 everywhere).
//      *   - grid starts empty (-1) everywhere. note: grid contains piece id if a piece exists there
//      *
//      * Board(const LevelData& level):
//      *   - Build a board from a parsed level:
//      *       m_rows = level.rows
//      *       m_cols = level.cols
//      *       mask   = level.boardMask (size must be rows*cols; 1=playable, 0=void)
//      *       grid   = rows*cols of -1 (empty)
//      */
//     Board(int rows, int cols);
//     Board(const LevelData& level);

//     int rows() const { return m_rows; }
//     int cols() const { return m_cols; }

//     /*
//      * Basic cell queries
//      * ------------------
//      * inBounds(p):   true if p.r and p.c are inside [0..rows) x [0..cols)
//      * isPlayable(p): true if cell is inside AND mask[index(p)] == 1
//      * isEmpty(p):    true if cell is inside AND grid[index(p)] == -1
//      */
//     bool inBounds(Pos p) const { return p.r >= 0 && p.r < m_rows && p.c >= 0 && p.c < m_cols; }
//     bool isPlayable(Pos p) const;
//     bool isEmpty(Pos p) const;

//     /*
//      * Placement API
//      * -------------
//      * canPlace(t, anchor, rotation):
//      *   - For every cell in t.getCells(), rotate its offset by 'rotation', add to anchor to get absolute position p.
//      *   - Return false if any p is out of bounds, not playable, or not empty.
//      *   - Return true otherwise (fully valid placement).
//      *
//      * place(t, anchor, rotation, marker):
//      *   - First validates like canPlace; if invalid, throws std::runtime_error.
//      *   - If valid, writes 'marker' (usually t.getId()) into each target grid cell.
//      *
//      * remove(t, anchor, rotation):
//      *   - Clears the cells corresponding to that (t, anchor, rotation) back to -1
//      *     (only if they’re in bounds; out-of-bounds offsets are ignored here).
//      */
//     bool canPlace(const Tile& t, Pos anchor, int rotation) const;
//     void place(const Tile& t, Pos anchor, int rotation, Tile::Id marker);
//     void remove(const Tile& t, Pos anchor, int rotation);

//     /*
//      * Read a single cell’s current value.
//      * -1 means empty. Any non-negative value is the piece id stamped there.
//      * (Precondition: p must be in bounds or this will index out of range.)
//      */
//     int cell(Pos p) const noexcept { return grid[index(p)]; }

//     /*
//      * isSolved():
//      *   - Return true if every playable cell (mask==1) is currently filled (grid != -1).
//      *   - Void cells (mask==0) are ignored for solve status.
//      */
//     bool isSolved() const;

//     /*
//      * clearBoard():
//      *   - Set every grid cell to -1 (empty).
//      *   - Mask is untouched (still defines playable vs void).
//      */
//     void clearBoard();

// private:
//     /*
//      * Internal storage
//      * ----------------
//      * m_rows, m_cols : dimensions
//      * mask : rows*cols vector, 1 = playable, 0 = void
//      * grid : rows*cols vector, -1 = empty, >=0 = piece id stamped by place()
//      */
//     int m_rows = 0, m_cols = 0;
//     std::vector<std::uint8_t> mask;
//     std::vector<int> grid;

//     /*
//      * index(p):
//      *   - Convert (r,c) into a single index into our 1D vectors using r*cols + c.
//      *   - Assumes p is in bounds.
//      */
//     int index(Pos p) const { return p.r * m_cols + p.c; }

//     /*
//      * rot(v, rotation):
//      *   - Return v rotated by 0/90/180/270 degrees around (0,0).
//      *   - Helper for canPlace/place/remove; we keep it private since
//      *     it’s just a utility.
//      */
//     static CellOffset rot(CellOffset v, int rotation);
// };
