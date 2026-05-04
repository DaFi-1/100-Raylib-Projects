#include <raylib.h> 
#include <stdio.h> 


typedef struct {
    Rectangle rec;
    bool drag;
    Color color;
    int offsetX;
    int offsetY;
} WindowObject;

typedef struct {
    Rectangle rec;
    Color color;
    WindowObject *w1;
    WindowObject *w2;
} IntoObj;


WindowObject *activewindow = NULL;
void InitWindowObject(WindowObject *w)
{
    w->rec = (Rectangle){100.0,100.0,100.0,100.0};
    w->drag = false;
    w->color = GREEN; 
    w->offsetX = 0; 
    w->offsetY = 0; 
}

void LogicObject(WindowObject *w){
    Vector2 mouse = GetMousePosition();
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, w->rec) &&  activewindow == NULL){
        w->drag = true;
        activewindow = w;
        w->offsetX = mouse.x - w->rec.x;
        w->offsetY = mouse.y - w->rec.y;
    }
    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && activewindow == w){
        w->drag = false;
        activewindow = NULL;
    }
    if(w->drag && activewindow == w){
        w->rec.x = mouse.x - w->offsetX;
        w->rec.y = mouse.y - w->offsetY;
    }
}

void DrawObject(WindowObject *w){
    LogicObject(w);
    DrawRectangleRec(w->rec, w->color);
    DrawRectangleLines(w->rec.x,w->rec.y,w->rec.width,w->rec.height,RED);
}

void InitIntoObj(IntoObj *w)
{
    w->rec = (Rectangle){300.0,300.0,100.0,100.0};
    w->color = BLUE; 
}

void DrawIntObj(IntoObj *w, WindowObject *w1, WindowObject *w2){
    DrawRectangleRec(w->rec, w->color);
    DrawRectangleLines(w->rec.x,w->rec.y,w->rec.width,w->rec.height,RED);
    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && CheckCollisionRecs( w->rec, w1->rec) ){
        w1->rec.x = w->rec.x + 10;
        w1->rec.y = w->rec.y + 10;
        w1->rec.width = 80;
        w1->rec.height = 80;
        w->rec.height = w->rec.height  * 2;
        printf("IIIIIIIIIII\n");
    }


}

int main(){
    InitWindow(600, 600, "raylib");
    SetTargetFPS(60);
    WindowObject w1;
    WindowObject w2;
    IntoObj w3;
    InitWindowObject(&w1);
    InitWindowObject(&w2);
    InitIntoObj(&w3);

    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_Q)){break;}
        BeginDrawing();
        ClearBackground(BLACK);
        DrawRectangleRec(w1.rec, w1.color);
            DrawIntObj(&w3,&w1,&w2);
            DrawObject(&w1);
            DrawObject(&w2);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}


































