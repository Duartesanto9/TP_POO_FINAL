#include "FerramentaZ.h"
#include "../../Jardim/Jardim.h"
#include <iostream>


FerramentaZ::FerramentaZ() : Ferramenta('z') {}

unique_ptr<Ferramenta> FerramentaZ::clone() const {
    return make_unique<FerramentaZ>(*this);
}

string FerramentaZ::getTipo() const {
    return "Super Fertilizante Z (Area)";
}

bool FerramentaZ::usar(Jardim& jardim, int l, int c) {
    cout << "A Ferramenta Z libertou uma nuvem de nutrientes!" << endl;

    // Define o raio de ação
    int raio = 2;

    // Percorre o quadrado de raio 2 em torno da posição do jardineiro (l, c)
    for (int i = l - raio; i <= l + raio; ++i) {
        for (int j = c - raio; j <= c + raio; ++j) {

            // Verifica se a coordenada está dentro dos limites do jardim
            if (jardim.validaPosicao(i, j)) {
                jardim.addNutrientes(i, j, 50);
                jardim.addAgua(i, j, 50);
            }
        }
    }

    cout << "O solo em redor foi enriquecido (50N, 50A) e a ferramenta desfez-se." << endl;

    // Retorna true indicando que a ferramenta foi gasta e deve ser removida
    return true;
}