/*
 * board.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent the board state with rows, columns, and cell occupancy.
 *          - handles tile placement validation and removal
 */

#pragma once
#include <vector>
#include <nlohmann/json.hpp>
#include "core/types.h"
#include "core/tile.h"

using json = nlohmann::json;

class Board {
public:
    // constructors
    Board(int id, int rows = 0, int cols = 0);

    // deconstructors
    ~Board() = default;

    // getters
    int getId() const { return id; };
    int getRows() const { return rows; };
    int getCols() const { return cols; };
    int getValue(Pos position) const;

	/*
     * Basic cell queries
     * ------------------
     * inBounds(p):   true if p.r and p.c are inside [0..rows) x [0..cols)
     * isPlayable(p): true if cell is inside AND mask[index(p)] == 1
     * isEmpty(p):    true if cell is inside AND grid[index(p)] == -1
     */
    bool inBounds(Pos p) const { return p.r >= 0 && p.r < rows && p.c >= 0 && p.c < cols; }
    bool isPlayable(Pos p) const;
    bool isEmpty(Pos p) const;

    /*
     * Placement API
     * -------------
     * canPlace(t, anchor, rotation):
     *   - For every cell in t.getCells(), rotate its offset by 'rotation', add to anchor to get absolute position p.
     *   - Return false if any p is out of bounds, not playable, or not empty.
     *   - Return true otherwise (fully valid placement).
     *
     * place(t, anchor, rotation, marker):
     *   - First validates like canPlace; if invalid, throws std::runtime_error.
     *   - If valid, writes 'marker' (usually t.getId()) into each target grid cell.
     *
     * remove(t, anchor, rotation):
     *   - Clears the cells corresponding to that (t, anchor, rotation) back to -1
     *     (only if they’re in bounds; out-of-bounds offsets are ignored here).
     */
    bool canPlace(const Tile& t, Pos anchor, int rotation) const;
    void place(const Tile& t, Pos anchor, int rotation, int tileId);
    void remove(const Tile& t, Pos anchor, int rotation);

    // setters
	void setValue(Pos position, int value);
	void clearBoard();

    // other
    bool isEmpty() const;
    bool isComplete() const;
    json toJson() const;
    static Board fromJson(const json& j);

private:
    int id;
    int rows;
    int cols;
    std::vector<std::vector<int>> board;
    static CellOffset rot(CellOffset v, int rotation);
};
