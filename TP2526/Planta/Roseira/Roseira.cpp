#include "Roseira.h"
#include "../../Jardim/Jardim.h"

Roseira::Roseira() : Planta('r') {
    agua = Settings::Roseira::inicial_agua;
    nutrientes = Settings::Roseira::inicial_nutrientes;
}

unique_ptr<Planta> Roseira::clone() const { return make_unique<Roseira>(*this); }
string Roseira::getTipo() const { return "Roseira"; }

// Roseira é BONITA
Beleza Roseira::getBeleza() const { return Beleza::BONITA; }

void Roseira::agir(Jardim& jardim, int l, int c) {
    if (!viva) return;
    idade++;

    // 1. Metabolismo (Gasta recursos internos)
    agua -= Settings::Roseira::perda_agua;
    nutrientes -= Settings::Roseira::perda_nutrientes;

    // 2. Absorção do Solo
    if (jardim.getAgua(l, c) > 0) {
        int absA = Settings::Roseira::absorcao_agua;
        if (jardim.getAgua(l, c) < absA) absA = jardim.getAgua(l, c);
        jardim.addAgua(l, c, -absA);
        agua += absA;
    }
    if (jardim.getNutrientes(l, c) > 0) {
        int absN = Settings::Roseira::absorcao_nutrientes;
        if (jardim.getNutrientes(l, c) < absN) absN = jardim.getNutrientes(l, c);
        jardim.addNutrientes(l, c, -absN);
        nutrientes += absN;
    }

    // 3. Verificação de Morte
    bool vizinhancaCheia = true;
    // Verifica os 8 vizinhos para ver se está cercada
    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            if (i==0 && j==0) continue;
            int vL = l + i, vC = c + j;
            // Se a posição for válida e NÃO tiver planta, então não está cercada
            if (jardim.validaPosicao(vL, vC)) {
                if (jardim.getPlanta(vL, vC) == nullptr) {
                    vizinhancaCheia = false;
                }
            }
        }
    }

    if (agua <= 0 || nutrientes <= 0 ||
        nutrientes > Settings::Roseira::morre_nutrientes_maior || vizinhancaCheia) {
        viva = false;
        // Ao morrer deixa metade do que tem
        jardim.addNutrientes(l, c, nutrientes / 2);
        jardim.addAgua(l, c, agua / 2);
        return;
    }

    // 4. Multiplicação
    if (nutrientes > Settings::Roseira::multiplica_nutrientes_maior) {
        // Tenta reproduzir para 4 vizinhos diretos (cruz)
        int dL[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1};

        for(int i=0; i<4; i++) {
            int nL = l + dL[i];
            int nC = c + dC[i];

            // Só nasce em solo vazio
            if (jardim.validaPosicao(nL, nC) && jardim.getPlanta(nL, nC) == nullptr) {
                auto nova = make_unique<Roseira>();

                // Configuração da filha
                nova->agua = this->agua / 2; // Metade da água da mãe
                // Nutrientes iniciam a 25 (definido no construtor ou Settings)
                // O Settings::Roseira::nova_nutrientes (25) já está no construtor

                // Configuração da mãe após parto
                this->nutrientes = Settings::Roseira::original_nutrientes; // Fica com 100
                this->agua = this->agua / 2;

                // Move a posse da nova planta para o jardim
                jardim.adicionarPlanta(nL, nC, move(nova));
                break;
            }
        }
    }
}