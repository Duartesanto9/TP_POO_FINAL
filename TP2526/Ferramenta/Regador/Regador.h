#ifndef REGADOR_H
#define REGADOR_H
#include "../Ferramenta.h"

class Regador : public Ferramenta {
    int capacidade;
public:
    Regador();
    unique_ptr<Ferramenta> clone() const override;
    string getTipo() const override;

    // Atualizado para retornar bool (true se partiu/gastou)
    bool usar(Jardim& jardim, int l, int c) override;
};

#endif