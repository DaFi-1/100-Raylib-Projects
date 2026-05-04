#include <raylib.h> 
#include <stdio.h> 

typedef struct {
    Rectangle rec1;
    Rectangle rec2;
    Color color1;   
    Color color2;   
    Color color3;   
    int offsetX;
    bool dragX;

}InputRange;

void InitInputRange(InputRange *i){
    i->rec1 = (Rectangle){100,100,50,10};
    i->rec2 = (Rectangle){100,100,100,10};
    i->color1 = GREEN;
    i->color2 = GRAY;
    i->color3 = BLUE;
    i->offsetX = 0;
    i->dragX = false;

}
void DrawInputRange(InputRange *i){
    Vector2 mouse = GetMousePosition();
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(mouse, (Vector2){i->rec1.x + i->rec1.width, i->rec1.y + i->rec1.height/2}, 10)){
        printf("kkkk\n");
        i->offsetX = mouse.x - i->rec1.width;
        i->dragX = true;
    }
    if(i->rec1.width >= 0  && i->rec1.width <= i->rec1.width){
        if(i->dragX){
            i->rec1.width = mouse.x - i->offsetX ;
        }
    }
    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
        i->dragX = false;
    }


    DrawRectangleRec(i->rec2,i->color2);
    DrawRectangleRec(i->rec1,i->color1);
    DrawCircle(
        i->rec1.x + i->rec1.width,
        i->rec1.y + i->rec1.height/2 ,
        10,
        i->color3
    );
}
int main(){
    InitWindow(500, 500,"raylib");
    SetTargetFPS(60);
    InputRange ipt1;
    InitInputRange(&ipt1);

    while(!WindowShouldClose()){
        if(IsKeyPressed(KEY_Q)){break;}
        BeginDrawing();
        ClearBackground(BLANK);
            DrawInputRange(&ipt1);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}















