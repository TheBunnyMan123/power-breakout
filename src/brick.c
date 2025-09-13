#include <stdlib.h>
#include <stdbool.h>
#include "brick.h"
#include "raylib.h"
#include "raymath.h"

static Texture2D normal;

static Sound sound_hit;

static Color random_color() {
   int color = rand() % 5;

   switch (color) {
      case 0:
         return RED;
      case 1:
         return GREEN;
      case 2:
         return BLUE;
      case 3:
         return MAGENTA;
      case 4:
      default:
         return YELLOW;
   }
}

static Texture2D texture_from_type(BrickType type) {
   switch (type) {
      case BRICK_NORMAL:
      default:
         return normal;
   }
}

void load_brick_assets() {
   Image normal_img = LoadImage("assets/bricks/normal.qoi");
   normal = LoadTextureFromImage(normal_img);
   UnloadImage(normal_img);

   sound_hit = LoadSound("assets/audio/hit_brick.wav");
}

void draw_brick(Brick brick, float scale) {
   DrawTextureEx(texture_from_type(brick.type), Vector2Multiply(brick.position, (Vector2) { scale, scale }), 0.0f, scale * 0.9, brick.color);
}

void break_brick(Brick* brick) {
   brick->dead = true;
   switch (brick->type) {
      case BRICK_NORMAL:
      default:
         PlaySound(sound_hit);
         return;
   }
}

Brick create_brick(Vector2 position, BrickType type) {
   Brick new;

   new.position = position;
   new.type = type;
   new.color = random_color();
   new.dead = false;

   return new;
}

