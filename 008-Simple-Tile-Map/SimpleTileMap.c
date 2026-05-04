#include <raylib.h> 
#include <stdio.h> 

// Define a Tile structure
typedef struct{
    Rectangle rec; // Rectangle representing tile position and size
    int type;      // Type of tile (0,1,2,3)
}Tile;

// Tile and map constants
#define TILE_SIZE 30 
#define MAP_WIDTH 5
#define MAP_HEIGHT 5

Tile tmap[MAP_HEIGHT][MAP_WIDTH]; // Array to store Tile info
int map[MAP_HEIGHT][MAP_WIDTH] = { // Initial layout of the map
    {1,1,1,1,1},
    {1,0,0,0,2},
    {1,0,1,0,1},
    {1,0,0,0,3},
    {1,1,1,1,1},
};

int main(){

    InitWindow(500, 500, "raylib"); // Create a window 500x500
    SetTargetFPS(60);                // Set frame rate to 60 FPS

    Rectangle robot = { 45, 105, 10 ,10 }; // Player/robot rectangle

    while(!WindowShouldClose()){ // Main game loop
        if(IsKeyPressed(KEY_Q)){break;}   // Exit loop if Q is pressed

        Vector2 mouse = GetMousePosition(); // Get mouse position

        BeginDrawing();
        ClearBackground(BLACK); // Clear screen to black

        // Loop through each tile in the map
        for(int i = 0; i< MAP_HEIGHT; i++){
            for(int ii = 0; ii< MAP_WIDTH; ii++){
                // Rectangle used for drawing tile
                Rectangle tileRect = { ii * TILE_SIZE, i * TILE_SIZE, TILE_SIZE, TILE_SIZE };

                // Update the Tile struct with position and size
                tmap[i][ii].rec.x = ii * TILE_SIZE;
                tmap[i][ii].rec.y = i * TILE_SIZE;
                tmap[i][ii].rec.width = TILE_SIZE;
                tmap[i][ii].rec.height = TILE_SIZE;

                // Draw tile based on type and update tmap type
                if(map[i][ii] == 0){
                    DrawRectangleRec(tileRect, WHITE); 
                    tmap[i][ii].type = 0;
                }
                if(map[i][ii] == 1){
                    DrawRectangleRec(tileRect, GRAY);
                    tmap[i][ii].type = 1;
                }
                if(map[i][ii] == 2){
                    DrawRectangleRec(tileRect, GREEN);
                    tmap[i][ii].type = 2;
                }
                if(map[i][ii] == 3){
                    DrawRectangleRec(tileRect, RED);
                    tmap[i][ii].type = 3;
                }

                // Check if mouse is over this tile and left button clicked
                if(CheckCollisionPointRec(mouse, tmap[i][ii].rec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                    // Print tile information for debugging
                    printf("x=%.0f y=%.0f width=%.0f height=%.0f  type=%d \n.............................\n", 
                        tmap[i][ii].rec.x,
                        tmap[i][ii].rec.y,
                        tmap[i][ii].rec.width,
                        tmap[i][ii].rec.height,
                        tmap[i][ii].type
                    );
                }
            }
        }

        EndDrawing(); // Finish drawing the frame
    }

    CloseWindow(); // Close the window and clean up
}
