#include "raylib.h" 
#include "stdio.h" 

typedef struct {
    int count;
    bool active;
    char text[100];
    Color hover;
} Input;

typedef struct {
    int count;
    bool active;
    char text[100];
    Color hover;
} InputText;

typedef struct {
    int count;
    bool active;
    char text[100];
    Color hover;
    Color background;
} InputRadio;


Input      input1 = {.count = 0,.text = "x",.active = false, .hover = BLACK};
InputText  input2 = {.count = 0,.text = ".",.active = false, .hover = BLACK};
InputRadio input3 = {.count = 0,.text = ".",.background = (Color){31,32,32,100},.active = false, .hover = BLACK};

void InputTextDraw();
void InputNumberDraw();
void InputRadioDraw();


int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(600, 600, "raylib");
    SetTargetFPS(60);             


    while (!WindowShouldClose()){
        if (IsKeyPressed(KEY_Q)) {break;}          BeginDrawing();
            InputNumberDraw(200, 200);
            InputTextDraw(100, 100);
            InputRadioDraw(300,300, "sim");
        ClearBackground((Color){59,59,59,100});
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}






void InputRadioDraw(int x, int y, int text[100]) {
    int ai = GetCharPressed();
    Vector2 mouse = GetMousePosition();
    Vector2 textareacircle = { x, y};
    DrawCircleV(textareacircle, 10 ,input3.background);
    DrawCircleLines(x, y, 10 ,input3.hover);
    DrawText(TextFormat("%s", text), x + 10, y - 5, 18, (Color){255,255,255,255});

    if (CheckCollisionPointCircle(mouse, textareacircle, 10)){
        input3.active = true;
        input3.hover = (Color){255,255,255,255};

    } else { input3.active = false; input3.hover = BLACK; }
    if (CheckCollisionPointCircle(mouse, textareacircle, 10) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {input3.background = GREEN;}
}


void InputTextDraw(int x, int y) {
    int ai = GetCharPressed();
    Vector2 mouse = GetMousePosition();

    Rectangle textarea = { x, y, 100, 20};
    DrawRectangleRec(textarea, (Color){31,32,32,100});
    DrawRectangleLines(x, y, 100 , 20, input2.hover);
    DrawText(TextFormat("%s", input2.text),x + 2, y + 2, 18, (Color){255, 255, 255, 150});

    if (CheckCollisionPointRec(mouse, textarea)){
        input2.active = true;
        input2.hover = (Color){255,255,255,255};

    } else { input2.active = false; input2.hover = BLACK; }
    if ( input2.active ){
        if (ai > 0) {
            input2.text[input2.count] =  (char)ai;
            input2.count++;
         }
    }
}

void InputNumberDraw(int x, int y) {
    Rectangle add = {x + 90,x + 0,10,10};
    Rectangle sub = {y + 90,y + 10,10,10};
    Rectangle zzz = {x ,y ,100,20};
    DrawRectangleRec(zzz, (Color){31,32,32,100});
    DrawRectangleRec(add, (Color){31,32,32,100});
    DrawRectangleRec(sub, (Color){31,32,32,100});

    int addCenterX = add.x + add.width / 2;   // Centro horizontal
    int addCenterY = add.y + add.height / 2;  // Centro vertical
    int crossSize = 3;  // Tamanho do + (3 pixels de cada lado)
    DrawLine(addCenterX, addCenterY - crossSize, addCenterX, addCenterY + crossSize, WHITE);
    DrawLine(addCenterX - crossSize, addCenterY, addCenterX + crossSize, addCenterY, WHITE);
    int subCenterX = sub.x + sub.width / 2;   // Centro horizontal
    int subCenterY = sub.y + sub.height / 2;  // Centro vertical
    int lineLength = 5;  // Comprimento da linha
    DrawLine(subCenterX - lineLength, subCenterY, subCenterX + lineLength, subCenterY, WHITE);

    DrawRectangleLines(x + 90,x + 0,10,10, BLACK);
    DrawRectangleLines(y + 90,y + 10,10,10, BLACK);
    DrawRectangleLines(x, y, 100 , 20, input1.hover);
    DrawText(TextFormat("%d", input1.count),x + 2, y + 2, 18, (Color){255, 255, 255, 150});

    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, zzz)){
        input1.active = true;
        input1.hover = (Color){255,255,255,255};
    }
    else {input1.active = false; input1.hover = BLACK;}
    if (input1.active){
        if      (CheckCollisionPointRec(mouse, add) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){ input1.count++; }
        else if (CheckCollisionPointRec(mouse, sub) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){ input1.count--; }
        else if (CheckCollisionPointRec(mouse, add) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)){ WaitTime(0.07f); input1.count++; }
        else if (CheckCollisionPointRec(mouse, sub) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)){ WaitTime(0.07f); input1.count--; }
    }
}
