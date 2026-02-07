/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/
#include <vector>
#include "raylib.h"
#include <iostream>
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
#include "Entity.h"
#include "Player.h"


int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	//SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

    //--------------------------------------------------------------------------------------
    const int screenWidth = 1280;
    const int screenHeight = 800;
    const int floorHeight = 100;
    const int playAreaHeight = screenHeight - floorHeight;
    const int playerHeight = 100;
    const int playerWidth = 50;
    int score = 0;
    const float middleHeight = screenHeight / 2 - playerHeight /2 - floorHeight/2;
    const float middleWidth = screenWidth/2 - playerWidth/2;
    const float speed = 5.0f;
    const float jumpHeight = 20.0f;
    Vector2 playerPosition = { (float)middleWidth, (float)middleHeight};
    int ticks_on_ground = 0;
    int player__vertical_velocity = 0;
    float player_vertical_acceleration = 0; // should be 0 when colliding with ground 9.8 otherwise?
    int num_coins = 0;
    InitWindow(screenWidth, screenHeight, "Epic ah game");
    SetTargetFPS(60);  

    Player p = Player(middleWidth, middleHeight, playerWidth, playerHeight);

    Rectangle Player = {playerPosition.x, playerPosition.y, playerWidth, playerHeight};
    Rectangle Coin = {(float)GetRandomValue(0, screenWidth - 50), 500, 50, 50};

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	
	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
    if (IsKeyDown(KEY_A)) p.moveLeft();
    if (IsKeyDown(KEY_D)) p.moveRight();
    if (IsKeyDown(KEY_SPACE)) {
      p.handleJump(playAreaHeight);
    }
    p.handleGravity(playAreaHeight);

    
    if (CheckCollisionRecs(Player, Coin)) {
      score++;
      std::cout << score << "SCORE" << std::endl;
      Coin.x = (float)GetRandomValue(0, screenWidth - 50);
    }

		// drawing
    BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(SKYBLUE);

    DrawText(TextFormat("Score: %d", score), 25, 25, 32, WHITE);   

		// draw player
    DrawRectangle(p.x, p.y, p.width, p.height, RED);
    //draw floor
		DrawRectangle(0,screenHeight - floorHeight, screenWidth, floorHeight, GREEN);
 

    //coin jawn
    DrawRectangleRec(Coin, YELLOW);
  


		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
	}

	// cleanup
	// unload our texture so it can be cleaned up
	//UnloadTexture(wabbit);

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
