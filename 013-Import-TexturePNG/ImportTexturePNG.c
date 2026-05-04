#include <raylib.h> 
int main()
{
    InitWindow(500,500,"raylib");
    SetTargetFPS(30);

    Texture2D fistTexture = LoadTexture("agua.png");
    Font fistFont = LoadFont("0xProtoNerdFont-Bold.ttf");

    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_Q)){break;}
        BeginDrawing();

            DrawTexture(fistTexture,0,0,WHITE);
            DrawTextEx(fistFont,"HELLO WORLD...",(Vector2){150,250}, 20, 1, GREEN);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
