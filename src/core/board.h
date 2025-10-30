/*
 * board.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      Board logic
 */

#ifndef SRC_CORE_BOARD_H_
#define SRC_CORE_BOARD_H_
#include "core/tile.h"
#include "core/level.h"
#include <vector>
#include <filesystem>
#include <iosfwd>

class Board {
public:
	// Constructors
	Board(int rows, int cols);
	Board(const LevelData& level); // board from a parsed level

	// Getters
	int rows() const;
	int cols() const;

	// Bounds checker
	bool inBounds(BoardCoords p) const; // inside grid?
	bool isPlayable(BoardCoords p) const; // can place in this grid??
	bool isEmpty(BoardCoords p) const; // is this cell empty?

	//anchor is the cell in the grid that lines up with the [0,0] cell of the tile
	bool canPlace(const Tile& t, BoardCoords anchor) const;  // collision + mask checks
    void place(const Tile& t, BoardCoords anchor); // stamp id into grid
    void remove(const Tile& t, BoardCoords anchor); // clear those cells

    int cell(BoardCoords p) const noexcept; // Read a cell: -1 for empty, otherwise the piece id that was stamped there.
	
	bool isSolved();

	void clearBoard();


private:
	int m_rows;
	int m_cols;
	std::vector<std::uint8_t> mask;
	std::vector<int> grid;
	std::vector<Tile> tiles;

	//what is this?
    int index(BoardCoords p);

};



#endif /* SRC_CORE_BOARD_H_ */
