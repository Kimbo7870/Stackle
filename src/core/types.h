/*
 * types.h
 *
 *  Author:
 *
 *      Core data structures used throughout the game.
 *      - Pos: Grid position (row, col) on the board
 *      - CellOffset: Relative position offset from an anchor point
 */

#pragma once

struct Pos { int r; int c; }; // grid position (row, col) on board

struct CellOffset { int dr; int dc; }; // list of (r, c) differences from "anchor" position
