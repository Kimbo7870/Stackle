#include "gameState.h"
#include "raylib.h"
#include <algorithm> // for std::min, std::max
#include <memory>    // for std::make_unique
#include <limits>    // for std::numeric_limits
#include <string>

#include "app/states/mainMenuState.h" // For exit button
#include "app/audio/Sound.h"

//TODO: change pickup/palce sounds from hitmarker
//TODO: add timer label

using app::ui::Label; 
using app::ui::TextAlignment;   

static CellOffset rotateOffset(CellOffset v, int rotation) {
    int r = ((rotation % 4) + 4) % 4; // normalize  ...,-1,0,1,2,3,... -> 0..3
    switch (r) {
        case 0: return v;                    // 0°
        case 1: return { -v.dc,  v.dr };     // 90°
        case 2: return { -v.dr, -v.dc };     // 180°
        case 3: return {  v.dc, -v.dr };     // 270°
    }
    return v; // should never get here, but keeps compiler happy
}

static Color colorForTileId(int id) {
    static const Color palette[7] = {
        { 255,   0,   0, 255 }, // Red
        { 255, 127,   0, 255 }, // Orange
        { 255, 255,   0, 255 }, // Yellow
        {   0, 255,   0, 255 }, // Green
        {   0,   0, 255, 255 }, // Blue
        {  75,   0, 130, 255 }, // Indigo
        { 148,   0, 211, 255 }  // Violet
    };
    int idx = id % 7;
    if (idx < 0)
		idx += 7;
    return palette[idx];
}

// Compute the bounding box (min/max dr/dc) of a tile after rotation.
static void computeTileBounds(const Tile& tile, int rotation,
    int& minR, int& maxR,
    int& minC, int& maxC) {
    minR = minC =  std::numeric_limits<int>::max();
    maxR = maxC = std::numeric_limits<int>::min();

    for (auto off : tile.getCells()) {
        auto roff = rotateOffset(off, rotation);
        minR = std::min(minR, roff.dr);
        maxR = std::max(maxR, roff.dr);
        minC = std::min(minC, roff.dc);
        maxC = std::max(maxC, roff.dc);
    }
}

// GameState constructor containing reference to the State Machine and the actual Game Board
GameState::GameState(const Level& level, StateMachine& stateMachineInstance, int levelIdValue) :
	gameBoard(level.getBoard()), stateMachine(stateMachineInstance), levelId(levelIdValue),
    optionsButton(
        17.0f,
        17.0f,
        50.0f,
        50.0f,
        "",
        0,
        [this]() {
            stateMachine.pushState(std::make_unique<optionsState>(stateMachine));
        }
    ),
    optionsIcon()
    
    {
    // Label at the top of the screen
	// Zero-pad the levelId
	const auto levelIdStr = std::to_string(levelId);
    levelLabelText = "Level " + std::string(2 - levelIdStr.length(), '0') + levelIdStr;
	currentScore = 0;

    // --- Build draggable pieces from LevelData::pieces ------------------

    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());
    const int rows = gameBoard.getRows();
    const int cols = gameBoard.getCols();

    // Same sizing logic as in render()
    constexpr float margin = 320.0f;
    const float maxBoardW = screenW - 2.0f * margin;
    const float maxBoardH = screenH - 2.0f * margin;
    const float cellSize  = std::min(maxBoardW / static_cast<float>(cols),
    	maxBoardH / static_cast<float>(rows));

    // Lay the pieces out in a diagonal line
    float nextX = margin;
    float nextY = screenH - cellSize * 2.0f;

    for (const auto& tile : level.getPieces()) {
		const DraggablePiece piece{
			{ tile.getId(), tile.getCells() },
			{ nextX, nextY },
			piece.position,
			0,
			false,
			false,
			{ 0.0f, 0.0f },
			{ 0, 0 }
		};
		pieces.push_back(piece);
		nextX += cellSize * 1.5f;
		nextY -= cellSize * 0.5f;
    }

    optionsButton.setCornerRadius(0.3f);
    optionsButton.setBackgroundColor({255, 255, 255, 50});
    optionsButton.setHoverColor({255, 255, 255, 120});
    optionsButton.setPressedColor({200, 200, 200, 150});
}

