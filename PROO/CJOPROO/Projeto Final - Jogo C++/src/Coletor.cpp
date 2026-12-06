#include "Coletor.hpp"

Coletor::Coletor(Vector2 pos)
    : Entidade(pos, {0.0f, 0.0f}, 18.0f, SKYBLUE),
      velocidadeBase(320.0f),
      raioPulso(0.0f),
      timerPulso(0.0f),
      pulsoAtivo(false) {}

void Coletor::atualizar(float dt) {
    velocidade = {0.0f, 0.0f};
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) velocidade.y = -1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) velocidade.y = 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) velocidade.x = -1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) velocidade.x = 1.0f;

    // Normaliza movimento diagonal para evitar velocidade maior nas diagonais
    if (velocidade.x != 0.0f && velocidade.y != 0.0f) {
        velocidade.x *= 0.7071f;
        velocidade.y *= 0.7071f;
    }

    posicao.x += velocidade.x * velocidadeBase * dt;
    posicao.y += velocidade.y * velocidadeBase * dt;

    // Limites da arena (800x600, deixando 50px superiores para o HUD)
    if (posicao.x < raio) posicao.x = raio;
    if (posicao.x > 800.0f - raio) posicao.x = 800.0f - raio;
    if (posicao.y < raio + 50.0f) posicao.y = raio + 50.0f;
    if (posicao.y > 600.0f - raio) posicao.y = 600.0f - raio;

    if (timerPulso > 0.0f) timerPulso -= dt;

    if (IsKeyPressed(KEY_SPACE) && timerPulso <= 0.0f) {
        pulsoAtivo = true;
        raioPulso = raio;
        timerPulso = 1.2f;
    }

    if (pulsoAtivo) {
        raioPulso += 450.0f * dt;
        if (raioPulso >= 130.0f) {
            pulsoAtivo = false;
            raioPulso = 0.0f;
        }
    }
}

void Coletor::desenhar() const {
    if (pulsoAtivo) {
        DrawCircleLines(static_cast<int>(posicao.x), static_cast<int>(posicao.y), raioPulso, Fade(SKYBLUE, 0.8f));
        DrawCircleLines(static_cast<int>(posicao.x), static_cast<int>(posicao.y), raioPulso - 4.0f, Fade(WHITE, 0.5f));
    }

    DrawCircleV(posicao, raio, cor);
    DrawCircleLines(static_cast<int>(posicao.x), static_cast<int>(posicao.y), raio + 3.0f, WHITE);
    DrawText("GC", static_cast<int>(posicao.x) - 10, static_cast<int>(posicao.y) - 7, 14, BLACK);
}

bool Coletor::isPulsoAtivo() const {
    return pulsoAtivo;
}

float Coletor::getRaioPulso() const {
    return raioPulso;
}