#include "raylib.h" 
// Inclui a biblioteca Raylib, que fornece funções para criar janelas, desenhar gráficos, manipular entradas etc.

typedef struct {
    int x;       // Posição X do círculo
    int y;       // Posição Y do círculo
    int radio;   // Raio do círculo
    float hue;   // Cor do círculo em formato HSV (tonalidade)
} RandomCircle;  
// Define uma estrutura chamada RandomCircle para armazenar propriedades de um círculo

int main(void) {
    InitWindow(600, 600, "raylib"); 
    // Inicializa a janela com largura e altura 600x600 e título "raylib"

    SetTargetFPS(200); 
    // Define o alvo de FPS (frames por segundo) para 200

    RandomCircle rc = {
        .x = 100,
        .y = 100,
        .radio = 5,
        .hue = 0.0f
    };
    // Cria um círculo inicial com posição (100,100), raio 5 e tonalidade 0

    while (!WindowShouldClose()) {  
    // Loop principal do programa. Continua enquanto a janela não for fechada
        BeginDrawing();  
        // Inicia o desenho no frame atual

        DrawCircle(0, 0, 50, BLACK);  
        // Desenha um círculo preto fixo no canto superior esquerdo da tela

        DrawText(TextFormat("FPS: %d", GetFPS()), 0, 0, 10, GREEN);  
        // Desenha o texto do FPS (frames por segundo) no canto superior esquerdo com cor verde

        if (IsKeyPressed(KEY_Q)) {break;}  
        // Se a tecla 'Q' for pressionada, sai do loop e fecha o programa

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {  
        // Verifica se o botão esquerdo do mouse está pressionado
            rc.x = GetMouseX();  
            rc.y = GetMouseY();  
            // Atualiza a posição do círculo para a posição atual do mouse

            DrawCircle(rc.x, rc.y, rc.radio, ColorFromHSV(rc.hue, 1.0f, 1.0f));  
            // Desenha o círculo na posição do mouse com a cor baseada na tonalidade HSV

            rc.hue += 1.0f;  
            // Aumenta a tonalidade para que a cor mude a cada frame
        }

        EndDrawing();  
        // Finaliza o desenho do frame atual e mostra na tela
    }

    CloseWindow();  
    // Fecha a janela e libera recursos

    return 0;
}