// Run when GameState becomes active (example stuff it might do: reset score/timers)
void GameState::onEnter(){
    hudFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 64, nullptr, 250);
    optionsIcon.load("src/resources/icons/settings.png");
    optionsIcon.setSize(28.0f);
}

// Called once every frame to handle player input (probably where the drag and drop logic goes)
void GameState::handleInput() {
    // Screen dimensions (used for both x button and tile logic)
    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());
    const Vector2 mouse = GetMousePosition();

    optionsButton.update();

    // exit button (top right square X button)
    constexpr float buttonSize = 32.0f;
    constexpr float padding    = 20.0f;

    Rectangle exitRect{
        screenW - padding - buttonSize, // X start (from left)
        padding,                        // Y start (from top)
        buttonSize,                     // width
        buttonSize                      // height
    };

    //// Start logic for x button at top right of screen ////
    exitHovered = CheckCollisionPointRec(mouse, exitRect);

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && exitHovered)
        exitPressed = true;

    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        if (exitPressed && exitHovered) {
            stateMachine.changeState(std::make_unique<mainMenuState>(stateMachine));
            return; // don't do drag/drop logic if we just left the state
        }
        exitPressed = false;
    }

    if (!IsMouseButtonDown(MOUSE_LEFT_BUTTON))
        exitPressed = false;
    //// End logic for x button at top right of screen ////

    // --- Drag & drop for pieces ----------------------------------------
    const int rows = gameBoard.getRows();
    const int cols = gameBoard.getCols();
    if (rows <= 0 || cols <= 0)
		return;

    constexpr float boardMargin = 320.0f;
    const float maxBoardW = screenW - 2.0f * boardMargin;
    const float maxBoardH = screenH - 2.0f * boardMargin;
    const float cellSize  = std::min(maxBoardW / static_cast<float>(cols),
    	maxBoardH / static_cast<float>(rows));

    const float boardPixelW = cellSize * static_cast<float>(cols);
    const float boardPixelH = cellSize * static_cast<float>(rows);
    const float originX     = (screenW - boardPixelW) * 0.5f;
    const float originY     = (screenH - boardPixelH) * 0.5f;

    // 1) Start dragging if we just clicked on a piece (tray OR placed on board)
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
		for (int i = 0; i < pieces.size(); ++i) {
			DraggablePiece& p = pieces[i];

			// Per-cell hit detection, matching how we draw the piece
			int minR, maxR, minC, maxC;
			computeTileBounds(p.tile, p.rotation, minR, maxR, minC, maxC);

			bool hit = false;
			for (auto off : p.tile.getCells()) {
				auto roff = rotateOffset(off, p.rotation);
				const float x = p.position.x + static_cast<float>(roff.dc - minC) * cellSize;
				const float y = p.position.y + static_cast<float>(roff.dr - minR) * cellSize;
				Rectangle cellRect{ x, y, cellSize, cellSize };

				if (CheckCollisionPointRec(mouse, cellRect)) {
					hit = true;
					break;
				}
			}

			if (!hit)
				continue;

			if (activePieceIndex == -1)
				activePieceIndex = i;
			else if (!p.isPlaced)
				activePieceIndex = i;
		}
		if (activePieceIndex != -1) {
			DraggablePiece& p = pieces[activePieceIndex];
			// If this piece is currently stamped on the board, remove it first
			if (p.isPlaced) {
				gameBoard.remove(p.tile, p.anchorPos, p.rotation);
				currentScore -= 10;
				p.isPlaced = false;
			}
			p.isDragging = true;
			p.dragOffset.x = mouse.x - p.position.x;
			p.dragOffset.y = mouse.y - p.position.y;

			// Play sound when we pick up a tile
			playSound("src/resources/music/hitmarker.mp3");
		}
	}

    // 2) While mouse is held down, move the active piece with the mouse
    if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) && activePieceIndex >= 0) {
        DraggablePiece& p = pieces[activePieceIndex];
        if (p.isDragging) {
            p.position.x = mouse.x - p.dragOffset.x;
            p.position.y = mouse.y - p.dragOffset.y;
            
            if (IsKeyPressed(KEY_R))
                p.rotation = (p.rotation + 1) % 4; // Rotate 90°
        }
    }

    // 3) On mouse release, attempt to drop onto the board
	if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && activePieceIndex >= 0) {
		DraggablePiece& p = pieces[activePieceIndex];
		if (!p.isDragging) {
			activePieceIndex = -1;
			return;
		}
		p.isDragging = false;
		activePieceIndex = -1;

		// Compute bounds for the rotated piece
		int minR, maxR, minC, maxC;
		computeTileBounds(p.tile, p.rotation, minR, maxR, minC, maxC);

		// Anchor is the cell in the tile whose offset is (0,0).
		// After rotation, (0,0) stays (0,0), so it's at ( -minC, -minR ) in our local grid.
		const float anchorX = p.position.x + static_cast<float>(-minC) * cellSize;
		const float anchorY = p.position.y + static_cast<float>(-minR) * cellSize;

		const float anchorCenterX = anchorX + cellSize * 0.5f;
		const float anchorCenterY = anchorY + cellSize * 0.5f;

		const int boardCol = static_cast<int>((anchorCenterX - originX) / cellSize);
		const int boardRow = static_cast<int>((anchorCenterY - originY) / cellSize);
		Pos anchorPos{ boardRow, boardCol };

		if (gameBoard.inBounds(anchorPos) && gameBoard.canPlace(p.tile, anchorPos, p.rotation)) {
			// Stamp the tile id onto the board grid
			gameBoard.place(p.tile, anchorPos, p.rotation, p.tile.getId());
			p.isPlaced  = true;
			p.anchorPos = anchorPos;

			// Snap the piece visually to the board grid
			p.position.x = originX + static_cast<float>(anchorPos.c + minC) * cellSize;
			p.position.y = originY + static_cast<float>(anchorPos.r + minR) * cellSize;

			// Play sound only when we successfully drop the tile into place
			playSound("src/resources/music/hitmarker.mp3");
			currentScore += 10;

			// WIN CONDITION: if every playable cell is filled, go back to main menu
			if (gameBoard.isComplete()) {
				stateMachine.changeState(std::make_unique<levelCompletedState>(stateMachine, levelId, currentScore));
				return; // leave handleInput immediately after state change
			}
		} else {

		}
	}
}

