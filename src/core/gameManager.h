/*
 * gameManager.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class representation of the game state.
 */

#pragma once
#include "core/level.h"
#include "core/board.h"
#include "core/tile.h"
#include <optional>

class GameManager {
public:
    GameManager();

    // Level control
    bool loadLevel(int levelId);
    void resetLevel();
    int getCurrentLevelId() const;

    // Score management
    void resetScore();
    void addScore(int points);
    void subtractScore(int points);
    int getScore() const;

    // Timer access
    double getElapsedTime() const;

    // Tile actions
    bool placeTile(int tileId, Pos position);
    bool removeTile(int tileId);

    // Status checks
    bool isLevelComplete() const;
    bool isTilePlaced(int tileId) const;

    // Accessors
    const Board& getBoard() const;
    const std::vector<Tile>& getTiles() const;

private:
    std::optional<Level> currentLevel; // none if no level loaded
    Timer levelTimer;
    int score = 0;
};
