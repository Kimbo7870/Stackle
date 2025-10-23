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
#include <tile.h>
#include <vector>

class Board {
public:
	// Constructors
	Board(int rows, int cols);
	~Board();

	// Getters
	int rows() const;
	int cols() const;

	// Bounds checker
	bool inBounds(int r, int c) const;

	tile::TileType get(int r, int c) const;
	void set(int r, int c, tile::TileType value);

	void clearBoard();


private:
	int rows{};
	int cols{};
	std::vector<tile::TileType> cells;
	int index(int r, int c) const;


};



#endif /* SRC_CORE_BOARD_H_ */
