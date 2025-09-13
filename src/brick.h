#ifndef POWERBREAKOUT_BRICK_H
#define POWERBREAKOUT_BRICK_H

#define BRICK_WIDTH 22.5f
#define BRICK_HEIGHT 13.5f

#include <stdbool.h>
#include "raylib.h"

typedef enum {
   BRICK_NORMAL,
   BRICK_EXPLOSIVE,
   BRICK_TYPE_LAST
} BrickType;

typedef struct {
   BrickType type;
   Vector2 position;
   Color color;
   bool dead;
} Brick;

void draw_brick(Brick brick, float scale);
void break_brick(Brick* brick, Brick bricks[32], bool no_default_sound);
void load_brick_assets();
Brick create_brick(Vector2 position, BrickType type);

#endif

