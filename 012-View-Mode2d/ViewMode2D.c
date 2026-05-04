#include <raylib.h> 


int main()
{
    InitWindow(500,500,"raylib");
    SetTargetFPS(60);

    RenderTexture2D target2D = LoadRenderTexture(100, 100);
    RenderTexture2D target3D = LoadRenderTexture(100, 100);

    Camera2D cam1 = {0};
    cam1.target =  (Vector2){50,50} ;                          // o que a câmera segue
    cam1.offset = (Vector2){ 100/2, 100/2 }; // centro da tela
    cam1.rotation = 0.0f;
    cam1.zoom = 1.0f;

    Camera2D cam2 = {0};
    cam2.target =  (Vector2){25,25} ;                          // o que a câmera segue
    cam2.offset = (Vector2){ 10/2, 10/2 }; // centro da tela
    cam2.rotation = 2.0f;
    cam2.zoom = 1.0f;

    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_Q)){break;}

    //    if (IsKeyDown(KEY_A)) cam.target.x -= 1;
    //    if (IsKeyDown(KEY_D)) cam.target.x += 1;
    //    if (IsKeyDown(KEY_W)) cam.target.y -= 1;
    //    if (IsKeyDown(KEY_S)) cam.target.y += 1;

        BeginDrawing();
        ClearBackground(BLACK);

            BeginScissorMode(10, 120,  100, 100);
                DrawRectangle(20, 130, 50, 50, RED); // Só a parte dentro de 50x50 a 350x250 será visível
            EndScissorMode();
            DrawRectangleLines(10, 120,  100, 100, BLUE);

            BeginTextureMode(target2D);
                ClearBackground(BLACK);

                BeginMode2D(cam1);
                    DrawCircle(25, 25, 10, GREEN);
                    DrawRectangleLines(1, 1,  99, 98, GREEN);
                EndMode2D();

                BeginMode2D(cam2);
                    DrawCircle(100, 100, 10, BLUE);
                    DrawRectangleLines(1, 1,  20, 20, GREEN);
                EndMode2D();

            EndTextureMode(); 
            DrawTextureRec(target2D.texture, (Rectangle){0, 0, 100, -100}, (Vector2){10, 230}, WHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}/
