#ifndef COLETOR_HPP
#define COLETOR_HPP

#include "Entidade.hpp"

class Coletor : public Entidade {
private:
    float velocidadeBase;
    float raioPulso;
    float timerPulso;
    bool pulsoAtivo;

public:
    explicit Coletor(Vector2 pos);

    void atualizar(float dt) override;
    void desenhar() const override;

    bool isPulsoAtivo() const;
    float getRaioPulso() const;
};

#endif