void GameState::update(float dt) {
    (void)dt; // No time-based logic yet
} 

void GameState::render() {
    // Called every frame inside App::render() which is in App.cpp
    // 
    // Note: App::render() does:
    // - BeginDrawing();
    // - ClearBackground(BLACK);
    // - states.render();  // <-- GameState::render() runs here
    // - EndDrawing();
    // 
    // Currently, this DOES NOT call BeginDrawing/EndDrawing here.
    // Currently, this ONLY just draws the board and any in-game UI.

    // P1: background gradient
    const Color topBg    = { 150, 200, 255, 255 }; // top of screen - medium light blue
    const Color bottomBg = {  90, 140, 220, 255 }; // bottom of screen - darker blue
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), topBg, bottomBg);

    // P2: Get board dimensions (info set in the level data JSON files)
    const int rows = gameBoard.getRows();
    const int cols = gameBoard.getCols();
    if (rows <= 0 || cols <= 0) {
        DrawText("GameState: invalid board (rows/cols <= 0)", 20, 20, 20, RED);
        return;
    }

    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());

    constexpr int hudFontSize = 48;
    const Font uiFont = hudFont;

    const Label levelLabel(
        { 80.0f, 40.0f },
        levelLabelText,
        hudFontSize, WHITE, TextAlignment::RIGHT 
    );
    levelLabel.render(uiFont);

    const std::string scoreText = "Score: " + std::to_string(currentScore);
    const Label scoreLabel(
        { screenW * 0.5f, 40.0f },
        scoreText,
        hudFontSize, WHITE, TextAlignment::CENTER
    );
    scoreLabel.render(uiFont);
    optionsButton.render(uiFont);

    // Draw options icon centered in the button
    Rectangle btnRect = optionsButton.getRect();
    float iconX = btnRect.x + btnRect.width / 2.0f;
    float iconY = btnRect.y + btnRect.height / 2.0f;
    optionsIcon.render(iconX, iconY, WHITE);

    // --- Draw Exit Button ---
    constexpr float buttonSize = 32.0f;
    constexpr float padding = 20.0f;
    const Rectangle exitRect{
		screenW - padding - buttonSize,
		padding,
		buttonSize,
		buttonSize
	};

    const Color exitColorNormal  = WHITE;
    const Color exitColorHover   = { 200, 200, 200, 255 }; // Gray
    const Color exitColorPressed = {  80,  80,  80, 255 }; // Black
    const Color exitColor = exitPressed ? exitColorPressed :
		exitHovered ? exitColorHover : exitColorNormal;
    
    DrawRectangleLinesEx(exitRect, 2.0f, exitColor);
    constexpr float inset = 6.0f;
    DrawLineEx({ exitRect.x + inset, exitRect.y + inset },
    	{ exitRect.x + exitRect.width - inset, exitRect.y + exitRect.height - inset },
        2.0f, exitColor);
    DrawLineEx({ exitRect.x + inset, exitRect.y + exitRect.height - inset },
        { exitRect.x + exitRect.width - inset, exitRect.y + inset },
        2.0f, exitColor);

    // --- Board Sizing ---
    constexpr float margin = 320.0f;
    const float maxBoardW = screenW  - 2.0f * margin;
    const float maxBoardH = screenH - 2.0f * margin;
    const float cellSize = std::min(maxBoardW / static_cast<float>(cols), maxBoardH / static_cast<float>(rows));
    const float boardPixelW = cellSize * static_cast<float>(cols);
    const float boardPixelH = cellSize * static_cast<float>(rows);
    const float originX = (screenW  - boardPixelW) * 0.5f; // top-left x
    const float originY = (screenH - boardPixelH) * 0.5f; // top-left y

    // --- Draw Board Cells ---
    const Color voidCellColor     = {  60,  60,  60, 255 }; // non-playable cells (mask == 0) - dark gray (like a crossword)
    const Color playableCellColor = { 255, 255, 255, 255 }; // empty playable cells - white
    const Color gridLineColor     = { 160, 160, 160, 255 }; // outlines between cells - gray
    const Color boardBorderColor  = { 0, 0, 0, 255 }; // Separate color for the outer board border (pure black)

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const Rectangle cellRect{
                originX + static_cast<float>(c) * cellSize,
                originY + static_cast<float>(r) * cellSize,
                cellSize,
                cellSize
            };

            const Pos p{ r, c };
            if (!gameBoard.isPlayable(p)) {
				DrawRectangleRec(cellRect, voidCellColor);
			} else {
				Color cellColor = playableCellColor;
				const int cellValue = gameBoard.getValue(p); // 0 empty, -1 wall, >=0 = piece id
				if (cellValue > 0)
					cellColor = colorForTileId(cellValue);
				DrawRectangleRec(cellRect, cellColor);
			}

            DrawRectangleLinesEx(cellRect, 2.0f, gridLineColor);
        }
    }

    // Draw border around the entire board
    DrawRectangleLinesEx({ originX, originY, boardPixelW, boardPixelH }, 4.0f, boardBorderColor);

    // --- Draw Draggable Pieces ---
    for (const DraggablePiece& piece : pieces) {
        // Placed pieces are drawn as part of the board grid
		if (piece.isPlaced)
			continue;

		int minR, maxR, minC, maxC;
		computeTileBounds(piece.tile, piece.rotation, minR, maxR, minC, maxC);
		Color pieceColor = colorForTileId(piece.tile.getId());

		for (auto off : piece.tile.getCells()) {
			auto roff = rotateOffset(off, piece.rotation);

            // Calculate screen x, y for this cell
			const float x = piece.position.x + static_cast<float>(roff.dc - minC) * cellSize;
			const float y = piece.position.y + static_cast<float>(roff.dr - minR) * cellSize;
			const Rectangle cellRect{ x, y, cellSize, cellSize };

			DrawRectangleRec(cellRect, pieceColor);
			DrawRectangleLinesEx(cellRect, 2.0f, gridLineColor);
		}
	}
}

void GameState::onExit() {
    UnloadFont(hudFont);
}
