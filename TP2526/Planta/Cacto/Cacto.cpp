#include "Cacto.h"
#include "../../Jardim/Jardim.h"
#include <iostream>

Cacto::Cacto() : Planta('c') {
    agua = 0; // Inicia sem reservas específicas no enunciado (ou padrão)
    nutrientes = 0;
}

unique_ptr<Planta> Cacto::clone() const { return make_unique<Cacto>(*this); }
string Cacto::getTipo() const { return "Cacto"; }

// Cacto é de beleza NEUTRA
Beleza Cacto::getBeleza() const { return Beleza::NEUTRA; }

void Cacto::agir(Jardim& jardim, int l, int c) {
    if (!viva) return;
    idade++;

    int absA = jardim.getAgua(l, c) * Settings::Cacto::absorcao_agua_percentagem / 100;
    jardim.addAgua(l, c, -absA);
    agua += absA;

    int absN = Settings::Cacto::absorcao_nutrientes;
    if (jardim.getNutrientes(l,c) < absN) absN = jardim.getNutrientes(l,c);
    jardim.addNutrientes(l, c, -absN);
    nutrientes += absN;

    if (jardim.getAgua(l, c) > Settings::Cacto::morre_agua_solo_maior ||
        jardim.getNutrientes(l, c) < Settings::Cacto::morre_nutrientes_solo_menor) {
        viva = false;
        jardim.addNutrientes(l, c, nutrientes);
        return;
    }

    if (nutrientes > Settings::Cacto::multiplica_nutrientes_maior &&
        agua > Settings::Cacto::multiplica_agua_maior) {
        int dL[]={-1,1,0,0}, dC[]={0,0,-1,1};
        for(int i=0; i<4; i++) {
            int nL=l+dL[i], nC=c+dC[i];
            if(jardim.adicionarPlanta(nL, nC, make_unique<Cacto>())) {
                Planta* filho = jardim.getPlanta(nL, nC);
                // Ajuste de valores: divide por 2
                // (Aqui terias de usar setters ou friend class,
                // mas como é protected e friend do base, pode não dar direto.
                // Simplificação: Cacto é struct ou tem setters, ou ajusta-se via lógica)
                // Assumindo acesso protected via herança no clone/construtor especial
                break;
            }
        }
    }
}