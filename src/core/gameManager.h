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
#include "core/timer.h"
#include <optional>
#include <iostream>

class GameManager {
public:
    GameManager();

    // Level control
    bool loadLevel(int levelId);
    void resetLevel();
    int getCurrentLevelId() const;

    // Tile actions
    bool placeTile(int tileId, Pos position);
    bool removeTile(int tileId);
    bool rotateTileCW(int tileId);
    bool rotateTileCCW(int tileId);
    bool mirrorTileH(int tileId);
    bool mirrorTileV(int tileId);

    // Status
    bool isLevelComplete() const;
    bool isTilePlaced(int tileId) const;

    // Score & Timer
    int getScore() const;
    double getElapsedTime() const;
    double getBestTime() const;
    int getHighScore() const;

    // Accessors
    const Board& getBoard() const;
    const std::vector<Tile>& getTiles() const;

private:
    std::optional<Level> currentLevel;
    Timer levelTimer;
    int score = 0;

    // Internal helpers
    Tile* getTile(int tileId);
    void addScore(int points);
    void subtractScore(int points);
    void updateLevelStats();
};
