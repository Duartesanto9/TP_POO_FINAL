#ifndef SIMULADOR_H
#define SIMULADOR_H

#include "../Jardim/Jardim.h"
#include "../Jardineiro/Jardineiro.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

class Simulador {
private:
    unique_ptr<Jardim> jardim;
    Jardineiro jardineiro;
    map<string, unique_ptr<Jardim>> copiasJardim;

    bool terminado;
    int turno;

    // Estado do Jardineiro no Jardim
    bool jardineiroNoJardim;
    bool jaSaiuNesteTurno;
    bool jaEntrouNesteTurno;

    // Contadores de Ações por Turno
    int colheContador;
    int plantaContador;
    int movimentoContador;

    // Helpers
    bool validaJardim() const;
    void spawnFerramenta(); // Cria ferramenta mágica aleatória

public:
    Simulador();
    ~Simulador();

    bool naoTermina() const;
    void fazOpe(const string &linha);

    // --- Comandos ---

    // Configuração e Tempo
    void comandoJardim(const string &args);
    void avanca(const string &args);

    // Informação
    void lplantas();
    void lplanta(const string &args);
    void larea();
    void lsolo(const string &args);
    void lferr();

    // Ações
    void colhe(const string &args);
    void plantaCmd(const string &args);
    void larga();
    void pega(const string &args);
    void compra(const string &args);

    // Movimento
    void move(const string &args);
    void entra(const string &args);
    void sai();

    // Persistência e Sistema
    void grava(const string &args);
    void recupera(const string &args);
    void apaga(const string &args);
    void executa(const string &args);
    void fim();
};

#endif // SIMULADOR_H