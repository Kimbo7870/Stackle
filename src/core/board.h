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

struct Pos { int r, int c };

class Board {
public:
	// Constructors
	Board(int rows, int cols);
	Board(const LevelData& level); // board from a parsed level

	// Getters
	int rows() const;
	int cols() const;

	// Bounds checker
	bool inBounds(Pos p) const; // inside grid?
	bool isPlayable(Pos p) const; // can place in this grid??
	bool isEmpty(Pos p) const; // is this cell empty?

	bool canPlace(const Tile& t, Pos anchor, int rotation) const;  // collision + mask checks
    void place(const Tile& t, Pos anchor, int rotation, Tile::Id marker); // stamp id into grid
    void remove(const Tile& t, Pos anchor, int rotation); // clear those cells

    int cell(Pos p) const noexcept; // Read a cell: -1 for empty, otherwise the piece id that was stamped there.
	
	bool isSolved();

	void clearBoard();


private:
	int m_rows;
	int m_cols;
	std::vector<std::uint8_t> mask;
	std::vector<int> grid;
	std::vector<Tile> tiles;

    int index(Pos p);

};



#endif /* SRC_CORE_BOARD_H_ */
