#include <raylib.h> 

typedef struct {
    Model model;
    Vector3 pos;
    float angle;
    Vector3 axis;
} MyCube;
int main()
{
    InitWindow(500,450,"raylib");
    SetTargetFPS(60);

    Mesh cubeMesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    Model cubeModel = LoadModelFromMesh(cubeMesh);
    MyCube cube = {
        .model = cubeModel,
        .pos = (Vector3){0, 0.3f, 0},
        .angle = 0.5f,
        .axis = (Vector3){0, 0, 0} // x, y, ,z
    };

    RenderTexture2D viewport1 = LoadRenderTexture(200, 200);
    RenderTexture2D viewport2 = LoadRenderTexture(100, 100);
    RenderTexture2D viewport3 = LoadRenderTexture(100, 100);
    RenderTexture2D viewport4 = LoadRenderTexture(100, 100);
    RenderTexture2D viewport5 = LoadRenderTexture(100, 100);

    Camera3D cam1 = {0};
    cam1.position = (Vector3){ 6, 6, 6 };
    cam1.target   = (Vector3){ 0, 0, 0 };
    cam1.up       = (Vector3){ 0, 1, 0 };
    cam1.fovy     = 45.0f;
    cam1.projection = CAMERA_PERSPECTIVE;

        // 2️⃣ Top-down
    Camera3D camTop = {0};
    camTop.position = (Vector3){ 0, 10, 0 };
    camTop.target   = (Vector3){ 0, 0, 0 };
    camTop.up       = (Vector3){ 0, 0, -1 };
    camTop.fovy     = 45.0f;
    camTop.projection = CAMERA_PERSPECTIVE;

    // 3️⃣ First-person (FPS)
    Camera3D camFPS = {0};
    camFPS.position = (Vector3){ 1, 3.8f, 6 };
    camFPS.target   = (Vector3){ 0, 1.8f, 0 };
    camFPS.up       = (Vector3){ 0, 1, 0 };
    camFPS.fovy     = 60.0f;
    camFPS.projection = CAMERA_PERSPECTIVE;

    // 4️⃣ Third-person
    Camera3D camTP = {0};
    camTP.position = (Vector3){ 0, 2, 6 };
    camTP.target   = (Vector3){ 0, 1, 0 };
    camTP.up       = (Vector3){ 0, 1, 0 };
    camTP.fovy     = 50.0f;
    camTP.projection = CAMERA_PERSPECTIVE;

    // 5️⃣ Lateral / 2.5D
    Camera3D camSide = {0};
    camSide.position = (Vector3){ 6, 2, 0 };
    camSide.target   = (Vector3){ 0, 1, 0 };
    camSide.up       = (Vector3){ 0, 1, 0 };
    camSide.fovy     = 45.0f;
    camSide.projection = CAMERA_PERSPECTIVE;


    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_Q)){break;}

        if (IsKeyDown(KEY_L)) {
            cube.angle += 90.0f * GetFrameTime();
            cube.axis = (Vector3){ 0, 1, 0 };
        };
        if (IsKeyDown(KEY_H)) {
            cube.angle -= 90.0f * GetFrameTime();
            cube.axis = (Vector3){ 0, 1, 0 };
        };
        if (IsKeyDown(KEY_J)) {
            cube.angle -= 90.0f * GetFrameTime();
            cube.axis = (Vector3){ 0, 0, 1 };
        };
        if (IsKeyDown(KEY_K)) {
            cube.angle += 90.0f * GetFrameTime();
            cube.axis = (Vector3){ 0, 0, 1 };
        };
        BeginDrawing();
        ClearBackground(BLACK);




            BeginTextureMode(viewport1);
                ClearBackground(BLANK);
                BeginMode3D(cam1);
                    DrawModelEx(
                        cube.model,
                        cube.pos,              // posição
                        cube.axis,
                        cube.angle,                // ângulo em graus
                        (Vector3){4, 4, 4},   // escala
                        GREEN
                    );
                    cubeModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = DARKGREEN;
                    DrawModelWiresEx(
                        cube.model,
                        cube.pos,
                        cube.axis,
                        cube.angle,
                        (Vector3){4, 4, 4},   // escala
                        DARKGREEN
                    );
                EndMode3D();
                //DrawRectangleLines(1, 1,  99, 98, RED);
            EndTextureMode(); 



            BeginTextureMode(viewport2);
                ClearBackground(BLACK);
                BeginMode3D(camTop);
                    DrawModelEx(
                        cube.model,
                        cube.pos,              // posição
                        cube.axis,
                        cube.angle,                // ângulo em graus
                        (Vector3){2, 2, 2},   // escala
                        GREEN
                    );
                    cubeModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = DARKGREEN;
                    DrawModelWiresEx(
                        cube.model,
                        cube.pos,
                        cube.axis,
                        cube.angle,
                        (Vector3){2, 2, 2},   // escala
                        DARKGREEN
                    );
                EndMode3D();
                DrawRectangleLines(1, 1,  99, 98, RED);
            EndTextureMode(); 


            BeginTextureMode(viewport3);
                ClearBackground(BLACK);
                BeginMode3D(camFPS);
                    DrawModelEx(
                        cube.model,
                        cube.pos,              // posição
                        cube.axis,
                        cube.angle,                // ângulo em graus
                        (Vector3){3, 3, 3},   // escala
                        GREEN
                    );
                    cubeModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = DARKGREEN;
                    DrawModelWiresEx(
                        cube.model,
                        cube.pos,
                        cube.axis,
                        cube.angle,
                        (Vector3){3, 3, 3},   // escala
                        DARKGREEN
                    );
                EndMode3D();
                DrawRectangleLines(1, 1,  99, 98, WHITE);
            EndTextureMode(); 

            BeginTextureMode(viewport4);
                ClearBackground(BLACK);
                BeginMode3D(camTP);
                    DrawModelEx(
                        cube.model,
                        cube.pos,              // posição
                        cube.axis,
                        cube.angle,                // ângulo em graus
                        (Vector3){2, 2, 2},   // escala
                        GREEN
                    );
                    cubeModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = DARKGREEN;
                    DrawModelWiresEx(
                        cube.model,
                        cube.pos,
                        cube.axis,
                        cube.angle,
                        (Vector3){2, 2, 2},   // escala
                        DARKGREEN
                    );
                EndMode3D();
                DrawRectangleLines(1, 1,  99, 98, YELLOW);
            EndTextureMode(); 

            BeginTextureMode(viewport5);
                ClearBackground(BLANK);
                BeginMode3D(camSide);
                    DrawModelEx(
                        cube.model,
                        cube.pos,              // posição
                        cube.axis,
                        cube.angle,                // ângulo em graus
                        (Vector3){2, 2, 2},   // escala
                        GREEN
                    );
                    cubeModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color = DARKGREEN;
                    DrawModelWiresEx(
                        cube.model,
                        cube.pos,
                        cube.axis,
                        cube.angle,
                        (Vector3){2, 2, 2},   // escala
                        DARKGREEN
                    );
                EndMode3D();
                DrawRectangleLines(1, 1,  99, 98, BLUE);
            EndTextureMode(); 

            DrawTextureRec(viewport1.texture, (Rectangle){0, 0, viewport1.texture.width, -viewport1.texture.height}, (Vector2){200, 130}, WHITE);
            DrawTextureRec(viewport2.texture, (Rectangle){0, 0, 100, -100}, (Vector2){10, 10}, WHITE);
            DrawTextureRec(viewport3.texture, (Rectangle){0, 0, 100, -100}, (Vector2){10, 120}, WHITE);
            DrawTextureRec(viewport4.texture, (Rectangle){0, 0, 100, -100}, (Vector2){10, 230}, WHITE);
            DrawTextureRec(viewport5.texture, (Rectangle){0, 0, 100, -100}, (Vector2){10, 340}, WHITE);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
