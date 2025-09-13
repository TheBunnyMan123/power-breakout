#ifndef POWERBREAKOUT_BRICK_H
#define POWERBREAKOUT_BRICK_H

#include <stdbool.h>
#include "raylib.h"

typedef enum {
   BRICK_NORMAL,
   BRICK_TYPE_LAST
} BrickType;

typedef struct {
   BrickType type;
   Vector2 position;
   Color color;
   bool dead;
} Brick;

void draw_brick(Brick brick, float scale);
void break_brick(Brick brick);
void load_brick_textures();
Brick create_brick(Vector2 position, BrickType type);

#endif

