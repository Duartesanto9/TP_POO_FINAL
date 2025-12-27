#include "Ferramenta.h"

// Inicialização da variável estática
// A primeira ferramenta terá o ID 1, conforme o enunciado
int Ferramenta::proximoID = 1;

Ferramenta::Ferramenta(char s) : simbolo(s) {
    // Atribui o ID atual e incrementa para a próxima ferramenta
    numeroSerie = proximoID++;
}

Ferramenta::~Ferramenta() {
    // Destrutor virtual padrão
}

int Ferramenta::getNumeroSerie() const {
    return numeroSerie;
}

char Ferramenta::getSimbolo() const {
    return simbolo;
}