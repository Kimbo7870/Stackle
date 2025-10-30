/*
 * tile.h
 *
 *  Created on: Oct 20, 2025
 *      Author: jyeun
 *
 *      Class to represent tiles. Basicaly an id as well as a set of coordinates.
 */

#ifndef SRC_CORE_TILE_H_
#define SRC_CORE_TILE_H_
#include <vector>
#include <utility>

using ScreenCoords = std::pair<int, int>;
using BoardCoords = std::pair<int, int>;
using CellOffset = std::pair<int, int>;

class Tile {
public:
	using Id = int;

	Tile(Id id, std::vector<CellOffset> cells); //constructor

	int getId();

	std::vector<CellOffset> getCells();

	void rotate();
	
	bool isCoordsInTile(ScreenCoords pos);

private:
	Id id;
	std::vector<CellOffset> cells;
	//screen coords of the tile, (0,0) on the top left like raylib
	//this coordinate is the center of the [0,0] cell of the tile
	ScreenCoords screenCoords;

};





#endif /* SRC_CORE_TILE_H_ */
