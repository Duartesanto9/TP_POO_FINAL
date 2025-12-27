#include "ErvaDaninha.h"
#include "../../Jardim/Jardim.h"

ErvaDaninha::ErvaDaninha() : Planta('e'), instantesSemMultiplicar(0) {
    agua = Settings::ErvaDaninha::inicial_agua;
    nutrientes = Settings::ErvaDaninha::inicial_nutrientes;
}

unique_ptr<Planta> ErvaDaninha::clone() const { return make_unique<ErvaDaninha>(*this); }
string ErvaDaninha::getTipo() const { return "Erva Daninha"; }

// Erva Daninha é FEIA
Beleza ErvaDaninha::getBeleza() const { return Beleza::FEIA; }

void ErvaDaninha::agir(Jardim& jardim, int l, int c) {
    if (!viva) return;
    idade++;
    instantesSemMultiplicar++;

    // 1. Absorção (pequena quantidade)
    if (jardim.getAgua(l, c) > 0) {
        jardim.addAgua(l, c, -Settings::ErvaDaninha::absorcao_agua);
        agua += Settings::ErvaDaninha::absorcao_agua;
    }
    if (jardim.getNutrientes(l, c) > 0) {
        jardim.addNutrientes(l, c, -Settings::ErvaDaninha::absorcao_nutrientes);
        nutrientes += Settings::ErvaDaninha::absorcao_nutrientes;
    }

    // 2. Morte por Velhice
    if (idade >= Settings::ErvaDaninha::morre_instantes) {
        viva = false;
        return;
    }

    // 3. Multiplicação Invasora
    if (nutrientes > Settings::ErvaDaninha::multiplica_nutrientes_maior &&
        instantesSemMultiplicar >= Settings::ErvaDaninha::multiplica_instantes) {

        int dL[] = {-1, 1, 0, 0};
        int dC[] = {0, 0, -1, 1};

        for(int i=0; i<4; i++) {
            int nL = l + dL[i];
            int nC = c + dC[i];

            if (jardim.validaPosicao(nL, nC)) {
                // Se houver planta vizinha, MATA-A (remove e apaga)
                if (jardim.getPlanta(nL, nC) != nullptr) {
                    jardim.removerPlanta(nL, nC); // unique_ptr sai de escopo e deleta memória
                }

                // Cria nova erva
                auto nova = make_unique<ErvaDaninha>();
                // Nova começa com valores base (5/5), mãe mantém os dela

                jardim.adicionarPlanta(nL, nC, std::move(nova));
                instantesSemMultiplicar = 0;
                break; // Multiplica apenas uma vez por turno
            }
        }
    }
}