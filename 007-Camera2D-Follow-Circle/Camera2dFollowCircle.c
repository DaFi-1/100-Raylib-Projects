// =======================================================
// Include the main raylib library
// (window, drawing, keyboard, camera, Vector2, Color, etc.)
#include <raylib.h>

// =======================================================
// Struct that represents a circle in the world
typedef struct {
    Vector2 position; // Circle position (x, y) in world space
    float radius;     // Circle radius
    Color color;      // Circle color
} ObjCircle;

// =======================================================
// Function responsible for:
// - moving the main circle using the keyboard
// - updating the camera to follow the circle
void MoveCircle(ObjCircle *mainCircle, Camera2D *mainCamera)
{
    // Move up (K key)
    if (IsKeyDown(KEY_K))
    {
        mainCircle->position.y -= 10;
    }

    // Move down (J key)
    if (IsKeyDown(KEY_J))
    {
        mainCircle->position.y += 10;
    }

    // Move left (H key)
    if (IsKeyDown(KEY_H))
    {
        mainCircle->position.x -= 10;
    }

    // Move right (L key)
    if (IsKeyDown(KEY_L))
    {
        mainCircle->position.x += 10;
    }

    // Make the camera always follow the main circle
    mainCamera->target = mainCircle->position;
}

// =======================================================
// Main program function
int main(void)
{
    // Create a 500x500 window
    InitWindow(500, 500, "Raylib - Camera2D Follow");

    // Set the target FPS to 60
    SetTargetFPS(60);

    // ===================================================
    // Create the main circle (red)
    ObjCircle c1 = {
        .position = (Vector2){250, 250}, // Starts at the center
        .radius   = 50.0f,               // Radius
        .color    = RED                  // Color
    };

    // ===================================================
    // Create a second circle (green, static)
    ObjCircle c2 = {
        .position = (Vector2){250, 250},
        .radius   = 50.0f,
        .color    = GREEN
    };

    // ===================================================
    // Camera2D configuration
    Camera2D camera = {
        // Offset defines WHERE the target appears on screen
        // Here we place it at the center of the screen
        .offset = {
            GetScreenWidth() / 2.0f,
            GetScreenHeight() / 2.0f
        },

        // Target defines WHAT the camera follows
        .target = c1.position,

        // No rotation
        .rotation = 0.0f,

        // Normal zoom
        .zoom = 1.0f
    };

    // ===================================================
    // Main game loop
    while (!WindowShouldClose())
    {
        // Exit the program when Q is pressed
        if (IsKeyPressed(KEY_Q))
        {
            break;
        }

        // =================================================
        // Start drawing the frame
        BeginDrawing();

        // Clear the screen with a black background
        ClearBackground(BLACK);

        // Enable 2D camera mode
        BeginMode2D(camera);

            // Move the red circle and update the camera
            MoveCircle(&c1, &camera);

            // Draw the red circle (followed by the camera)
            DrawCircle(
                (int)c1.position.x,
                (int)c1.position.y,
                c1.radius,
                c1.color
            );

            // Draw the green circle (static in the world)
            DrawCircle(
                (int)c2.position.x,
                (int)c2.position.y,
                c2.radius,
                c2.color
            );

        // Disable 2D camera mode
        EndMode2D();

        // Finish drawing the frame
        EndDrawing();
    }

    // ===================================================
    // Close the window and free resources
    CloseWindow();

    // End the program
    return 0;
}
