#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "src/raygui.h"
#include <raymath.h>
#include <string>
#include <cmath>
#include <algorithm>
#include <iostream>
#include "src/Keys.h"

int main() {
    InitAudioDevice();
    SetTargetFPS(165);

    const int screenW = 1920;
    const int screenH = 1080;
    InitWindow(screenW, screenH, "Keyboard Visualizer (raylib)");

    KeyboardVisualizer kb(screenW, screenH);

    while (!WindowShouldClose())
    {
        kb.Update();
        BeginDrawing();
        ClearBackground(Color{ 20, 22, 25, 255 }); // dark background to make keys pop

        DrawText("On-screen Keyboard - press any letter or number", 24, 18, 28, Color{ 220,220,220,255 });

        kb.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}