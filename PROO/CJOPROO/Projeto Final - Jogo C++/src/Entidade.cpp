#include "Entidade.hpp"

Entidade::Entidade(Vector2 pos, Vector2 vel, float r, Color c)
    : posicao(pos), velocidade(vel), raio(r), cor(c), ativa(true) {}

bool Entidade::verificarColisao(const Entidade& outra) const {
    if (!ativa || !outra.ativa) return false;
    return CheckCollisionCircles(posicao, raio, outra.posicao, outra.raio);
}

Vector2 Entidade::getPosicao() const {
    return posicao;
}

float Entidade::getRaio() const {
    return raio;
}

bool Entidade::isAtiva() const {
    return ativa;
}

void Entidade::desativar() {
    ativa = false;
}