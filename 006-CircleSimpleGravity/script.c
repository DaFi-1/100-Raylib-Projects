#include "raylib.h" 
#include "stdio.h" 

// Gravidade
float gravity = 0.6f;     // aceleração
float windvelocityX = 0.1f;  // velocidade vertical
                             //
float velocityY = 0.0f;  // velocidade vertical
float velocityX = 0.0f;  // velocidade vertical
float groundY = 570;
// Objeto
bool drag  =  false;
Vector2 offset  = {0, 0};
Vector2 circle  = {100, 100};

void gravidade(Vector2);



int main(Vector2)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(600, 600, "raylib");
    SetTargetFPS(60);             
    while (!WindowShouldClose()){
        Vector2 mouse  = GetMousePosition();
        if (IsKeyPressed(KEY_Q)) {break;}  
        BeginDrawing();
            gravidade(mouse);
        ClearBackground(BLACK);
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}

void gravidade(Vector2 mouse) {

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(mouse, circle, 30) ){
        offset.y = mouse.y - circle.y;
        offset.x = mouse.x - circle.x;
        velocityY = 0;
        velocityX = 0;
        drag = true;
        printf("HELLO......\n");
    }
    if (circle.y < 560 && !drag) {
        velocityY += gravity;
        circle.y += velocityY;
    }
    if (circle.x < 560 && !drag) {
        velocityX += windvelocityX;
        circle.x += velocityX;
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        drag = false;
    }
    if (drag) {
        circle.y =  mouse.y - offset.y;  
        circle.x =  mouse.x - offset.x;  
    }
    DrawCircle(circle.x, circle.y, 30.0, GREEN);
}
