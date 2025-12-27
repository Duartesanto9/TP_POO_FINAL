//
// Created by duart on 30/10/2025.
//

#ifndef JARDINEIRO_H
#define JARDINEIRO_H

#include "../Settings.h"
#include "../Ferramenta/Ferramenta.h"
#include <vector>
#include <memory>
#include <string>

class Jardineiro {
private:
    int linha, coluna;
    vector<unique_ptr<Ferramenta>> mochila;
    Ferramenta* ferramentaNaMao; // Apontador para uma ferramenta dentro da mochila

public:
    Jardineiro();

    void setPosicao(int l, int c);
    int getLinha() const;
    int getColuna() const;

    void apanharFerramenta(unique_ptr<Ferramenta> f);

    // CORREÇÃO:
    // Apenas deixa de ter a ferramenta na mão (continua na mochila)
    void guardarFerramenta();

    // Remove efetivamente a ferramenta da mochila (usado quando quebra/gasta)
    unique_ptr<Ferramenta> removerFerramentaAtual();

    bool selecionarFerramenta(int serie);
    Ferramenta* getFerramentaNaMao() const;

    string listarFerramentas() const;
};

#endif
