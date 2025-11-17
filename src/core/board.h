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
#include <nlohmann/json.hpp>
#include "core/types.h"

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

    // setters
    void setValue(Pos position, int value);
    void clearBoard();

    // other
    bool isEmpty() const;
    bool isComplete() const;
    bool isPlayable(Pos position) const;
    json toJson() const;
    static Board fromJson(const json& j);

private:
    int id;
    int rows;
    int cols;
    std::vector<std::vector<int>> board;
};
