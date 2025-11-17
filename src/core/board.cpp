/*
 * board.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of the board state.
 */

#include "core/board.h"

// constructors
Board::Board(int id, int rows, int cols) 
    : id(id), rows(rows), cols(cols), board(rows, std::vector<int>(cols, 0)) {}

// getters
int Board::getValue(Pos position) const {
    if (position.r < 0 || position.r >= rows || position.c < 0 || position.c >= cols) {
        return -1;
    }
    return board[position.r][position.c];
}

// setters
void Board::setValue(Pos position, int value) {
    if (position.r < 0 || position.r >= rows || position.c < 0 || position.c >= cols) {
        return;
    }
    board[position.r][position.c] = value;
}

void Board::clearBoard() {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == 1) {
                board[r][c] = 0;
            }
        }
    }
}

// other
bool Board::isEmpty() const {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == 1 || board[r][c] == -1) {
                return false; // found a piece or invalid spot (mask)
            }
        }
    }
    return true;
}

bool Board::isComplete() const {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == 0) {
                return false; // found a piece
            }
        }
    }
    return true;
}

bool Board::isPlayable(Pos position) const {
    return (getValue(position) == 0);
}

json Board::toJson() const {
    json j;
    j["id"] = id;
    j["rows"] = rows;
    j["cols"] = cols;

    json mask = json::array();
    for (int r = 0; r < rows; ++r) {
        json rowArr = json::array();
        for (int c = 0; c < cols; ++c) {
            rowArr.push_back(board[r][c]);
        }
        mask.push_back(rowArr);
    }

    j["mask"] = mask;
    return j;
}

Board Board::fromJson(const json& j) {
    int id = j.at("id").get<int>();
    int rows = j.at("rows").get<int>();
    int cols = j.at("cols").get<int>();

    Board board(id, rows, cols);

    const auto& mask = j.at("mask");
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            board.setValue({r, c}, mask[r][c].get<int>());
        }
    }

    return board;
}
