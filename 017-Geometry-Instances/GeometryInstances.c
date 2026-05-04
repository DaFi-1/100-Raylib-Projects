#include  <raylib.h>
#include  <stdio.h>
#include <stdlib.h>


typedef struct{
    Rectangle rec;
    Vector2 offset;
    Color color;
    bool drag;
}CircleObj;

typedef struct{
    CircleObj *obj[100];
    int count;
}ListObj;

void DrawAllObjs(ListObj  *Lobj){
    Vector2 mouse = GetMousePosition();

    for(int i = 0; i<= (Lobj->count - 1);i++){
        if(CheckCollisionPointRec(mouse, Lobj->obj[i]->rec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            Lobj->obj[i]->offset.x = mouse.x - Lobj->obj[i]->rec.x;
            Lobj->obj[i]->offset.y = mouse.y - Lobj->obj[i]->rec.y;
            Lobj->obj[i]->drag = true; 
        }
        if(Lobj->obj[i]->drag){
            Lobj->obj[i]->rec.x = mouse.x - Lobj->obj[i]->offset.x;
            Lobj->obj[i]->rec.y = mouse.y - Lobj->obj[i]->offset.y;
        }
        if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
            Lobj->obj[i]->drag = false; 
        }
    }
    for(int i = 0; i<= (Lobj->count - 1);i++){
        DrawRectangleRec(Lobj->obj[i]->rec,GREEN);
        DrawRectangleLinesEx(Lobj->obj[i]->rec,2,YELLOW);
    }
}

typedef struct{
    Rectangle rec;
    Color color;
}AddButton;
void InitAddButton(AddButton *btn);
void LogicAddButton(AddButton *btn, ListObj *listobj);
 
int main(){
    InitWindow(600,600,"raylib");
    SetTargetFPS(60);

    AddButton btn1;
    ListObj listobj;
    InitAddButton(&btn1);

    while(!WindowShouldClose()){
    if(IsKeyPressed(KEY_Q)){break;}
    BeginDrawing();
    ClearBackground(BLANK);


        printf("----: %p\n", listobj.obj[0]);
        // Logic 
        LogicAddButton(&btn1, &listobj);
        // Draw
        DrawRectangleRec(btn1.rec, GREEN);
        if(listobj.obj[0] != 0){
            DrawAllObjs(&listobj);
        }


    EndDrawing();
    }
    CloseWindow();
    return 0;
}

void InitAddButton(AddButton *btn){
    btn->rec = (Rectangle){10,100,50,50};
    btn->color = GREEN;
}

void LogicAddButton(AddButton *btn, ListObj *listobj){
    Vector2 mouse = GetMousePosition();
    if(CheckCollisionPointRec(mouse, btn->rec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ){
        CircleObj  *objN = malloc(sizeof(CircleObj));
        listobj->obj[listobj->count] = objN; 
        listobj->obj[listobj->count]->rec = (Rectangle){100.0,100.0,100.0,100.0}; 
        listobj->count++; 
        printf("-----------: %d",listobj->count);
    }
}
