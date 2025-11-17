/*
 * gameManager.cpp
 *
 *  Created on: Nov 16, 2025
 *      Author: Jeremy
 *
 *      Implementation of the game state.
 */

#include "core/gameManager.h"

GameManager::GameManager() : currentLevel(std::nullopt), score(0) {}

// Internal helpers
Tile* GameManager::getTile(int tileId) {
    if (!currentLevel) return nullptr;
	auto& pieces = currentLevel->getPiecesMutable();
	for (int i = 0; i < pieces.size(); ++i)
		if (pieces[i].getId() == tileId)
			return &(pieces.data()[i]);
    return nullptr;
}

void GameManager::addScore(int points) { score += points; }
void GameManager::subtractScore(int points) { score = std::max(0, score - points); }


// Level control
bool GameManager::loadLevel(int levelId) {
    try {
        currentLevel = Level::loadLevel(levelId);
        score = 0;
        levelTimer.reset();
        levelTimer.start();
        return true;
    } catch (...) {
        return false;
    }
}

void GameManager::resetLevel() {
    if (!currentLevel) return;

    Board& board = const_cast<Board&>(currentLevel->getBoard());
    board.clearBoard();

    for (auto& tile : const_cast<std::vector<Tile>&>(currentLevel->getPieces())) {
        tile.setPosition(); // resets to (0,0)
    }

    score = 0;
    levelTimer.reset();
    levelTimer.start();
}

int GameManager::getCurrentLevelId() const {
    return currentLevel ? currentLevel->getId() : -1;
}

// Tile actions
bool GameManager::placeTile(int tileId, Pos position) {
    if (!currentLevel) return false;

    bool success = currentLevel->addTileToBoard(tileId, position);
    if (success) {
        addScore(10); // successful tile placement
    } else {
        subtractScore(5); // penalty for invalid placement
    }
    return success;
}

bool GameManager::removeTile(int tileId) {
    if (!currentLevel) return false;

    return currentLevel->removeTileFromBoard(tileId);
}

bool GameManager::rotateTileCW(int tileId) {
    Tile* tile = getTile(tileId);
    if (!tile || !currentLevel) return false;

    Pos oldPos = tile->getPosition();
    currentLevel->removeTileFromBoard(tileId);
    tile->rotate90CW();
    tile->normalize();
    if (!currentLevel->addTileToBoard(tileId, oldPos)) {
        // Undo rotation if invalid
        tile->rotate90CCW();
        currentLevel->addTileToBoard(tileId, oldPos);
        return false;
    }
    return true;
}

bool GameManager::rotateTileCCW(int tileId) {
    Tile* tile = getTile(tileId);
    if (!tile || !currentLevel) return false;

    Pos oldPos = tile->getPosition();
    currentLevel->removeTileFromBoard(tileId);
    tile->rotate90CCW();
    tile->normalize();
    if (!currentLevel->addTileToBoard(tileId, oldPos)) {
        tile->rotate90CW();
        currentLevel->addTileToBoard(tileId, oldPos);
        return false;
    }
    return true;
}

bool GameManager::mirrorTileH(int tileId) {
    Tile* tile = getTile(tileId);
    if (!tile || !currentLevel) return false;

    Pos oldPos = tile->getPosition();
    currentLevel->removeTileFromBoard(tileId);
    tile->mirrorHorizontal();
    tile->normalize();
    if (!currentLevel->addTileToBoard(tileId, oldPos)) {
        tile->mirrorHorizontal(); // undo
        currentLevel->addTileToBoard(tileId, oldPos);
        return false;
    }
    return true;
}

bool GameManager::mirrorTileV(int tileId) {
    Tile* tile = getTile(tileId);
    if (!tile || !currentLevel) return false;

    Pos oldPos = tile->getPosition();
    currentLevel->removeTileFromBoard(tileId);
    tile->mirrorVertical();
    tile->normalize();
    if (!currentLevel->addTileToBoard(tileId, oldPos)) {
        tile->mirrorVertical(); // undo
        currentLevel->addTileToBoard(tileId, oldPos);
        return false;
    }
    return true;
}

// Status checks
bool GameManager::isLevelComplete() {
    if (!currentLevel)
		return false;
    bool complete = currentLevel->getBoard().isComplete();

    if (complete && levelTimer.isRunning()) {
        levelTimer.stop();
        double elapsed = levelTimer.getElapsedSeconds();
        int timeBonus = static_cast<int>(1000.0 / (1.0 + elapsed));
        const_cast<GameManager*>(this)->addScore(timeBonus);

        // Update best time and high score in Level
        const_cast<Level*>(currentLevel.operator->())->setBestTime(elapsed);
        const_cast<Level*>(currentLevel.operator->())->setHighScore(getScore());

        // Save level with new stats
        currentLevel->saveLevel();
    }

    return complete;
}

bool GameManager::isTilePlaced(int tileId) const {
    if (!currentLevel) return false;

    for (const auto& t : const_cast<Level*>(currentLevel.operator->())->getPieces()) {
        if (t.getId() == tileId && t.getIsPlaced())
            return true;
    }

    return false;
}

// Score & Timer
int GameManager::getScore() const {
    return score;
}

double GameManager::getElapsedTime() const {
    return levelTimer.getElapsedSeconds();
}

double GameManager::getBestTime() const { 
    return currentLevel ? currentLevel->getBestTime() : 0.0; 
}

int GameManager::getHighScore() const { 
    return currentLevel ? currentLevel->getHighScore() : 0; 
}

// Accessors
const Board& GameManager::getBoard() const {
    return currentLevel->getBoard();
}

const std::vector<Tile>& GameManager::getTiles() const {
    return const_cast<Level*>(currentLevel.operator->())->getPieces();
}
