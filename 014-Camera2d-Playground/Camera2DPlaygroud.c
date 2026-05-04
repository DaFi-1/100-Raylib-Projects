#include <raylib.h>

void RectangleAction(Vector2 mouse,
        Rectangle *r1,
        Rectangle *r2,
        Rectangle *r3,
        Rectangle *r4,
        Rectangle *r5,
        Rectangle *r6,
        Camera2D  *c
        );

int main(){
    InitWindow(500,500,"raylib");
    SetTargetFPS(60);

    Camera2D camera = {
        .offset = (Vector2){ 100, 100 },
        .target = (Vector2){ 100, 100 },
        .rotation = 0.0f,
        .zoom = 1.0f 
    };
    Rectangle r1 = {10 ,10,50,50};
    Rectangle r2 = {10, 70,50,50};
    Rectangle r3 = {10,130,50,50};
    Rectangle r4 = {10,190,50,50};
    Rectangle r5 = {10,250,50,50};
    Rectangle r6 = {10,310,50,50};
    RenderTexture2D newviewport = LoadRenderTexture(200, 200);
    
    while(!WindowShouldClose()){
        Vector2 mouse = GetMousePosition();
        if(IsKeyPressed(KEY_Q)){break;}
        BeginDrawing();
        ClearBackground(BLANK);

            BeginTextureMode(newviewport);
                ClearBackground(BLANK);
                BeginMode2D(camera);
                    DrawCircleV(camera.offset,25,GREEN);
                    DrawCircleV(camera.target,20,RED);
                    DrawRectangleLines(1,1,199,198,RED);
                EndMode2D();
            EndTextureMode();

            DrawTextureRec(
                newviewport.texture,
                (Rectangle){0,0,
                newviewport.texture.width,
                -newviewport.texture.height},
                (Vector2){GetScreenWidth()/2 - 100, GetScreenHeight()/2 - 100}, WHITE
                );

            RectangleAction(mouse, &r1, &r2, &r3, &r4, &r5, &r6, &camera);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void RectangleAction(Vector2 mouse,
        Rectangle *r1,
        Rectangle *r2,
        Rectangle *r3,
        Rectangle *r4,
        Rectangle *r5,
        Rectangle *r6,
        Camera2D  *c
        ){


    if(CheckCollisionPointRec(mouse, (Rectangle){r1->x, r1->y, r1->width, r1->height})) {
        c->offset.x += 1;
    }

    if(CheckCollisionPointRec(mouse, (Rectangle){r2->x, r2->y, r2->width, r2->height})) {
        c->offset.y += 1;
    }

    if(CheckCollisionPointRec(mouse, (Rectangle){r3->x, r3->y, r3->width, r3->height})) {
        c->offset.x -= 1;
    }

    if(CheckCollisionPointRec(mouse, (Rectangle){r4->x, r4->y, r4->width, r4->height})) {
        c->offset.y -= 1;
    }

    if(CheckCollisionPointRec(mouse, (Rectangle){r5->x, r5->y, r5->width, r5->height})) {
        c->rotation += 1;
    }

    if(CheckCollisionPointRec(mouse, (Rectangle){r6->x, r6->y, r6->width, r6->height})) {
        c->zoom += 0.1f;
    }


    DrawRectangle(r1->x,r1->y,r1->width,r1->height,RED);
    DrawRectangle(r2->x,r2->y,r2->width,r2->height,RED);
    DrawRectangle(r3->x,r3->y,r3->width,r3->height,RED);
    DrawRectangle(r4->x,r4->y,r4->width,r4->height,RED);
    DrawRectangle(r5->x,r5->y,r5->width,r5->height,RED);
    DrawRectangle(r6->x,r6->y,r6->width,r6->height,RED);
    DrawText("offset_X", r1->x + r1->width,r1->y + r1->height/2 - 20,20,GREEN);
    DrawText("offset_Y", r2->x + r2->width,r2->y + r2->height/2 - 20,20,GREEN);
    DrawText("target_Y", r3->x + r3->width,r3->y + r3->height/2 - 20,20,GREEN);
    DrawText("target_X", r4->x + r4->width,r4->y + r4->height/2 - 20,20,GREEN);
    DrawText("rotation", r5->x + r5->width,r5->y + r5->height/2 - 20,20,GREEN);
    DrawText("zoom",     r6->x + r6->width,r6->y + r6->height/2 - 20,20,GREEN);
}
