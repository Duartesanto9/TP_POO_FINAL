#ifndef FERRAMENTA_H
#define FERRAMENTA_H

#include "../Settings.h"
#include <string>
#include <memory>
#include <set>

class Jardim;

class Ferramenta {
protected:
    int numeroSerie;
    char simbolo;
    // Removido o 'static set' incorreto e substituído por contador simples se necessário,
    // mas mantendo a estrutura pedida, focamos no método usar.
    static int proximoID;

public:
    Ferramenta(char s);
    virtual ~Ferramenta();

    virtual unique_ptr<Ferramenta> clone() const = 0;

    int getNumeroSerie() const;
    char getSimbolo() const;

    virtual string getTipo() const = 0;

    // Retorna true se a ferramenta se gastou/partiu e deve ser eliminada
    virtual bool usar(Jardim& jardim, int l, int c) = 0;
};

#endif // FERRAMENTA_H