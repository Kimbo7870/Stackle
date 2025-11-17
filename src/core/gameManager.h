/*
 * gameManager.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Class representation of multiple levels of the game.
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
};
