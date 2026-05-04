#include <raylib.h>
#include <stdio.h>

typedef struct {
    int x;
    int y;
    int width;
    int height;
    bool hidden;
    bool drag;
    Vector2 offset;
}Window;

void ConstructorWindow(Window *w){
    w->x = GetScreenWidth() / 2;
    w->y = GetScreenHeight() / 2;
    w->width = 100;
    w->height = 100;
    w->hidden = false;
    w->drag = false;
    w->offset = (Vector2){0, 0};
}

void WWWindow(Vector2 mouse, Window *w){
    if ( IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse,(Rectangle){w->x, w->y, 20, 20} ) )
    {
        if ( !w->hidden )
        {
            w->height = 20;
            w->hidden = true;
        } else {
            w->height = 100;
            w->hidden = false;
        }
    }
    if ( IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse,(Rectangle){w->x, w->y, w->width, 20}))
    {
        w->drag = true;
        w->offset.x =  mouse.x - w->x;
        w->offset.y =  mouse.y - w->y;
    }
    if ( IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
        w->drag = false;
    }
    if ( w->drag )
    {
        w->x = mouse.x - w->offset.x;
        w->y = mouse.y - w->offset.y;
    }
    DrawRectangle(w->x,w->y,w->width,w->height,GREEN);
    DrawRectangleLines(w->x,w->y,w->width,w->height,BLUE);

    DrawRectangle(w->x,w->y,w->width,20,YELLOW);

    DrawRectangle(w->x,w->y,20,20,RED);
    DrawRectangleLines(w->x,w->y,20,20,BLUE);
    DrawRectangleLines(w->x,w->y,w->width,20,BLUE);

    DrawText(TextFormat("Width: %d",w->width),       10,  10, 20, WHITE);
    DrawText(TextFormat("Height: %d",w->height),     10,  40, 20, WHITE);
    DrawText(TextFormat("Hidden: %d",w->hidden),     10,  70, 20, WHITE);
    DrawText(TextFormat("Offset_X: %d",w->offset.x), 10, 100, 20, WHITE);
    DrawText(TextFormat("Offset_Y: %d",w->offset.y), 10, 130, 20, WHITE);
    DrawText(TextFormat("Mouse_pos_X: %d",GetMouseX()),  10, 160, 20, WHITE);
    DrawText(TextFormat("Mouse_pos_y: %d",GetMouseY()),  10, 190, 20, WHITE);
    DrawText(TextFormat("FPS: %d",GetFPS()),         10, 220, 20, WHITE);
}

int main(){
    InitWindow(500,500,"raylib");
    SetTargetFPS(60);
    Window w1;
    ConstructorWindow(&w1);
    while(!WindowShouldClose()){
        Vector2 mouse = GetMousePosition();
        if(IsKeyPressed(KEY_Q)){break;}
        BeginDrawing();
        ClearBackground(BLANK);
        //-------
            WWWindow(mouse, &w1);
        //-------
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
