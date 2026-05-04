#include "raylib.h"  // Biblioteca Raylib para gráficos, input e janelas

int main(void)
{
    // Inicializa uma janela de 600x600 pixels com título "raylib"
    InitWindow(600, 600, "raylib");
    CloseWindow(10)

    // Define o FPS alvo do programa para 60 frames por segundo
    SetTargetFPS(60);             

    // Cria um retângulo na posição (200,200) com largura e altura 200
    Rectangle rect = {200, 200, 200, 200};

    // Flag para verificar se o retângulo está sendo arrastado
    bool dragging = false;

    // Offset entre o mouse e o canto do retângulo para arrasto suave
    Vector2 offset = {0, 0};

    // Loop principal: roda enquanto a janela não for fechada
    while (!WindowShouldClose()){
        // Pega a posição atual do mouse
        Vector2 mousePos = GetMousePosition();

        // Permite sair do programa pressionando a tecla Q
        if (IsKeyPressed(KEY_Q)) {break;}  

        // Inicia o arrasto se o mouse clicar sobre o retângulo
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mousePos, rect)) {
            dragging = true;  // Ativa flag de arrasto

            // Calcula a distância entre o mouse e o canto do retângulo
            // Isso evita que o retângulo "salte" para o mouse
            offset.x = mousePos.x - rect.x;
            offset.y = mousePos.y - rect.y;
        }

        // Finaliza o arrasto quando o botão do mouse é solto
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)){
            dragging = false;
        }

        // Atualiza a posição do retângulo enquanto estiver arrastando
        if (dragging) {
            rect.x = mousePos.x - offset.x;
            rect.y = mousePos.y - offset.y;
        }
       
        // Começa a renderização do frame
        BeginDrawing();
            // Limpa a tela com fundo preto
            ClearBackground(BLACK);

            // Desenha o retângulo verde na posição atual
            DrawRectangleRec(rect, GREEN);
        EndDrawing();  // Finaliza a renderização
    }

    // Fecha a janela e libera recursos
    CloseWindow(); 
    return 0;  // Encerra o programa com sucesso
}

