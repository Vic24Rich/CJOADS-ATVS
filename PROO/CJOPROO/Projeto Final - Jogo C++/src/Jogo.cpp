#include "Jogo.hpp"
#include <algorithm>

Jogo::Jogo()
    : estadoAtual(MENU),
      pontuacao(0),
      highScore(0),
      ramOcupada(0),
      timerSpawn(0.0f),
      botaoMenu{275.0f, 415.0f, 250.0f, 45.0f} {}

void Jogo::atualizarHighScore() {
    if (pontuacao > highScore) {
        highScore = pontuacao;
    }
}

void Jogo::iniciarPartida() {
    jogador = std::make_unique<Coletor>(Vector2{400.0f, 300.0f});
    leaks.clear();
    ponteiros.clear();
    pontuacao = 0;
    ramOcupada = 10;
    timerSpawn = 0.0f;
    motivoDerrota.clear();

    for (int i = 0; i < 3; i++) {
        leaks.push_back(std::make_unique<MemoryLeak>(
            Vector2{static_cast<float>(GetRandomValue(60, 740)), static_cast<float>(GetRandomValue(100, 540))}
        ));
    }

    ponteiros.push_back(std::make_unique<PonteiroNulo>(Vector2{100.0f, 100.0f}));
    estadoAtual = JOGANDO;
}

void Jogo::voltarAoMenu() {
    atualizarHighScore();
    leaks.clear();
    ponteiros.clear();
    jogador.reset();
    ramOcupada = 0;
    timerSpawn = 0.0f;
    estadoAtual = MENU;
}

void Jogo::atualizar(float dt) {
    if (estadoAtual == MENU) {
        if (IsKeyPressed(KEY_ENTER)) iniciarPartida();
        return;
    }

    if (estadoAtual == GAMEOVER) {
        if (IsKeyPressed(KEY_R)) {
            iniciarPartida();
            return;
        }

        Vector2 mousePos = GetMousePosition();
        if (CheckCollisionPointRec(mousePos, botaoMenu) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            voltarAoMenu();
        }
        return;
    }

    jogador->atualizar(dt);

    timerSpawn += dt;
    if (timerSpawn >= 2.2f) {
        timerSpawn = 0.0f;
        leaks.push_back(std::make_unique<MemoryLeak>(
            Vector2{static_cast<float>(GetRandomValue(60, 740)), static_cast<float>(GetRandomValue(100, 540))}
        ));

        if (GetRandomValue(0, 100) < 35 && ponteiros.size() < 6) {
            ponteiros.push_back(std::make_unique<PonteiroNulo>(
                Vector2{static_cast<float>(GetRandomValue(60, 740)), static_cast<float>(GetRandomValue(100, 540))}
            ));
        }
    }

    int consumoTotal = 0;
    for (auto& leak : leaks) {
        leak->atualizar(dt);
        consumoTotal += leak->getConsumoRAM();

        if (jogador->isPulsoAtivo()) {
            if (CheckCollisionCircles(jogador->getPosicao(), jogador->getRaioPulso(), leak->getPosicao(), leak->getRaio())) {
                leak->desativar();
                pontuacao += 100;
                atualizarHighScore();
            }
        }
    }

    leaks.erase(
        std::remove_if(leaks.begin(), leaks.end(),
            [](const std::unique_ptr<MemoryLeak>& l) { return !l->isAtiva(); }),
        leaks.end()
    );

    for (auto& ptr : ponteiros) {
        ptr->atualizar(dt);
        if (jogador->verificarColisao(*ptr)) {
            atualizarHighScore();
            motivoDerrota = "FATAL ERROR: Segmentation Fault (Colisao com Ponteiro Nulo)!";
            estadoAtual = GAMEOVER;
        }
    }

    ramOcupada = consumoTotal;
    if (ramOcupada >= 100) {
        ramOcupada = 100;
        atualizarHighScore();
        motivoDerrota = "FATAL ERROR: Out of Memory (Estouro da Memoria)!";
        estadoAtual = GAMEOVER;
    }
}

void Jogo::desenhar() const {
    BeginDrawing();
    ClearBackground(Color{15, 18, 28, 255});

    for (int x = 0; x < 800; x += 40) DrawLine(x, 50, x, 600, Color{25, 30, 45, 255});
    for (int y = 50; y < 600; y += 40) DrawLine(0, y, 800, y, Color{25, 30, 45, 255});

    if (estadoAtual == MENU) {
        DrawText("CYBER-GARBAGE COLLECTOR", 160, 150, 34, SKYBLUE);
        DrawText(TextFormat("MAIOR SCORE: %05d", highScore), 285, 200, 22, GOLD);
        DrawText("Libere os Memory Leaks (quadrados vermelhos) usando ESPACO.", 145, 250, 18, LIGHTGRAY);
        DrawText("Desvie dos Ponteiros Nulos (triangulos amarelos).", 185, 280, 18, GOLD);
        DrawText("Mova-se com W, A, S, D ou Setas.", 245, 310, 18, WHITE);
        DrawText("Pressione [ENTER] para iniciar a alocacao", 205, 390, 20, GREEN);
    } else if (estadoAtual == JOGANDO) {
        for (const auto& leak : leaks) leak->desenhar();
        for (const auto& ptr : ponteiros) ptr->desenhar();
        if (jogador) jogador->desenhar();

        DrawRectangle(0, 0, 800, 50, Color{10, 12, 18, 255});
        DrawLine(0, 50, 800, 50, SKYBLUE);
        DrawText(TextFormat("PONTOS: %05d", pontuacao), 20, 15, 20, WHITE);
        DrawText(TextFormat("RECORD: %05d", highScore), 220, 15, 20, GOLD);

        DrawText("USO DE RAM:", 430, 15, 20, LIGHTGRAY);
        DrawRectangle(570, 12, 200, 25, DARKGRAY);
        Color corBarra = (ramOcupada < 60) ? GREEN : (ramOcupada < 85 ? ORANGE : RED);
        DrawRectangle(570, 12, ramOcupada * 2, 25, corBarra);
        DrawRectangleLines(570, 12, 200, 25, WHITE);
        DrawText(TextFormat("%d%%", ramOcupada), 650, 16, 18, WHITE);
    } else if (estadoAtual == GAMEOVER) {
        DrawText("SYSTEM CRASH", 175, 145, 32, RED);
        DrawText(motivoDerrota.c_str(), 130, 200, 18, WHITE);
        DrawText(TextFormat("Pontuacao Final: %05d", pontuacao), 260, 245, 22, SKYBLUE);
        DrawText(TextFormat("Maior Score Atingido: %05d", highScore), 235, 280, 22, GOLD);
        DrawText("Pressione [R] para reiniciar o sistema", 220, 340, 20, GREEN);

        // Botão interativo para retornar ao menu inicial
        bool hoverBotao = CheckCollisionPointRec(GetMousePosition(), botaoMenu);
        Color corFundoBotao = hoverBotao ? SKYBLUE : Color{25, 35, 55, 255};
        Color corTextoBotao = hoverBotao ? BLACK : WHITE;

        DrawRectangleRec(botaoMenu, corFundoBotao);
        DrawRectangleLinesEx(botaoMenu, 2.0f, SKYBLUE);
        DrawText("VOLTAR AO MENU",
                 static_cast<int>(botaoMenu.x) + 42,
                 static_cast<int>(botaoMenu.y) + 12,
                 20,
                 corTextoBotao);
    }

    EndDrawing();
}