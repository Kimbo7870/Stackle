/*
 * Snow.h
 *
 *  Author:
 *
 *      Particle system for rendering falling snow effect.
 *      - manages snow flake positions, velocities, and rendering
 */

// NEW CODE //
#ifndef SRC_APP_UI_SNOW_H_
#define SRC_APP_UI_SNOW_H_

#include "raylib.h"
#include <vector>

struct SnowFlake { Vector2 p; float v; float r; }; ///

class Snow { ///
public:
    void init(int count){ flakes.clear(); flakes.reserve(count);
        for(int i=0;i<count;++i){ SnowFlake s; s.p={ (float)GetRandomValue(0,GetScreenWidth()), (float)GetRandomValue(-GetScreenHeight(),0)}; s.v=(float)GetRandomValue(20,60); s.r=(float)GetRandomValue(1,3); flakes.push_back(s);} }
    void update(float dt){ for(auto& f:flakes){ f.p.y += f.v*dt; if(f.p.y>GetScreenHeight()){ f.p.y = -f.r*10; f.p.x = (float)GetRandomValue(0,GetScreenWidth()); } } }
    void draw() const { for(auto& f:flakes){ DrawCircleV(f.p,(float)f.r,WHITE); } }
private:
    std::vector<SnowFlake> flakes; ///
};

#endif
