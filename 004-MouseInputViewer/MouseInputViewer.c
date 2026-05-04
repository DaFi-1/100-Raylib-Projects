#include "raylib.h" 
#include "stdio.h" 


typedef struct {
    Color color;
} UiButton;


int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    SetConfigFlags(FLAG_VSYNC_HINT);
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    

    InitWindow(600, 600, "raylib");
    SetTargetFPS(60);             

    UiButton btn1 = {.color = GREEN };
    UiButton btn2 = {.color = GREEN };
    UiButton btn3 = {.color = GREEN };
    UiButton btn4 = {.color = GREEN };
    UiButton btn5 = {.color = GREEN };
    UiButton btn6 = {.color = GREEN };
    UiButton btn7 = {.color = GREEN };

    while (!WindowShouldClose()){
        Vector2 mousePos = GetMousePosition();
        int mouse_X = GetMouseX();
        int mouse_Y = GetMouseY();
        Vector2 delta = GetMouseDelta();
        if (IsKeyPressed(KEY_Q)) {break;}  


        // MOUSE_LEFT_BUTTON
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){btn1.color = RED;}  
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)){btn1.color = GREEN;}  

        // MOUSE_RIGHT_BUTTON
        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)){btn2.color = RED;}  
        if (IsMouseButtonReleased(MOUSE_RIGHT_BUTTON)){btn2.color = GREEN;}  

        // SCROLL UP AND SCROLL DOWN
        if (GetMouseWheelMove() > 0) {btn3.color = RED;}
        if (GetMouseWheelMove() < 0) {btn4.color = RED;}
        if (GetMouseWheelMove() == 0.0) { btn3.color = GREEN; btn4.color = GREEN; }

        // LATERAL BUTTON
        if (IsMouseButtonPressed(MOUSE_BUTTON_EXTRA)){btn5.color = RED;}  
        if (IsMouseButtonReleased(MOUSE_BUTTON_EXTRA)){btn5.color = GREEN;}  
        if (IsMouseButtonPressed(MOUSE_BUTTON_SIDE)){btn6.color = RED;}  
        if (IsMouseButtonReleased(MOUSE_BUTTON_SIDE)){btn6.color = GREEN;}  

        // MOVE SPHERE
        if (delta.x != 0.0 && delta.y != 0.0) {btn7.color = RED;}
        if (delta.x == 0.0 && delta.y == 0.0) {btn7.color = GREEN;}

        
        BeginDrawing();
            
            DrawCircleSector((Vector2){290, 300}, 100, -90, -180, 300, btn1.color);
            DrawCircleSector((Vector2){300, 300}, 100, 0, -90, 300, btn2.color);

            DrawCircleSector((Vector2){295, 230}, 20, -180, 0, 300, BLACK);
            DrawRectangle(275, 230, 40, 40, BLACK);
            DrawCircleSector((Vector2){295, 270}, 20, 0, 180, 300, BLACK);

            DrawCircleSector((Vector2){295, 235}, 15, -180, 0, 300, btn3.color);
            DrawRectangle(280, 235, 30, 30, GREEN);
            DrawCircleSector((Vector2){295, 265}, 15, 0, 180, 300, btn4.color);

            DrawRectangle(190, 305, 210, 60, GREEN);
            DrawCircleSector((Vector2){295, 365}, 105, 0, 180, 300, GREEN);

            DrawRectangle(193, 310, 36, 35, BLACK);
            DrawRectangle(193, 347, 36, 36, BLACK);
            DrawRectangle(196, 313, 30, 30, btn5.color);
            DrawRectangle(196, 350, 30, 30, btn6.color);

            DrawCircleV((Vector2){295, 365}, 40.0, BLACK);
            DrawCircleV((Vector2){295, 365}, 20.0, btn7.color);

            ClearBackground(BLACK);
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}


