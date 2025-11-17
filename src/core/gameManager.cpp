/*
 * gameManager.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of the game state.
 */

#include "core/gameManager.h"

GameManager::GameManager() : currentLevel(std::nullopt) {}

// Level control
bool GameManager::loadLevel(int levelId) {
    try {
        currentLevel = Level::loadLevel(levelId);
        levelTimer.reset();
        levelTimer.start();
        resetScore();
        return true;
    } catch (...) {
        return false;
    }
}

void GameManager::resetLevel() {
    if (!currentLevel)
        return;

    Board& board = const_cast<Board&>(currentLevel->getBoard());
    board.clearBoard();

    for (auto& tile : const_cast<std::vector<Tile>&>(currentLevel->getPieces())) {
        tile.setPosition(); // resets to (0,0)
        tile.isPlaced = false; // if you track it
    }
}

// Score
void GameManager::resetScore() {
    score = 0;
}

void GameManager::addScore(int points) {
    score += points;
}

void GameManager::subtractScore(int points) {
    score -= points;
    if (score < 0) score = 0;
}

int GameManager::getScore() const {
    return score;
}

// Timer
double GameManager::getElapsedTime() const {
    return levelTimer.getElapsedSeconds();
}

// Tile actions
int GameManager::getCurrentLevelId() const {
    return currentLevel ? currentLevel->getId() : -1;
}

bool GameManager::placeTile(int tileId, Pos position) {
    if (!currentLevel)
        return false;

    bool success = currentLevel->addTileToBoard(tileId, position);
    if (success) {
        addScore(10); // successful tile placement
    } else {
        subtractScore(5); // penalty for invalid placement
    }
    return success;
}

bool GameManager::removeTile(int tileId) {
    if (!currentLevel)
        return false;

    return currentLevel->removeTileFromBoard(tileId);
}

// Status checks
bool GameManager::isLevelComplete() const {
    if (!currentLevel)
        return false;

    bool complete = currentLevel->getBoard().isComplete();

    // Stop timer if completed
    if (complete && levelTimer.isRunning()) {
        levelTimer.stop();

        // Example scoring based on time: faster completion = higher score
        double elapsed = levelTimer.getElapsedSeconds();
        int timeBonus = static_cast<int>(1000.0 / (1.0 + elapsed)); // arbitrary formula
        const_cast<GameManager*>(this)->addScore(timeBonus);
    }

    return complete;
}

bool GameManager::isTilePlaced(int tileId) const {
    if (!currentLevel)
        return false;

    for (const auto& t : currentLevel->getPieces()) {
        if (t.getId() == tileId && t.getIsPlaced())
            return true;
    }

    return false;
}

// Accessors
const Board& GameManager::getBoard() const {
    return currentLevel->getBoard();
}

const std::vector<Tile>& GameManager::getTiles() const {
    return currentLevel->getPieces();
}
