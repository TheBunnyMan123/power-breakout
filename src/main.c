#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "raylib.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define PADDLE_Y 82.0f

int main(int argc, char *argv[]) {
   bool game = true;
   int screen_width = 800;
   int screen_height = 700;
   float scale = (float) screen_width / 100.0;
   
   int target_height = screen_height;
   const float ASPECT_RATIO = (float) screen_width / (float) screen_height;

   InitWindow(800, 700, "Power Breakout");
   SetWindowState(FLAG_WINDOW_RESIZABLE);
   SetTargetFPS(60);

   Image paddle_img = LoadImage("assets/paddle.qoi");
   Texture2D paddle = LoadTextureFromImage(paddle_img);
   Vector2 paddle_position = { 100.0, 665.0 };
   UnloadImage(paddle_img);

   float time_since_last_tick = 0.0;
   while (!WindowShouldClose()) {
      screen_width = GetScreenWidth();
      screen_height = GetScreenHeight();

      target_height = round((float) screen_width / ASPECT_RATIO);
      if (target_height != screen_height) {
         screen_height = target_height;
         SetWindowSize(screen_width, screen_height);
      }

      scale = (float) screen_width / 100.0;

      time_since_last_tick += GetFrameTime();
      paddle_position.x = GetMousePosition().x - (7.5 * scale);
      paddle_position.y = PADDLE_Y * scale;

      BeginDrawing();
         ClearBackground(BLACK);
         
         if (game) {
            DrawTextureEx(paddle, paddle_position, 0.0, scale, WHITE);
         }
      EndDrawing();
   }

   CloseWindow();
   return 0;
}

