#include "raylib.h"
#include "Jogo.hpp"

int main() {
    InitWindow(800, 600, "Cyber-Garbage Collector - Projeto POO C++");
    SetTargetFPS(60);

    Jogo jogo;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        jogo.atualizar(dt);
        jogo.desenhar();
    }

    CloseWindow();
    return 0;
}