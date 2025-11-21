/*
 * gameState.cpp
 *
 *  Author: Aidan Kim, Seyed Ebrahim Haghshenas
 *
 *      Implementation of the main gameplay state. 
 *          -handles board rendering, piece manipulation, player input, game logic, and state transitions
 */


#include "gameState.h"
#include <algorithm> // for std::min, std::max
#include <memory>    // for std::make_unique
#include <limits>    // for std::numeric_limits
#include <string>
#include <cmath>
#include "raylib.h"
#include "app/states/mainMenuState.h"
#include "app/states/levelCompletedState.h"
#include "app/states/optionsState.h"
#include "app/states/levelSelectorState.h"
#include "app/audio/Sound.h"
#include "core/playerData.h"
#include "app/ui/components/ThemeManager.h"
#include "core/theme.h"

//TODO: change pickup/place sounds from hitmarker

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
    static constexpr Color palette[7] = {
        { 255,   0,   0, 255 }, // Red
        { 255, 127,   0, 255 }, // Orange
        { 255, 255,   0, 255 }, // Yellow
        {   0, 255,   0, 255 }, // Green
        {   0,   0, 255, 255 }, // Blue
        {  75,   0, 130, 255 }, // Indigo
        { 148,   0, 211, 255 }  // Violet
    };
    int idx = (id - 1) % 7;
    if (idx < 0)
		idx += 7;
    return palette[idx];
}

static Color themedColorForTileId(int id){ const auto& th = ThemeManager::current();
    if (!th.tilePalette.empty()){
        int sz = (int)th.tilePalette.size();
        int idx = (id - 1) % sz; 
        if (idx < 0) idx += sz;
        Color c = th.tilePalette[idx];
        c.a = 255; // force opaque
        return c;
    }
    return colorForTileId(id); // fallback to rainbow if no theme palette
}     

