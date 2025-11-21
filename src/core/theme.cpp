/*
 * theme.cpp
 *
 *  Author:
 *
 *      Implementation of theme definitions
 */

#include "core/theme.h"
#include <vector>

static Color RGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a=255){ return Color{r,g,b,a}; }

static const std::vector<Theme> kThemes = [](){
    std::vector<Theme> v;

    // Classic (free, default)
    v.push_back(Theme{
        "classic","Classic",0,
        // First two values are a background gradient
        DARKBLUE, // top of background gradient
        SKYBLUE, // bot of background gradient

        // Second two values are the text colors of buttons and labels in most places
        RGBA(255,255,255), // default text/lobal letter colors
        RGBA(255,255,255), // default button text colors 

        // Special/random cases
        RGBA(255,255,255), // The colors of text labels specifically in GameState
        RGBA(255,255,255), // i forget, but this is also button text colors for some specific states
        RGBA(255,255,255), // The colors of text labels in levelCompletedState

        // colors for the button background
        RGBA(255,255,255, 33),  // idle background color of buttons
        RGBA(255,255,255,150),  // hover background color of buttons
        RGBA(200,200,200,180),  // active backtround color of buttons

        // Tile palette (piece colors used in GameState; index by tile id)
        { RGBA(255,0,0), RGBA(255,127,0), RGBA(255,255,0), RGBA(0,255,0),RGBA(0,0,255), RGBA(75,0,130), RGBA(148,0,211) },

        {}, // if textured tiles

        "src/resources/icons/star.fill.png", /* primaryIconPath (optional) */ 
        ThemeEffect::None                    /* effect (Snow/Mist/etc.) */
    });

    // Christmas
    v.push_back(Theme{
        "christmas","Christmas",1000,
        // RGBA(24,94,24), 
        // RGBA(11, 112, 3), 
        RGBA(12, 65, 8),
        // RGBA(12,48,12),
        RGBA(6, 61, 2),

        // RGBA(110, 0, 0, 200),
        // RGBA(237, 142, 142),
        RGBA(205, 92, 92),
        RGBA(237, 142, 142),
        

        // RGBA(235,255,235),
        // RGBA(235,255,235),
        // RGBA(235,255,235),
        RGBA(237, 142, 142),
        RGBA(237, 142, 142),
        RGBA(237, 142, 142),

        RGBA(0,120,0,220), RGBA(0,160,0,255), RGBA(0,90,0,255),

        // { RGBA(10,120,10), RGBA(180,18,4), RGBA(107,157,62), RGBA(150, 149, 148), RGBA(230,162,11), RGBA(0,160,0), RGBA(130,13,19), RGBA(44,62,20), RGBA(78,86,13), RGBA(111,55,31), RGBA(255,213,59), RGBA(200,0,0) },
        {},

        
        {
            "src/resources/tiles/christmas/snowflake.jpg",
            "src/resources/tiles/christmas/flower.jpg",
            "src/resources/tiles/christmas/circle.png",
            "src/resources/tiles/christmas/donut.jpg",
            "src/resources/tiles/christmas/bauble.jpg",
            "src/resources/tiles/christmas/wreath.jpg",
            "src/resources/tiles/christmas/firework.png",
            "src/resources/tiles/christmas/present.jpg"
        },

        "src/resources/icons/cookie.png", ThemeEffect::Snow
    });

    // Halloween
    v.push_back(Theme{
        "halloween","Halloween",300,
        // RGBA(130, 119, 109),
        RGBA(97, 91, 86),

        // RGBA(209, 128, 52),
        RGBA(191, 132, 78),

        // RGBA(255,210,160),
        RGBA(230, 200, 185),
        // RGBA(255,210,160),
        RGBA(230, 200, 185),

        RGBA(255,210,160),
        RGBA(255,210,160),
        RGBA(255,210,160),

        // RGBA(180,90,0,220), 
        RGBA(8,37,56,100),
        RGBA(2,15,26,255), 
        RGBA(0,0,0,255),

        { RGBA(143,59,0), RGBA(8,37,56), RGBA(60,30,0), RGBA(0, 0, 0), RGBA(179,71,0), RGBA(40,0,40), RGBA(120,60,0), RGBA(127,29,29), RGBA(26,46,26), RGBA(76,16,54), RGBA(90,0,90), RGBA(97,23,60) },

        {},

        "src/resources/icons/pumpkin_bat.png", ThemeEffect::None
    });

    // Minecraft
    v.push_back(Theme{
        "minecraft","Minecraft",600,
        RGBA(110,170,110), RGBA(60,110,60),
        RGBA(250,250,250),

        RGBA(250,250,250),
        RGBA(250,250,250),
        RGBA(250,250,250),
        RGBA(250,250,250),

        RGBA(90,140,90,220), RGBA(120,170,120,255), RGBA(70,110,70,255),

        { RGBA(127,178,56), RGBA(93,124,21), RGBA(0,124,0), RGBA(39,67,28), RGBA(146,108,77), RGBA(65,215,255), RGBA(247,233,163), RGBA(107,107,107), RGBA(99,73,43) },

        {
            "src/resources/tiles/minecraft/coal.png",
            "src/resources/tiles/minecraft/copper.png",
            "src/resources/tiles/minecraft/iron.png",
            "src/resources/tiles/minecraft/emerald.png",
            "src/resources/tiles/minecraft/gold.png",
            "src/resources/tiles/minecraft/redstone.png",
            "src/resources/tiles/minecraft/lapiz.png",
            "src/resources/tiles/minecraft/diamond.png"
        },

        "src/resources/icons/block.png", ThemeEffect::None
    });

    // Purple
    v.push_back(Theme{
        "purple","Purple",2,
        RGBA(80,40,120), RGBA(40,20,70),
        RGBA(245,235,255),

        RGBA(245,235,255),
        RGBA(245,235,255),
        RGBA(245,235,255),
        RGBA(245,235,255),

        RGBA(110,60,170,220), RGBA(140,90,200,255), RGBA(80,40,130,255),

        { RGBA(210,180,255), RGBA(170,140,220), RGBA(130,100,190), RGBA(90,60,150), RGBA(60,30,120), RGBA(40,20,80), RGBA(240,220,255) },

        {},

        "src/resources/icons/star.fill.png", ThemeEffect::None
    });

    // Black
    v.push_back(Theme{
        "black","Black",2,                                   
        RGBA(28,28,30), RGBA(5,5,6),                        
        RGBA(230,230,235),                                  
        RGBA(230,230,235), RGBA(230,230,235),               
        RGBA(230,230,235), RGBA(230,230,235),               
        RGBA(40,40,45,220), RGBA(60,60,70,255), RGBA(30,30,35,255), 
        { RGBA(170,170,175), RGBA(120,120,130), RGBA(90,90,100), RGBA(60,60,70), RGBA(40,40,45), RGBA(20,20,25) },  
        {},
        "src/resources/icons/star.fill.png", ThemeEffect::None
    });

    return v;
}();

namespace ThemeRegistry {
    const Theme& get(const std::string& id){
        for (auto& t : kThemes) if (t.id == id) return t;
        return kThemes.front();
    }
    const Theme& defaultTheme(){ return kThemes.front(); }
    const std::vector<Theme>& all(){ return kThemes; }
}
