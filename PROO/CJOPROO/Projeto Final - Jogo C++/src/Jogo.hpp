#ifndef JOGO_HPP
#define JOGO_HPP

#include "Coletor.hpp"
#include "MemoryLeak.hpp"
#include "PonteiroNulo.hpp"
#include <vector>
#include <memory>
#include <string>

class Jogo {
private:
    enum Estado {
        MENU,
        JOGANDO,
        GAMEOVER
    };

    Estado estadoAtual;
    std::unique_ptr<Coletor> jogador;
    std::vector<std::unique_ptr<MemoryLeak>> leaks;
    std::vector<std::unique_ptr<PonteiroNulo>> ponteiros;

    int pontuacao;
    int highScore;
    int ramOcupada;
    float timerSpawn;
    std::string motivoDerrota;
    Rectangle botaoMenu;

    void atualizarHighScore();

public:
    Jogo();

    void iniciarPartida();
    void voltarAoMenu();
    void atualizar(float dt);
    void desenhar() const;
};

#endif