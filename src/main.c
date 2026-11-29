#include "raylib.h"
#include <stdio.h>
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
#include <rlgl.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
//values should be divisible by 16 and uneven
#define HEIGHT 976
#define WIDTH 1616

int lois_x = 0;
int lois_y = 16;

static char grid[HEIGHT/16][WIDTH/16];

static void generate(int x,int y){
	//directions
	int dirs[4][2] = {
		{0, -2}, /* Hoch */
		{2, 0},	 /* Rechts */
		{0, 2},	 /* Runter */
		{-2, 0}	 /* Links */
	};
	//randomize directions
	for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int tx = dirs[i][0], ty = dirs[i][1];
        dirs[i][0] = dirs[j][0]; dirs[i][1] = dirs[j][1];
        dirs[j][0] = tx;        dirs[j][1] = ty;
    }
	for (int i = 0; i < 4; i++) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];

        if (nx > 0 && nx < WIDTH/16 - 1 && ny > 0 && ny < HEIGHT/16 - 1 && grid[ny][nx] == '#') {
            grid[y + dirs[i][1] / 2][x + dirs[i][0] / 2] = ' ';
            grid[ny][nx] = ' ';
            generate(nx, ny);
        }
    }
}



int main ()
{

	srand((unsigned int)time(NULL));

    for (int y = 0; y < HEIGHT/16; y++) {
        for (int x = 0; x < WIDTH/16; x++) {
            grid[y][x] = '#';
        }
    }
	grid[1][1] = ' ';
    generate(1, 1);

	/* Eingang und Ausgang setzen */
    grid[1][0] = ' ';
    grid[HEIGHT/16 - 2][WIDTH/16 - 1] = ' ';

	for (int y = 0; y < HEIGHT/16; y++) {
        for (int x = 0; x < WIDTH/16; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }


	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	
	InitWindow(WIDTH,HEIGHT, "grünenschmalz");

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	// Load a texture from the resources directory
	Texture lois = LoadTexture("lois.png");
	Texture wall = LoadTexture("wall.png");

	// game loop
	while (!WindowShouldClose()) // run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		//win
		if(lois_y == (HEIGHT/16 - 2)*16 && lois_x == (WIDTH/16 - 1)*16){
			break;
		}

		// update
		if (IsKeyPressed(KEY_RIGHT))
		{
			if (grid[lois_y / 16][(lois_x / 16) + 1] != '#')
			{
				lois_x = trunc(fmin(lois_x + 16, WIDTH - 16));
			}
		}
		else if (IsKeyPressed(KEY_LEFT))
		{
			if (grid[lois_y / 16][(lois_x / 16) - 1] != '#')
			{
				lois_x = trunc(fmax(lois_x - 16, 0));
			}
		}
		else if (IsKeyPressed(KEY_UP))
		{
			if (grid[(lois_y / 16) - 1][lois_x / 16] != '#')
			{
				lois_y = trunc(fmax(lois_y - 16, 0));
			}
		}
		else if (IsKeyPressed(KEY_DOWN))
		{
			if (grid[(lois_y / 16) + 1][lois_x / 16] != '#')
			{
				lois_y = trunc(fmin(lois_y + 16, HEIGHT - 16));
			}
		}

		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(WHITE);

		// draw some text using the default font
		// DrawText("Hello Louis", 200,200,20,WHITE);

		// draw our texture to the screen

		DrawTexture(lois, lois_x, lois_y, WHITE);

		for (int y = 0; y < HEIGHT / 16; y++)
		{
			for (int x = 0; x < WIDTH / 16; x++)
			{
				if (grid[y][x] == '#')
				{
					DrawTexture(wall, x*16, y*16, WHITE);
				}
			}
		}

		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
	}

	// cleanup
	// unload our texture so it can be cleaned up
	UnloadTexture(lois);

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}

