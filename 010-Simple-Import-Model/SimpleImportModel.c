#include <raylib.h> 

int main(){
    // Initialize the window
    InitWindow(500, 500, "raylib");
    SetTargetFPS(30);

    // Define a 3D camera
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Camera position in world space
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Point the camera is looking at
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Up vector (Y axis)
    camera.fovy = 45.0f;                                // Field of view in Y-axis
    camera.projection = CAMERA_PERSPECTIVE;             // Perspective projection

    // Load a 3D model from file
    Model model = LoadModel("fistmodel.obj");

    while(!WindowShouldClose()){
        BeginDrawing();
           DrawText("Import model", 0,0,20,GREEN); // Draw 2D text
           
           BeginMode3D(camera);                    // Begin 3D mode
                DrawModel(model, (Vector3){0.0f, 0.0f, 0.0f}, 1.0f, GREEN); // Draw the 3D model
           EndMode3D();                            // End 3D mode
           
        EndDrawing();
    }

    // Close window and clean up resources
    CloseWindow();
}

