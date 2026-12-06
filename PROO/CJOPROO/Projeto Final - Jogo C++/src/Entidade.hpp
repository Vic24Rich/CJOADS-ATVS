#ifndef ENTIDADE_HPP
#define ENTIDADE_HPP

#include "raylib.h"

class Entidade {
protected:
    Vector2 posicao;
    Vector2 velocidade;
    float raio;
    Color cor;
    bool ativa;

public:
    Entidade(Vector2 pos, Vector2 vel, float r, Color c);
    virtual ~Entidade() = default;

    // Métodos virtuais puros: definem o contrato polimórfico das subclasses
    virtual void atualizar(float dt) = 0;
    virtual void desenhar() const = 0;

    bool verificarColisao(const Entidade& outra) const;

    Vector2 getPosicao() const;
    float getRaio() const;
    bool isAtiva() const;
    void desativar();
};

#endif