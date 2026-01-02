#include "raylib.h"
#include <math.h>
#include <stdio.h>


#define MAP_WIDTH 24
#define MAP_HEIGHT 24
#define TILE_SIZE 20

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600


typedef struct {
    float x;
    float y;
} Vector2f;

typedef struct {
    Vector2f pos;      
    Vector2f dir;      
    Vector2f plane;    
} Player;


int world_map[MAP_WIDTH][MAP_HEIGHT] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};


void InitPlayer(Player* player) {
    player->pos.x = 12.0f;
    player->pos.y = 12.0f;

    player->dir.x = 1.0f;
    player->dir.y = 0.0f;

    player->plane.x = 0.0f;
    player->plane.y = 0.66f;
}


void UpdatePlayer(Player* player, float dt) {
    float moveSpeed = 3.0f * dt;
    float rotSpeed  = 2.0f * dt;

    
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
        float nx = player->pos.x + player->dir.x * moveSpeed;
        float ny = player->pos.y + player->dir.y * moveSpeed;

        if (world_map[(int)nx][(int)ny] == 0) {
            player->pos.x = nx;
            player->pos.y = ny;
        }
    }

    
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
        float nx = player->pos.x - player->dir.x * moveSpeed;
        float ny = player->pos.y - player->dir.y * moveSpeed;

        if (world_map[(int)nx][(int)ny] == 0) {
            player->pos.x = nx;
            player->pos.y = ny;
        }
    }

   
    if (IsKeyDown(KEY_D)) {
        float px = -player->dir.y;
        float py =  player->dir.x;

        float nx = player->pos.x + px * moveSpeed;
        float ny = player->pos.y + py * moveSpeed;

        if (world_map[(int)nx][(int)ny] == 0) {
            player->pos.x = nx;
            player->pos.y = ny;
        }
    }

    
    if (IsKeyDown(KEY_A)) {
        float px =  player->dir.y;
        float py = -player->dir.x;

        float nx = player->pos.x + px * moveSpeed;
        float ny = player->pos.y + py * moveSpeed;

        if (world_map[(int)nx][(int)ny] == 0) {
            player->pos.x = nx;
            player->pos.y = ny;
        }
    }

    
    if (IsKeyDown(KEY_RIGHT)) {
        float cosR = cosf(-rotSpeed);
        float sinR = sinf(-rotSpeed);

        float oldDirX = player->dir.x;
        player->dir.x = player->dir.x * cosR - player->dir.y * sinR;
        player->dir.y = oldDirX * sinR + player->dir.y * cosR;

        float oldPlaneX = player->plane.x;
        player->plane.x = player->plane.x * cosR - player->plane.y * sinR;
        player->plane.y = oldPlaneX * sinR + player->plane.y * cosR;
    }

    
    if (IsKeyDown(KEY_LEFT)) {
        float cosR = cosf(rotSpeed);
        float sinR = sinf(rotSpeed);

        float oldDirX = player->dir.x;
        player->dir.x = player->dir.x * cosR - player->dir.y * sinR;
        player->dir.y = oldDirX * sinR + player->dir.y * cosR;

        float oldPlaneX = player->plane.x;
        player->plane.x = player->plane.x * cosR - player->plane.y * sinR;
        player->plane.y = oldPlaneX * sinR + player->plane.y * cosR;
    }
}


void DrawMap(Player* player) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            Color c = (world_map[x][y] > 0) ? LIGHTGRAY : BLACK;
            DrawRectangle(x * TILE_SIZE, y * TILE_SIZE,
                          TILE_SIZE, TILE_SIZE, c);
            DrawRectangleLines(x * TILE_SIZE, y * TILE_SIZE,
                               TILE_SIZE, TILE_SIZE, DARKGRAY);
        }
    }

    int px = (int)(player->pos.x * TILE_SIZE);
    int py = (int)(player->pos.y * TILE_SIZE);

    DrawCircle(px, py, 5, RED);
    DrawLine(px, py,
             px + (int)(player->dir.x * 20),
             py + (int)(player->dir.y * 20),
             RED);
}


int main(void) {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Raycaster - Phase 1 (2D)");
    SetTargetFPS(60);

    Player player;
    InitPlayer(&player);

    while (!WindowShouldClose()) {
        UpdatePlayer(&player, GetFrameTime());

        BeginDrawing();
        ClearBackground(DARKGRAY);

        DrawMap(&player);

        
        DrawRectangle(5, 5, 360, 120, Fade(BLACK, 0.65f));
        DrawText("Phase 1: 2D Movement & Collision", 15, 15, 24, ORANGE);
        DrawText("WASD / UP-DOWN : Move", 15, 50, 18, RAYWHITE);
        DrawText("LEFT-RIGHT : Rotate", 15, 70, 18, RAYWHITE);

        DrawText(TextFormat("Pos: (%.2f , %.2f)", player.pos.x, player.pos.y),
                 15, 90, 18, GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}