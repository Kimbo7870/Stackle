/*
 * board.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class to represent the board state.
 */

#pragma once
#include <vector>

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

    // setters
    void setValue(Pos position, int value);
    bool clearBoard();

    // other
    bool isEmpty() const;
    bool isComplete() const;

private:
    int id;
    int rows;
    int cols;
    std::vector<std::vector<int>> board;
};