// classic/themed button background helpers
static inline void applyClassicButton(app::ui::Button& b){
    b.setBackgroundColor({255,255,255, 33});
    b.setHoverColor     ({255,255,255,150});
    b.setPressedColor   ({200,200,200,180});
}
static inline void applyThemeButton(app::ui::Button& b, const Theme& th){
    b.setBackgroundColor(th.buttonBg);
    b.setHoverColor     (th.buttonHover);
    b.setPressedColor   (th.buttonPressed);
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

// --- Tile texture cache (theme-gated) ---
static std::vector<Texture2D> g_tileTextures;
static std::string g_texThemeCache;

static void ensureTileTexturesLoadedForTheme(const Theme& th) {
    if (th.id == g_texThemeCache) return;

    // unload old textures
    for (auto &t : g_tileTextures) {
        if (t.id != 0) UnloadTexture(t);
    }
    g_tileTextures.clear();
    g_texThemeCache = th.id;

    // only load if theme provides textures
    if (th.tileTexturePaths.empty()) return;

    for (const auto& path : th.tileTexturePaths) {
        if (FileExists(path.c_str())) {
            Texture2D tex = LoadTexture(path.c_str());
            // pixel-art usually wants POINT; swap to BILINEAR if you prefer smooth
            SetTextureFilter(tex, TEXTURE_FILTER_POINT);
            g_tileTextures.push_back(tex);
        } else {
            g_tileTextures.push_back(Texture2D{}); // placeholder -> fallback colour
        }
    }
}

static Texture2D* themedTextureForTileId(int id) {
    const Theme& th = ThemeManager::current();
    ensureTileTexturesLoadedForTheme(th);

    if (!g_tileTextures.empty()) {
        int sz = (int)g_tileTextures.size();
        int idx = (id - 1) % sz;
        if (idx < 0) idx += sz;
        if (g_tileTextures[idx].id != 0) return &g_tileTextures[idx];
    }
    return nullptr;
}

// GameState constructor containing reference to the State Machine and the actual Game Board
GameState::GameState(const Level& level, StateMachine& stateMachineInstance, int levelIdValue) :
	gameBoard(level.getBoard()), stateMachine(stateMachineInstance), levelId(levelIdValue),
    optionsButton(
        static_cast<float>(GetScreenWidth()) - 17.0f - 50.0f,
        17.0f,
        50.0f,
        50.0f,
        "",
        0,
        [this]() {
            stateMachine.pushState(std::make_unique<optionsState>(stateMachine));
        }
    ),
    optionsIcon(),
    backButton(
        17.0f, 17.0f,
        50.0f, 50.0f, "", 0, [this] () {
			// On click, changes back to main menu state
			stateMachine.popState();
        }
    ),
    backIcon(),
    restartButton( // to the left of options
        static_cast<float>(GetScreenWidth()) - 17.0f - 50.0f - 12.0f - 50.0f,
        17.0f,
        50.0f,
        50.0f,
        "",
        0,
        [this]() {
            const Level lvl = Level::loadLevel(levelId);
            stateMachine.changeState(std::make_unique<GameState>(lvl, stateMachine, levelId)); // restart
        }
    ),
    restartIcon()
    
    {
    // Label at the top of the screen
	// Zero-pad the levelId
	const auto levelIdStr = std::to_string(levelId);
    levelLabelText = "Level " + std::string(2 - levelIdStr.length(), '0') + levelIdStr;
	movesMade = 0;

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

	// spawn pieces in a 4x3 table
	const float gapSize = cellSize * 3.5f;
	const Vector2 initialPositions[] = {
		{ (screenW / 2.0f) - (0.5f * gapSize), (screenH / 2.0f) }, // second row, second column
		{ (screenW / 2.0f) - (1.5f * gapSize), (screenH / 2.0f) }, // second row, first column
		{ (screenW / 2.0f) + (0.5f * gapSize), (screenH / 2.0f) }, // second row, third column
		{ (screenW / 2.0f) + (1.5f * gapSize), (screenH / 2.0f) }, // second row, fourth column
		{ (screenW / 2.0f) - (1.5f * gapSize), (screenH / 2.0f) - (1.0f * gapSize) }, // first row, first column
		{ (screenW / 2.0f) - (0.5f * gapSize), (screenH / 2.0f) - (1.0f * gapSize) }, // first row, second column
		{ (screenW / 2.0f) + (0.5f * gapSize), (screenH / 2.0f) - (1.0f * gapSize) }, // first row, third column
		{ (screenW / 2.0f) + (1.5f * gapSize), (screenH / 2.0f) - (1.0f * gapSize) }, // first row, fourth column
		{ (screenW / 2.0f) - (1.5f * gapSize), (screenH / 2.0f) + (1.0f * gapSize) }, // third row, first column
		{ (screenW / 2.0f) - (0.5f * gapSize), (screenH / 2.0f) + (1.0f * gapSize) }, // third row, second column
		{ (screenW / 2.0f) + (0.5f * gapSize), (screenH / 2.0f) + (1.0f * gapSize) }, // third row, third column
		{ (screenW / 2.0f) + (1.5f * gapSize), (screenH / 2.0f) + (1.0f * gapSize) }, // third row, fourth column
	};
	int initialPositionsIdx = 0;
	const int initialRotation = GetRandomValue(0, 3);

    for (const auto& tile : level.getPieces()) {
		const DraggablePiece piece{
			{ tile.getId(), tile.getCells() },
			initialPositions[initialPositionsIdx++ % 12],
			initialRotation,
			false,
			false,
			{ 0.0f, 0.0f },
			{ 0, 0 }
		};
		pieces.push_back(piece);
    }
}

// Run when GameState becomes active (example stuff it might do: reset score/timers)
void GameState::onEnter(){
    hudFont = LoadFontEx("src/resources/fonts/Genera-SemiBold.ttf", 300, nullptr, 250);
    optionsIcon.load("src/resources/icons/settings.png");
    optionsIcon.setSize(28.0f);

    backIcon.load("src/resources/icons/arrow.backward.png");
    backIcon.setSize(28.0f);

    restartIcon.load("src/resources/icons/restart.png");
    restartIcon.setSize(28.0f);

    // score/timers
    _timerSeconds = 0.0f; 
    _timerRunning = true; 

    // apply theme to HUD buttons (background and text)
    {
        const Theme& th = ThemeManager::current();
        if (th.id == "classic") {
            applyClassicButton(optionsButton);
            applyClassicButton(backButton);
            applyClassicButton(restartButton);
        } else {
            applyThemeButton(optionsButton, th);
            applyThemeButton(backButton, th);
            applyThemeButton(restartButton, th);
        }
        optionsButton.setTextColor(th.gameText);
        backButton.setTextColor(th.gameText);
        restartButton.setTextColor(th.gameText);
    }
}

// Called once every frame to handle player input (probably where the drag and drop logic goes)
void GameState::handleInput() {
    // Screen dimensions (used for both x button and tile logic)
    const float screenW = static_cast<float>(GetScreenWidth());
    const float screenH = static_cast<float>(GetScreenHeight());
    const Vector2 mouse = GetMousePosition();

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
			++movesMade;

			// WIN CONDITION: if every playable cell is filled, go back to main menu
			if (gameBoard.isComplete()) {
                // stateMachine.changeState(std::make_unique<levelCompletedState>(stateMachine, levelId, pieces.size(), movesMade));

                // compute and apply scoring on win
                _timerRunning = false;

                const int level_number   = levelId;
                const int levelPiecesCnt = static_cast<int>(pieces.size());
                const int moves_used     = movesMade;
                int time_used = (int)std::round(std::max(0.0f, _timerSeconds));

                PlayerData pd;
                pd.load();
                // You can use a helper method if added; otherwise treat missing/short arrays as false.
                bool is_first_time = true; 
                { 
                    // robust check against smaller/missing arrays
                    // (safe even if your header doesn’t yet expose isLevelCompleted)
                    // If you DID add isLevelCompleted(int), replace this block with: 
                    // is_first_time = !pd.isLevelCompleted(level_number);
                    json j = pd.toJson(); /* toJson exists and is cheap */ 
                    if (j.contains("levelCompleted")) { 
                        const auto& lc = j["levelCompleted"]; 
                        size_t idx = (level_number >= 1) ? (size_t)(level_number - 1) : (size_t)0; 
                        if (idx < lc.size()) { is_first_time = !lc[idx].get<bool>(); } 
                    } 
                } 

                // --- Moves score ---
                const int perfect_moves   = (levelPiecesCnt > 0) ? levelPiecesCnt : 0; 
                const int threshold_moves = levelPiecesCnt * 5; 
                const int max_moves_pts   = is_first_time ? level_number * 50 : level_number * 5; 
                int moves_score = 0; 
                if (levelPiecesCnt > 0 && moves_used <= threshold_moves) { 
                    const int denom = (threshold_moves - perfect_moves); 
                    if (denom > 0) { 
                        float ratio = float(threshold_moves - moves_used) / float(denom); 
                        moves_score = std::max(0, (int)std::round(max_moves_pts * ratio)); 
                    } 
                } 

                // --- Time score ---
                const int threshold_time = level_number * 50; 
                const int max_time_pts   = is_first_time ? level_number * 100 : level_number * 10; 
                int time_score = 0; 
                if (time_used <= threshold_time && threshold_time > 0) { 
                    float ratio = float(threshold_time - time_used) / float(threshold_time); 
                    time_score = std::max(0, (int)std::round(max_time_pts * ratio)); 
                } 
                if (!is_first_time) {
                    float mFactor = 1.0f + (GetRandomValue(-250, 250) / 1000.0f);
                    float tFactor = 1.0f + (GetRandomValue(-250, 250) / 1000.0f);
                    moves_score = std::max(0, (int)std::round(moves_score * mFactor));
                    time_score  = std::max(0, (int)std::round(time_score  * tFactor));
                }

                // // 1% chance 1 million point jackpot!!
                // if (GetRandomValue(1, 100) == 1) {
                //     time_score += 1000000;
                // }

                // --- First-time bonus ---
                const int first_time_bonus = is_first_time ? level_number * 100 : 0; 
                const int total_score      = moves_score + time_score + first_time_bonus; 


                // hand off breakdown to LevelCompletedState
                stateMachine.changeState(std::make_unique<levelCompletedState>(
                    stateMachine, level_number, levelPiecesCnt, moves_used,
                    moves_score, time_score, first_time_bonus, total_score,
                    is_first_time));
                return; // leave handleInput immediately after state change
            }
		} else {

		}
	}
}

