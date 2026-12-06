#include "PonteiroNulo.hpp"

PonteiroNulo::PonteiroNulo(Vector2 pos)
    : Entidade(pos, {static_cast<float>(GetRandomValue(-180, 180)), static_cast<float>(GetRandomValue(-180, 180))}, 12.0f, GOLD) {
    if (velocidade.x == 0.0f) velocidade.x = 120.0f;
    if (velocidade.y == 0.0f) velocidade.y = -120.0f;
}

void PonteiroNulo::atualizar(float dt) {
    posicao.x += velocidade.x * dt;
    posicao.y += velocidade.y * dt;

    if (posicao.x < raio || posicao.x > 800.0f - raio) velocidade.x *= -1.0f;
    if (posicao.y < raio + 50.0f || posicao.y > 600.0f - raio) velocidade.y *= -1.0f;
}

void PonteiroNulo::desenhar() const {
    DrawPoly(posicao, 3, raio + 3.0f, static_cast<float>(GetTime() * 180.0), cor);
    DrawText("NULL", static_cast<int>(posicao.x) - 13, static_cast<int>(posicao.y) - 5, 10, BLACK);
}