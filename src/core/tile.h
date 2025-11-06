// /*
//  * tile.h
//  *
//  *  Created on: Oct 20, 2025
//  *      Author: jyeun
//  *
//  *      Class to represent tiles. Basicaly an id as well as a set of coordinates.
//  */

// #ifndef SRC_CORE_TILE_H_
// #define SRC_CORE_TILE_H_
// #include <vector>
// #include "core/types.h" 

// // class Tile {
// // public:
// // 	using Id = int;

// // 	Tile(Id id, std::vector<CellOffset> cells); //constructor

// // 	int getId();

// // 	std::vector<CellOffset> getCells();

// // 	void rotate();
	

// // private:
// // 	Id id;
// // 	std::vector<CellOffset> cells;

// // };

// class Tile {
// public:
//     using Id = int;

//     // constructor
//     Tile(Id id, std::vector<CellOffset> cells);

//     // getters (const so they work with const Tile&)
//     int getId() const;
//     const std::vector<CellOffset>& getCells() const;

//     // optional: mutate shape by rotating 90° (not used by Board, but handy)
//     void rotate();

// private:
//     Id id;
//     std::vector<CellOffset> cells;
// };





// #endif /* SRC_CORE_TILE_H_ */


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

class Tile {
public:
	using Id = int;

	Tile(Id id, std::vector<CellOffset> cells); //constructor

	int getId();

	std::vector<CellOffset> getCells();

	void rotate();


private:
	Id id;
	std::vector<CellOffset> cells;

};





#endif /* SRC_CORE_TILE_H_ */
