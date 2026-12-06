#ifndef MEMORY_LEAK_HPP
#define MEMORY_LEAK_HPP

#include "Entidade.hpp"

class MemoryLeak : public Entidade {
private:
    float taxaCrescimento;
    char enderecoHex[10];

public:
    explicit MemoryLeak(Vector2 pos);

    void atualizar(float dt) override;
    void desenhar() const override;

    int getConsumoRAM() const;
};

#endif