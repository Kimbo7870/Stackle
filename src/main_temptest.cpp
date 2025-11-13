// #include <iostream>
// #include "core/level.h"
// #include "core/board.h"
// #include "core/tile.h"

// int main() {
//     try {
//         auto L = LevelLoader::fromFile("src/levels/exampleLevel.json");
//         std::cout << "Loaded level: " << L.name << " (" << L.rows << "x" << L.cols << ")\n";

//         Board B{L};
//         int playable=0; for (auto v : L.boardMask) if (v==1) ++playable;
//         std::cout << "Playable cells: " << playable << "\n";

//         if (!L.pieces.empty()) {
//             const auto& p = L.pieces[0];
//             Tile t{p.id, p.cells};
//             Pos anchor{0,0};
//             int rot = 0;

//             bool ok = B.canPlace(t, anchor, rot);
//             std::cout << "canPlace piece#" << p.id << " at (0,0) rot0: " << (ok?"yes":"no") << "\n";
//             if (ok) {
//                 B.place(t, anchor, rot, p.id);
//                 std::cout << "placed. isSolved? " << (B.isSolved()?"yes":"no") << "\n";
//                 B.remove(t, anchor, rot);
//                 std::cout << "removed.\n";
//             }
//         }
//         return 0;
//     } catch (const std::exception& e) {
//         std::cerr << "ERROR: " << e.what() << "\n";
//         return 1;
//     }
// }
