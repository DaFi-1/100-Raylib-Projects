#include "raylib.h"

struct Player {
    Vector3 position_player;
    Vector3 size_player;
    Camera3D camera;
    Vector3 cameraOffset;
    Vector3 cameraDir;
};

struct TileMap {
    Vector3 tile_size;
    int tilemap_width;
    int tilemap_height;
};

void MovePlayer(struct Player *p);
void MoveCamera(struct Player *p);

// Declaração da função que estava faltando
Model CreateCubeModelWithTexture(Texture2D texture, Vector3 size);

void DrawEnvironment(struct TileMap *map,Model cubeModel)
{
    for(int i = 0; i < map->tilemap_height; i++){
        for(int ii = 0; ii < map->tilemap_width; ii++){
            //DrawCubeV((Vector3){ii * map->tile_size.x ,0.0f, i * map->tile_size.z}, map->tile_size, BLACK);
            DrawModel(cubeModel,(Vector3){ii * map->tile_size.x ,0.0f, i * map->tile_size.z}, 1.0f, BLUE);
            //DrawCubeWiresV((Vector3){ii * map->tile_size.x ,0.0f, i * map->tile_size.z}, map->tile_size, WHITE);
        }
    }

}

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "raylib");
    SetTargetFPS(60);

    // ---------------- PLAYER ----------------
    struct Player p1 = {
        .position_player = { 0.0f, 0.9f, 0.0f }, // metade da altura
        .size_player     = { 1.0f, 1.0f, 1.0f },
        .camera = {
            .up = { 0.0f, 1.0f, 0.0f },
            .fovy = 10.0f,
            .projection = CAMERA_ORTHOGRAPHIC
        },
        .cameraOffset = { 4.0f, 4.0f, 4.0f },
        .cameraDir    = { -1.0f, -1.0f, -1.0f }
    };
    // ---------------- TILEMAP ----------------
    struct TileMap map1 = {
        .tile_size = (Vector3){1.0f,0.1f,1.0f},
        .tilemap_width = 50,
        .tilemap_height = 50
    };

    Texture2D texture = LoadTexture("grass.jpg");
    Model cubeModel = CreateCubeModelWithTexture(texture, map1.tile_size);
    Model model = LoadModel("fistmodel.obj");                    // Load the animated model mesh and basic data

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_Q)) break;

        MovePlayer(&p1);
        MoveCamera(&p1);

        BeginDrawing();
        ClearBackground(BLANK);

        BeginMode3D(p1.camera);
            DrawEnvironment(&map1, cubeModel);
            DrawCubeV(p1.position_player, p1.size_player, GREEN);
            DrawCubeWiresV(p1.position_player, p1.size_player, BLACK);

            for(int i = 0; i< 100;i++){
                DrawModel(model, (Vector3){ 0.0f, 2.0f,  i + 0.0f }, 1.0f, GREEN);
            }
            
        EndMode3D();


        DrawFPS(10,30);
        DrawText("H J K L para mover | Camera isometrica fixa", 10, 10, 20, RAYWHITE);
        EndDrawing();
    }
    UnloadModel(cubeModel);
    UnloadTexture(texture);
    CloseWindow();
    return 0;
}






void MovePlayer(struct Player *p)
{
    if (IsKeyDown(KEY_J)) p->position_player.z += 0.2f;
    if (IsKeyDown(KEY_K)) p->position_player.z -= 0.2f;
    if (IsKeyDown(KEY_H)) p->position_player.x -= 0.2f;
    if (IsKeyDown(KEY_L)) p->position_player.x += 0.2f;
}

void MoveCamera(struct Player *p)
{
    p->camera.position = (Vector3){
        p->position_player.x + p->cameraOffset.x,
        p->position_player.y + p->cameraOffset.y,
        p->position_player.z + p->cameraOffset.z
    };

    p->camera.target = (Vector3){
        p->camera.position.x + p->cameraDir.x,
        p->camera.position.y + p->cameraDir.y,
        p->camera.position.z + p->cameraDir.z
    };
}



// Implementação da função que estava faltando
Model CreateCubeModelWithTexture(Texture2D texture, Vector3 size) {
    // Criar um mesh de cubo com as dimensões especificadas
    Mesh cube = GenMeshCube(size.x, size.y, size.z);
    
    // Carregar o mesh para um modelo
    Model model = LoadModelFromMesh(cube);
    
    // Aplicar a textura ao material do modelo
    // Usamos o primeiro material do modelo
    model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;
    
    return model;
}




















