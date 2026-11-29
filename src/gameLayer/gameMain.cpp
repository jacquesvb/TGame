#include <raylib.h>
#include "gameMain.h"
#include <asserts.h>
#include <assetManager.h>
#include <gameMap.h>
#include <helpers.h>
#include <raymath.h>
#include <worldGenerator.h>
#include <imgui.h>

struct GameData
{
    GameMap gameMap;
    Camera2D camera;
}gameData;

AssetManager assetManager;

bool initGame()
{

  assetManager.loadAll();

  generateWorld(gameData.gameMap);

  gameData.camera.target = {0.f, 0.f}; // center the 5-block diagonal in view
  gameData.camera.rotation = 0.0f;
  gameData.camera.zoom = 100.0f; // fit the diagonal in the default 800x450 window
  
  return true;
}

bool updateGame()
{
	float deltaTime = GetFrameTime();
	if (deltaTime > 1.f / 5) { deltaTime = 1 / 5.f; }

    gameData.camera.offset = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};

	ClearBackground({75, 75, 150, 255});

#pragma region camera movement

    static float CAMERA_SPEED = 10;
    if (IsKeyDown(KEY_LEFT)) gameData.camera.target.x -= 7.f * deltaTime;
    if (IsKeyDown(KEY_RIGHT)) gameData.camera.target.x += 7.f * deltaTime;
    if (IsKeyDown(KEY_UP)) gameData.camera.target.y -= 7.f * deltaTime;
    if (IsKeyDown(KEY_DOWN)) gameData.camera.target.y += 7.f * deltaTime;

#pragma endregion

    Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
    int blockX = (int)floor(worldPos.x);
    int blockY = (int)floor(worldPos.y);

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        auto b = gameData.gameMap.getBlockSafe(blockX, blockY);
        if (b)
        {
            *b = {};
        }
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        auto b = gameData.gameMap.getBlockSafe(blockX, blockY);
        if (b)
        {
            b->type = Block::gold;
        }
    }

#pragma region draw world

    BeginMode2D(gameData.camera);

    Vector2 topLeftView = GetScreenToWorld2D({0, 0}, gameData.camera);
    Vector2 bottomRightView = GetScreenToWorld2D({(float)GetScreenWidth(), (float)GetScreenHeight()}, gameData.camera);

    int startXView = (int)floorf(topLeftView.x - 1);
    int endXView = (int)ceilf(bottomRightView.x + 1);
    int startYView = (int)floorf(topLeftView.y - 1);
    int endYView = (int)ceilf(bottomRightView.y + 1);

    startXView = Clamp(startXView, 0, gameData.gameMap.w - 1);
    endXView = Clamp(endXView, 0, gameData.gameMap.w - 1);

    startYView = Clamp(startYView, 0, gameData.gameMap.w - 1);
    endYView = Clamp(endYView, 0, gameData.gameMap.h - 1);

    for (int y = startYView; y < endYView; y++)
    {
        for (int x = startXView; x < endXView; x++)
        {
            auto &b = gameData.gameMap.getBlockUnsafe(x, y);

            if (b.type != Block::air)
            {
                DrawTexturePro(
                    assetManager.textures,
                    getTextureAtlas(b.type, 0, 32, 32), // source
                    {(float)x, (float)y, 1, 1}, // dest
                    {0, 0}, // origin (top-left corner)
                    0.0f, // rotation
                    WHITE // tint
                );
            }
        }
        // Draw selected block
        DrawTexturePro(
            assetManager.frame,
            {0, 0, (float)assetManager.frame.width, (float)assetManager.frame.height}, // source
            {(float)blockX, (float)blockY, 1, 1}, // dest
            {0, 0}, // origin (top-left corner)
            0.0f, // rotation
            WHITE // tint
        );
    }

    EndMode2D();

    ImGui::Begin("Game control");

    ImGui::SliderFloat("Camera zoom:", &gameData.camera.zoom, 10, 150);
    ImGui::SliderFloat("Camera speed:", &CAMERA_SPEED, 5, 30);

    ImGui::End();

#pragma endregion

    DrawFPS(10, 10);
    
	return true;
}

void closeGame()
{
}