void GameState::update(float dt) {
    if (_timerRunning) { _timerSeconds += dt; }
    backButton.update();
	optionsButton.update();
    restartButton.update();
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

    float t = (float)GetTime();

    // Faster and stronger oscillation
    float phase = sinf(t * 0.3f) * 0.5f + 0.5f; 

    // Base colors
    Color topBase    = { 170, 210, 255, 255 };
    Color bottomBase = {  90, 140, 220, 255 };

    Color topAlt     = { 210, 240, 255, 255 }; // lighter and brighter
    Color bottomAlt  = {  60,  100, 200, 255 }; // darker and more saturated

    // Color topBg    = ColorLerp(topBase,    topAlt,    phase);
    // Color bottomBg = ColorLerp(bottomBase, bottomAlt, phase);

    // DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(), topBg, bottomBg);

    const Theme& th = ThemeManager::current();
    DrawRectangleGradientV(0,0,GetScreenWidth(),GetScreenHeight(), th.bgTop, th.bgBottom);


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
        hudFontSize, th.gameText, TextAlignment::RIGHT
    );
    levelLabel.render(uiFont);

    const std::string movesText = "Moves: " + std::to_string(movesMade);
    const Label movesLabel(
        { screenW * 0.5f, 40.0f },
        movesText,
        hudFontSize, th.gameText, TextAlignment::CENTER
    );
    movesLabel.render(uiFont);
    optionsButton.render(uiFont);
    backButton.render(uiFont);
    restartButton.render(uiFont);

    // Draw options icon centered in the button
    Rectangle optionsBtnRect = optionsButton.getRect();
    float optionsIconX = optionsBtnRect.x + optionsBtnRect.width / 2.0f;
    float optionsIconY = optionsBtnRect.y + optionsBtnRect.height / 2.0f;
    optionsIcon.render(optionsIconX, optionsIconY, WHITE);

    // Draw back icon centered in the button
    Rectangle backBtnRect = backButton.getRect();
    float backIconX = backBtnRect.x + backBtnRect.width / 2.0f;
    float backIconY = backBtnRect.y + backBtnRect.height / 2.0f + 2.5f;
    backIcon.render(backIconX, backIconY, WHITE);

    // restart
    Rectangle restartBtnRect = restartButton.getRect();
    float restartIconX = restartBtnRect.x + restartBtnRect.width / 2.0f;
    float restartIconY = restartBtnRect.y + restartBtnRect.height / 2.0f;
    restartIcon.render(restartIconX, restartIconY, WHITE);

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
				// if (cellValue > 0) cellColor = colorForTileId(cellValue);
                // if (cellValue > 0) cellColor = themedColorForTileId(cellValue);
				// DrawRectangleRec(cellRect, cellColor);
                if (cellValue > 0) {
                    if (Texture2D* tex = themedTextureForTileId(cellValue)) {
                        Rectangle src = { 0, 0, (float)tex->width, (float)tex->height };
                        DrawTexturePro(*tex, src, cellRect, {0,0}, 0.0f, WHITE);
                    } else {
                        DrawRectangleRec(cellRect, themedColorForTileId(cellValue));
                    }
                } else {
                    DrawRectangleRec(cellRect, playableCellColor);
                }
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
		// Color pieceColor = colorForTileId(piece.tile.getId());
        Color pieceColor = themedColorForTileId(piece.tile.getId());
        Texture2D* tex = themedTextureForTileId(piece.tile.getId());

		for (auto off : piece.tile.getCells()) {
			auto roff = rotateOffset(off, piece.rotation);

            // Calculate screen x, y for this cell
			const float x = piece.position.x + static_cast<float>(roff.dc - minC) * cellSize;
			const float y = piece.position.y + static_cast<float>(roff.dr - minR) * cellSize;
			const Rectangle cellRect{ x, y, cellSize, cellSize };

			// DrawRectangleRec(cellRect, pieceColor);
			// DrawRectangleLinesEx(cellRect, 2.0f, gridLineColor);
                if (tex) {
                    Rectangle src = { 0, 0, (float)tex->width, (float)tex->height };
                    DrawTexturePro(*tex, src, cellRect, {0,0}, 0.0f, WHITE);
                } else {
                    DrawRectangleRec(cellRect, pieceColor);
                }
                DrawRectangleLinesEx(cellRect, 2.0f, gridLineColor);
            }
	}
}

void GameState::onExit() {
    UnloadFont(hudFont);
    for (auto &t : g_tileTextures) if (t.id != 0) UnloadTexture(t);
    g_tileTextures.clear();
    g_texThemeCache.clear();
}
