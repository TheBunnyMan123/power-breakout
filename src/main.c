#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#include "raylib.h"
#include "raymath.h"
#include "brick.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define BALL_COLLIDING_WITH_BRICK(brick) \
         (((brick).position.x - 1.0f) < ball_position.x \
      && ball_position.x < ((brick).position.x + BRICK_WIDTH + 1.0f) \
      && ((brick).position.y - 1.0f) < ball_position.y \
      && ball_position.y < ((brick).position.y + BRICK_HEIGHT + 1.0f))

#define PADDLE_Y 140.0f
#define PADDLE_WIDTH 21.0f
   
static Sound wall_hit;

static float previous_paddle_position = 87.5f;
static float paddle_position = 87.5f;
static Vector2 previous_ball_position = { 87.5f, 130.0f };
static Vector2 ball_position = { 87.5f, 130.0f };
static Vector2 ball_direction = { 1.0f, -1.0f };
static int current_round = 1;
static bool regenerate_bricks_next_tick = true;
static bool game = false;

static Brick bricks[32];

float paddle_speed = 1.5f;
float ticks_per_second = 80.0f;

void regenerate_bricks(int SPECIAL_CHANCE) {
   for (int i = 0; i < 32; i++) {
      BrickType type = BRICK_NORMAL;
      if (rand() % 100 < SPECIAL_CHANCE) {
         type = (BrickType) (rand() % BRICK_TYPE_LAST);
      }

      bricks[i] = create_brick((Vector2) 
                               {
                                  4.25f + ((float) (i % 8)) * (BRICK_WIDTH + 1.5f),
                                  4.25f + ((float) (i / 8)) * (BRICK_HEIGHT + 1.5f)
                               }, type );
   }
}

void tick() {
   if (regenerate_bricks_next_tick && ball_position.y > 100.0f) {
      regenerate_bricks(((int) pow(current_round + 5, 2)) / 4);
      current_round++;
      regenerate_bricks_next_tick = false;
   }
   
   /* Movement, with room for linear interpolation */
   previous_paddle_position = paddle_position;
   if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
      paddle_position -= paddle_speed;
   } else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
      paddle_position += paddle_speed;
   }
   paddle_position = Clamp(paddle_position, 0.0f, 178.75f);
   #ifdef DEMO_BUILD
      paddle_position = ball_position.x - PADDLE_WIDTH / 2.0f;
   #endif

   for (int i = 0; i < 32; i++) {
      if (bricks[i].dead) { continue; }

      if (BALL_COLLIDING_WITH_BRICK(bricks[i])) {
         break_brick(&(bricks[i]), bricks, false);
         ball_position.y -= ball_direction.y;
         if (!BALL_COLLIDING_WITH_BRICK(bricks[i])) {
            ball_direction.y *= -1.0f;
         }

         if (BALL_COLLIDING_WITH_BRICK(bricks[i])) {
            if (ball_direction.x > 0) {
               ball_direction.x = -1.0f;
            } else {
               ball_direction.x = 1.0f;
            }
         }
         ball_position.y += ball_direction.y;
      }
   }

   if (ball_position.x < 1.0f) {
      PlaySound(wall_hit);
      ball_direction.x = 1.0f;
   }
   if (ball_position.x > 199.0f) {
      PlaySound(wall_hit);
      ball_direction.x = -1.0f;
   }
   if (ball_position.y < 1.0f) {
      PlaySound(wall_hit);
      ball_direction.y = 1.0f;
   }

   if (ball_position.y > PADDLE_Y && ball_position.y < PADDLE_Y + 3.0f && paddle_position < ball_position.x
       && ball_position.x < (paddle_position + PADDLE_WIDTH)) {
      ball_direction.y *= -1.0f;
      
      #ifndef DEMO_BUILD
         ball_direction.x = (ball_position.x - paddle_position - (PADDLE_WIDTH / 2.0f)) / (PADDLE_WIDTH / 2.25f);
      #endif

      PlaySound(wall_hit);
   }

   if (ball_position.y > 150.0f) {
      previous_paddle_position = 87.5f;
      paddle_position = 87.5f;
      previous_ball_position = (Vector2) { 87.5f, 130.0f };
      ball_position = (Vector2) { 87.5f, 130.0f };
      ball_direction = (Vector2) { 1.0f, -1.0f };
      current_round = 1;
      regenerate_bricks_next_tick = true;
      ticks_per_second = 80.0f;
      paddle_speed = 1.5f;
      game = false;
      srand(time(NULL));
   }

   previous_ball_position.x = ball_position.x;
   previous_ball_position.y = ball_position.y;
   ball_position.x += ball_direction.x;
   ball_position.y += ball_direction.y;
}

