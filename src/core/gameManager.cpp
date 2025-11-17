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

// Tile actions
int GameManager::getCurrentLevelId() const {
    return currentLevel ? currentLevel->getId() : -1;
}

bool GameManager::placeTile(int tileId, Pos position) {
    if (!currentLevel)
        return false;

    return currentLevel->addTileToBoard(tileId, position);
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

    return currentLevel->getBoard().isComplete();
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
