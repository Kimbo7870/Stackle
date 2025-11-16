#include "board2.h"
#include <stdexcept>

// constructors
Board::Board(int id, int rows, int cols) 
    : id(id), rows(rows), cols(cols), board(rows, std::vector<int>(cols, 0)) 
{
    // Initialize all cells to 0 by default
}

// getters
int Board::getValue(Pos position) const {
    if (position.r < 0 || position.r >= rows || position.c < 0 || position.c >= cols) {
        throw std::out_of_range("Board::getValue - Index out of bounds");
    }
    return board[row][col];
}

// setters
void Board::setValue(Pos position, int value) {
    if (position.r < 0 || position.r >= rows || position.c < 0 || position.c >= cols) {
        throw std::out_of_range("Board::setValue - Index out of bounds");
    }
    board[row][col] = value;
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