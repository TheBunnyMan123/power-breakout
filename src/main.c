#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "raylib.h"
#include "raymath.h"
#include "brick.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define PADDLE_Y 140.0f

static float previous_paddle_position = 87.5f;
static float paddle_position = 87.5f;

static Brick bricks[32];

float paddle_speed = 1.5f;

void tick() {
   /* Movement, with room for linear interpolation */
   previous_paddle_position = paddle_position;
   if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
      paddle_position -= paddle_speed;
   } else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
      paddle_position += paddle_speed;
   }
   paddle_position = Clamp(paddle_position, 0.0f, 178.75f);
}

int main(int argc, char *argv[]) {
   bool game = true;
   int screen_width = 800;
   int screen_height = 600;
   float scale = (float) screen_width / 100.0f;
   
   int target_height = screen_height;
   const float ASPECT_RATIO = (float) screen_width / (float) screen_height;
   const Color BACKGROUND_COLOR = ColorFromHSV(0.0f, 0.0f, 0.025f);

   srand(2);
   InitWindow(800, 700, "Power Breakout");
   SetWindowState(FLAG_WINDOW_RESIZABLE);
   SetTargetFPS(120);

   load_brick_textures();
   Image paddle_img = LoadImage("assets/paddle.qoi");
   Texture2D paddle = LoadTextureFromImage(paddle_img);
   UnloadImage(paddle_img);
            
   for (int i = 0; i < 32; i++) {
      bricks[i] = create_brick((Vector2) 
                               {
                                  4.25f + ((float) (i % 8)) * 24.0f,
                                  4.25f + ((float) (i / 8)) * 15.0f
                               }, BRICK_NORMAL );
   }

   float time_since_last_tick = 0.0;
   while (!WindowShouldClose()) {
      screen_width = GetScreenWidth();
      screen_height = GetScreenHeight();

      target_height = round((float) screen_width / ASPECT_RATIO);
      if (target_height != screen_height) {
         screen_height = target_height;
         SetWindowSize(screen_width, screen_height);
      }

      scale = (float) screen_width / 200.0f;

      time_since_last_tick += GetFrameTime();

      while (time_since_last_tick >= (1.0f / 80.0f) && game) {
         tick();
         time_since_last_tick -= (1.0f / 80.0f);
      }

      BeginDrawing();
         ClearBackground(BLACK);
         DrawRectangle(0, 0, screen_width, screen_height, BACKGROUND_COLOR);
         
         if (game) {
            for (int i = 0; i < 32; i++) {
               if (!bricks[i].dead) {
                  draw_brick(bricks[i], scale);
               }
            }

            DrawTextureEx(paddle, (Vector2) { Lerp(previous_paddle_position, paddle_position, GetFrameTime()) * scale, PADDLE_Y * scale }, 0.0f, scale, WHITE);
         }
      EndDrawing();
   }

   CloseWindow();
   return 0;
}

