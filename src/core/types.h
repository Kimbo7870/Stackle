#pragma once

struct Pos { int r; int c; }; // grid position (row, col) on board

struct CellOffset { int dr; int dc; }; // list of (r, c) differences from "anchor" position