int main(int argc, char *argv[]) {
   srand(time(NULL));
   
   int screen_width = 800;
   int screen_height = 600;
   float scale = (float) screen_width / 100.0f;
   
   int target_height = screen_height;
   const float ASPECT_RATIO = (float) screen_width / (float) screen_height;
   const Color BACKGROUND_COLOR_BOTTOM = ColorFromHSV(286.0f, 1.0f, 0.5f);
   const Color BACKGROUND_COLOR_TOP = ColorFromHSV(273.0f, 1.0f, 0.3f);

   InitWindow(800, 700, "Power Breakout");
   SetWindowState(FLAG_WINDOW_RESIZABLE);
   SetTargetFPS(120);
   InitAudioDevice();

   load_brick_assets();
   Image paddle_img = LoadImage("assets/paddle.qoi");
   Texture2D paddle = LoadTextureFromImage(paddle_img);
   UnloadImage(paddle_img);

   Image title_img = LoadImage("assets/title.qoi");
   Texture2D title_tex = LoadTextureFromImage(title_img);
   UnloadImage(title_img);

   Image start_img = LoadImage("assets/z-start.qoi");
   Texture2D start_tex = LoadTextureFromImage(start_img);
   UnloadImage(start_img);

   wall_hit = LoadSound("assets/audio/hit_wall.wav");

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

      BeginDrawing();
         ClearBackground(BLACK);
         DrawRectangleGradientV(0, 0, screen_width, screen_height, BACKGROUND_COLOR_BOTTOM, BACKGROUND_COLOR_TOP);
         #ifdef DEMO_BUILD
            DrawText("DEMO BUILD", 5, 5, 5 * scale, WHITE);
         #endif

         if (game) {
            time_since_last_tick += GetFrameTime();

            while (time_since_last_tick >= (1.0f / ticks_per_second) && game) {
               tick();
               time_since_last_tick -= (1.0f / ticks_per_second);
            }

            int dead = 0;
            for (int i = 0; i < 32; i++) {
               if (!bricks[i].dead) {
                  draw_brick(bricks[i], scale);
               } else {
                  dead++;
               }
            }

            if (dead >= 32) {
               regenerate_bricks_next_tick = true;
            }

            float frame_time = GetFrameTime();
            DrawRectangle(
                  round(Lerp(
                        (previous_ball_position.x - 1.0f) * scale,
                        (ball_position.x - 1.0f) * scale,
                        frame_time
                  )), round(Lerp(
                        (previous_ball_position.y - 1.0f) * scale,
                        (ball_position.y - 1.0f) * scale,
                        frame_time
                  )), scale * 3.0f, scale * 3.0f, WHITE);
            DrawTextureEx(paddle,
                  (Vector2) {
                     Lerp(previous_paddle_position, paddle_position, frame_time)
                        * scale, PADDLE_Y * scale },
                  0.0f, scale, WHITE);
         } else {
            DrawTextureEx(title_tex, (Vector2) { 9.0f * scale, 10.0f * scale }, 0.0f, scale * 2.5, WHITE);
            DrawTextureEx(start_tex, (Vector2) { 29.0f * scale, 100.0f * scale }, 0.0f, scale * 2, WHITE);

            if (IsKeyDown(KEY_ENTER) || IsKeyDown(KEY_Z)) {
               game = true;
            }
         }
      EndDrawing();
   }

   CloseAudioDevice();
   CloseWindow();
   return 0;
}

