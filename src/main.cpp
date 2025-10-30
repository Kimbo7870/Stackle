#include "raylib.h"
#include "app/ui/components/Button.h"

struct BlurEffect {
    Shader shader;
    RenderTexture2D sceneTexture;
    RenderTexture2D pingpongTarget;
    RenderTexture2D blurTarget;
    int horizontalLoc;
    int viewSizeLoc;
};

BlurEffect LoadBlurEffect(int width, int height, const char* shaderPath) {
    BlurEffect effect;
    effect.shader = LoadShader(0, shaderPath);
    effect.sceneTexture = LoadRenderTexture(width, height);
    effect.pingpongTarget = LoadRenderTexture(width, height);
    effect.blurTarget = LoadRenderTexture(width, height);
    effect.horizontalLoc = GetShaderLocation(effect.shader, "horizontal");
    effect.viewSizeLoc = GetShaderLocation(effect.shader, "viewSize");
    return effect;
}

void UnloadBlurEffect(BlurEffect effect) {
    UnloadShader(effect.shader);
    UnloadRenderTexture(effect.sceneTexture);
    UnloadRenderTexture(effect.pingpongTarget);
    UnloadRenderTexture(effect.blurTarget);
}

void ApplyBlur(BlurEffect& effect) {
    int screenWidth = effect.sceneTexture.texture.width;
    int screenHeight = effect.sceneTexture.texture.height;
    int horizontal = 1;

    SetShaderValue(effect.shader, effect.viewSizeLoc, (float[2]){(float)screenWidth, (float)screenHeight}, SHADER_UNIFORM_VEC2);

    // Pass 1: Horizontal Blur
    BeginTextureMode(effect.pingpongTarget);
        ClearBackground(BLANK);
        BeginShaderMode(effect.shader);
            SetShaderValue(effect.shader, effect.horizontalLoc, &horizontal, SHADER_UNIFORM_INT);
            DrawTextureRec(effect.sceneTexture.texture, {0, 0, (float)screenWidth, (float)-screenHeight}, {0, 0}, WHITE);
        EndShaderMode();
    EndTextureMode();

    // Pass 2: Vertical Blur
    horizontal = 0;
    BeginTextureMode(effect.blurTarget);
        ClearBackground(BLANK);
        BeginShaderMode(effect.shader);
            SetShaderValue(effect.shader, effect.horizontalLoc, &horizontal, SHADER_UNIFORM_INT);
            DrawTexture(effect.pingpongTarget.texture, 0, 0, WHITE);
        EndShaderMode();
    EndTextureMode();
}

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "UI Button Test");
    SetTargetFPS(60);

    BlurEffect blurEffect = LoadBlurEffect(screenWidth, screenHeight, "src/resources/shaders/blur.fs");

    app::ui::Button btn(300.0f, 250.0f, 200.0f, 60.0f, "Glass Button", nullptr);

    while (!WindowShouldClose()) {
        btn.update();

        BeginTextureMode(blurEffect.sceneTexture);
            ClearBackground(DARKBLUE);
            DrawCircle(300, 250, 50, BLUE);
            DrawRectangle(450, 230, 100, 100, RED);
        EndTextureMode();

        ApplyBlur(blurEffect);

        BeginDrawing();
            ClearBackground(RAYWHITE);
            
            // 1. Draw the original scene (flipped to be correct)
            DrawTextureRec(blurEffect.sceneTexture.texture, {0, 0, (float)screenWidth, (float)-screenHeight}, {0, 0}, WHITE);

            // 2. Draw the blurred texture clipped to the button's area
            Rectangle buttonRect = btn.getRect();
            DrawTextureRec(blurEffect.blurTarget.texture, buttonRect, {buttonRect.x, buttonRect.y}, WHITE);

            // 3. Draw the button UI on top
            btn.render(); 
        EndDrawing();
    }

    // --- Unload Resources ---
    UnloadBlurEffect(blurEffect);
    CloseWindow();
    return 0;
}