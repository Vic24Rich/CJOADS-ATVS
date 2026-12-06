#include "MemoryLeak.hpp"
#include <cstdio>

MemoryLeak::MemoryLeak(Vector2 pos)
    : Entidade(pos, {static_cast<float>(GetRandomValue(-40, 40)), static_cast<float>(GetRandomValue(-40, 40))}, 14.0f, RED),
      taxaCrescimento(2.5f) {
    snprintf(enderecoHex, sizeof(enderecoHex), "0x%04X", GetRandomValue(0x1000, 0xFFFF));
}

void MemoryLeak::atualizar(float dt) {
    posicao.x += velocidade.x * dt;
    posicao.y += velocidade.y * dt;

    if (posicao.x < raio || posicao.x > 800.0f - raio) velocidade.x *= -1.0f;
    if (posicao.y < raio + 50.0f || posicao.y > 600.0f - raio) velocidade.y *= -1.0f;

    if (raio < 38.0f) {
        raio += taxaCrescimento * dt;
    }
}

void MemoryLeak::desenhar() const {
    int lado = static_cast<int>(raio * 2.0f);
    int x = static_cast<int>(posicao.x - raio);
    int y = static_cast<int>(posicao.y - raio);

    DrawRectangle(x, y, lado, lado, Fade(cor, 0.7f));
    DrawRectangleLines(x, y, lado, lado, MAROON);
    DrawText(enderecoHex, static_cast<int>(posicao.x) - 20, static_cast<int>(posicao.y) - 5, 10, WHITE);
}

int MemoryLeak::getConsumoRAM() const {
    return static_cast<int>(raio * 0.5f);
}