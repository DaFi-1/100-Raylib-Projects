// ================= BOTÕES DO MOUSE =================
bool IsMouseButtonPressed(int button);   // Apertou UMA vez (1 frame)
bool IsMouseButtonDown(int button);      // Está segurando
bool IsMouseButtonReleased(int button);  // Soltou UMA vez (1 frame)
bool IsMouseButtonUp(int button);        // NÃO está apertado
                                         //
// ================= POSIÇÃO DO MOUSE =================
int GetMouseX(void);                     // Posição X atual do mouse
int GetMouseY(void);                     // Posição Y atual do mouse
Vector2 GetMousePosition(void);          // Posição X e Y juntas (Vector2)
Vector2 GetMouseDelta(void);             // Quanto o mouse se moveu desde o último frame



//note

    Linha para sair no KEY_Q dentro da janela -----  if (IsKeyPressed(KEY_Q)) {break;}  
    Como da um sleep com raylib -------------------  WaitTime(float time)
    Funcao para Desenhar um setor circuloar -------  DrawCircleSector()




        if (IsMouseButtonPressed(MOUSE_BUTTON_SIDE)) {printf("oioioioi");}  
        if (IsMouseButtonPressed(MOUSE_BUTTON_EXTRA)) { btn6.color = GREEN; }  

------------------------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------------------------------------------------------------------------------------------------------------------
------------------------------------------------------------------------------------------------------------------------------------------------------------------------

MOUSE_LEFT_BUTTON    // Botão esquerdo
MOUSE_RIGHT_BUTTON   // Botão direito
MOUSE_MIDDLE_BUTTON  // Botão do meio (scroll)
MOUSE_BUTTON_SIDE    // Botão lateral (mouse gamer)
MOUSE_BUTTON_EXTRA   // Botão extra (mouse gamer)
MOUSE_BUTTON_FORWARD // Avançar
MOUSE_BUTTON_BACK    // Voltar
                     //
// Input-related functions: mouse
                                         //
// ================= CONTROLE DO MOUSE =================
void SetMousePosition(int x, int y);     // Força o mouse para X e Y
void SetMouseOffset(int offsetX, int offsetY); // Desloca a origem do mouse
void SetMouseScale(float scaleX, float scaleY); // Escala o movimento do mouse
// ================= SCROLL (RODINHA) =================
float GetMouseWheelMove(void);           // Movimento do scroll (X ou Y, o maior)
Vector2 GetMouseWheelMoveV(void);        // Movimento do scroll em X e Y
// ================= CURSOR =================
void SetMouseCursor(int cursor);         // Troca o cursor do mouse (arrow, hand, etc)



    char        -> %c   
    int         -> %d   
    int         -> %i   
    float       -> %f   
    double      -> %lf 
    char[]      -> %s   

