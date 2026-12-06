#ifndef PONTEIRO_NULO_HPP
#define PONTEIRO_NULO_HPP

#include "Entidade.hpp"

class PonteiroNulo : public Entidade {
public:
    explicit PonteiroNulo(Vector2 pos);

    void atualizar(float dt) override;
    void desenhar() const override;
};

#endif