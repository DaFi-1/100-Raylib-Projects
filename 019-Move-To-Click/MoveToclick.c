#include "raylib.h"
#include "math.h"

typedef struct{
    Vector2 vec;
    int radio;
    bool move;
}Circle;

void DrawDbug(void){
    Vector2 mouse = GetMousePosition();
    DrawText(TextFormat("MousePosition: (%.2f,%.2f)", mouse.x, mouse.y),10,10,20,GREEN);
}


int main(void){
    InitWindow(600,600,"raylib");
    SetTargetFPS(100);
    Circle c1 = {
        c1.vec = (Vector2){100,100},
        c1.radio = 5,
        c1.move = false
    };
    Vector2 target;
    int distance;
    Vector2 dir;

    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_Q)){break;}
        BeginDrawing();
        ClearBackground(BLANK);
            DrawDbug();




        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            target = GetMousePosition();
        }

// vetor de direção
Vector2 d = (Vector2){
    target.x - c1.vec.x,
    target.y - c1.vec.y
};

// distância correta
float distance = sqrt((d.x * d.x) + (d.y * d.y));

// normalização + movimento
    Vector2 dir;
    dir.x = d.x / distance;
    dir.y = d.y / distance;

    float speed = 2.0f; // ajuste aqui
    c1.vec.x += dir.x * speed;
    c1.vec.y += dir.y * speed;

// desenha usando POSIÇÃO, não direção
DrawCircle(c1.vec.x, c1.vec.y, c1.radio, GREEN);



        EndDrawing();
    }
    CloseWindow();
    return 0;
}







// vetor de direcao
// distancia ate o alvo
// normalizar o vetor
//











