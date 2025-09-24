#include "raylib.h"

#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

#define BULLET_WIDTH 10
#define BULLET_HEIGHT 5
#define BULLET_SPEED 10

#define MAX_BULLETS 50

typedef struct {
    Texture texture;
    int speed;
	Vector2 pos;
	Vector2 vel;
	int numFrames;
	int currentFrame;
	Rectangle drawSource;
	Rectangle drawDest;
	bool flip;
	bool running;
} Player;

typedef struct Bullet {
    Rectangle rect;
    Vector2 speed;
    bool active;
} Bullet;

int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(1280, 800, "Whee");
	InitAudioDevice();

	SearchAndSetResourceDir("resources");

	Sound wav = LoadSound("bubble_sound.wav");
	Texture terrain_grass_block_top_left = LoadTexture("Sprites/Tiles/Default/terrain_grass_block_top_left.png");
	Texture terrain_grass_block_top = LoadTexture("Sprites/Tiles/Default/terrain_grass_block_top.png");
	Texture terrain_grass_block_top_right = LoadTexture("Sprites/Tiles/Default/terrain_grass_block_top_right.png");

	Texture player_idle = LoadTexture("cat.png");

	Player player;
	player.texture = player_idle;
	player.speed = 0;
	player.pos.x = 200;
	player.pos.y = 500;
	player.numFrames = 4;
	player.flip = false;
	player.running = false;

	float playerFrameTimer = 0.0f;
	float playerFrameLength = 0.1f;

	int jumps = 0;

	Bullet bullets[MAX_BULLETS] = { 0 };
    int bulletsCount = 0;

	Camera2D camera = { 0 };
    camera.zoom = 1.0f;
    camera.offset = (Vector2){ GetScreenWidth() / 2, GetScreenHeight() / 2 };
    camera.target = (Vector2){ player.pos.x + 32 / 2, player.pos.y + 32 / 2 };
    camera.rotation = 0.0f;

	while (!WindowShouldClose())
	{
		camera.target = (Vector2){ player.pos.x + 32 / 2, player.pos.y + 32 / 2 };

		BeginDrawing();
		BeginMode2D(camera);
		ClearBackground(BLACK);
		float dt = GetFrameTime();

		// int playerWidth = player.texture.width;
		// int playerHeight = player.texture.height;
		playerFrameTimer += dt;
		if (player.running) {
			if (playerFrameTimer >= playerFrameLength) {
				player.currentFrame += 1;
				if (player.currentFrame == player.numFrames) player.currentFrame = 0;
				playerFrameTimer = 0;
			}
		} else {
			player.currentFrame = 3;
		}

		player.drawSource.x = player.currentFrame * player.texture.width / player.numFrames;
		player.drawSource.y = 0;
		player.drawSource.width = player.texture.width / player.numFrames;
		player.drawSource.height = player.texture.height;

		if (player.flip) {
			player.drawSource.width = -player.drawSource.width;
		}

		player.drawDest.x = player.pos.x;
		player.drawDest.y = player.pos.y;
		player.drawDest.width = player.texture.width * 2 / player.numFrames;
		player.drawDest.height = player.texture.height * 2;


		DrawTexturePro(player.texture, player.drawSource, player.drawDest, (struct Vector2){0,0}, 0, WHITE);

		// terrain
		DrawTexture(terrain_grass_block_top_left, 64, 700, WHITE);
		for (int i=0;i<=100;i++){
			if (i==100) {
				DrawTexture(terrain_grass_block_top_right, 128+i*64, 700, WHITE);
			} else {
				DrawTexture(terrain_grass_block_top, 128+i*64, 700, WHITE);
			}
		}

		DrawText(TextFormat("%f", player.pos.x), 500,0,20, WHITE);
		DrawText(TextFormat("%f", player.pos.y), 500,40,20, WHITE);
		// control
		if ( IsKeyDown (KEY_RIGHT)) {
			player.vel.x = 400;
			player.flip = false;
			player.running = true;
		} else if ( IsKeyDown (KEY_LEFT)) {
			player.vel.x = -400;
			player.flip = true;
			player.running = true;
		}
		else {
			player.vel.x = 0;
			player.running = false;
		}
		// Shooting
        if (IsKeyPressed(KEY_Z)) {
            bullets[bulletsCount].rect = (Rectangle){ player.drawDest.x + player.drawDest.width, player.drawDest.y + player.drawDest.height / 2, BULLET_WIDTH, BULLET_HEIGHT };
            bullets[bulletsCount].speed = (Vector2){ BULLET_SPEED, 0 };
            bullets[bulletsCount].active = true;
            bulletsCount++;
            if (bulletsCount >= MAX_BULLETS) bulletsCount = 0;
        }

        // Update bullets
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (bullets[i].active) {
                bullets[i].rect.x += bullets[i].speed.x;
                if (bullets[i].rect.x > camera.target.x * 2) bullets[i].active = false;
            }
        }

		player.vel.y += 2000 * dt;

		player.pos.x += player.vel.x * dt;
		player.pos.y += player.vel.y * dt;
		if (player.pos.y >= 636) {
			player.pos.y = 636;
			jumps = 0;
		}


		if ( IsKeyPressed (KEY_SPACE)) {
			if (jumps < 2) {
				player.vel.y = -600;
				jumps += 1;
			}
			player.running = false;
		}

		 // Draw bullets
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (bullets[i].active) DrawRectangleRec(bullets[i].rect, RED);
        }


		// DrawFPS(0,0);
		EndMode2D();
		EndDrawing();
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
