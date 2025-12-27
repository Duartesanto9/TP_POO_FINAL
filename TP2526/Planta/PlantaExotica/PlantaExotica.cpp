#include "PlantaExotica.h"
#include "../../Jardim/Jardim.h"
#include <iostream>

PlantaExotica::PlantaExotica() : Planta('x'), contadorRelogio(0) {
    // Valores iniciais (Podes ajustar ou criar uma classe Settings para isto)
    agua = 50;
    nutrientes = 50;
    viva = true;
}

unique_ptr<Planta> PlantaExotica::clone() const {
    return make_unique<PlantaExotica>(*this);
}

string PlantaExotica::getTipo() const {
    return "Planta Carnivora (Exotica)";
}

Beleza PlantaExotica::getBeleza() const {
    return Beleza::BONITA;
}

void PlantaExotica::agir(Jardim& jardim, int l, int c) {
    // Consumo basico de sobrevivência (opcional, para não ser imortal)
    agua -= 1;
    nutrientes -= 1;

    // Verificar morte por falta de recursos
    if (agua <= 0 || nutrientes <= 0) {
        viva = false;
        return;
    }

    // Lógica Carnívora (A cada 5 instantes)
    contadorRelogio++;

    if (contadorRelogio >= 5) {
        cout << "A Planta Carnivora em " << (char)('A' + l) << (char)('A' + c) << " atacou a vizinhanca!\n";

        // Reset do contador
        contadorRelogio = 0;

        // Iterar sobre vizinhos (quadrado 3x3 à volta, ignorando o centro)
        for (int i = l - 1; i <= l + 1; ++i) {
            for (int j = c - 1; j <= c + 1; ++j) {
                // Ignorar a própria posição
                if (i == l && j == c) continue;

                if (jardim.validaPosicao(i, j)) {
                    Planta* vizinha = jardim.getPlanta(i, j);

                    if (vizinha != nullptr && vizinha->estaViva()) {
                        // Cálculos para retirar metade
                        // NOTA: Isto requer acesso a 'agua' e 'nutrientes' da vizinha.
                        // Se der erro de compilação, muda 'agua' para public em Planta.h
                        // ou usa um const_cast sujo: const_cast<int&>(vizinha->getAgua()) ...

                        // Assumindo acesso ou usando método hipotético de retirar:
                        // Como não tens setters na classe base, estou a forçar o conceito:

                        // 1. Ler valores
                        int rouboAgua = vizinha->getAgua() / 2;
                        int rouboNutrientes = vizinha->getNutrientes() / 2;

                        // 2. Adicionar a si mesma
                        this->agua += rouboAgua;
                        this->nutrientes += rouboNutrientes;

                        // 3. Remover da vizinha (Aqui precisas de acesso aos atributos protected de outra instância)
                        // Opção A: Se mudaste 'protected' para 'public' no Planta.h:
                        // vizinha->agua -= rouboAgua;
                        // vizinha->nutrientes -= rouboNutrientes;

                        // Opção B (Truque apenas se não quiseres mudar o .h, mas não recomendado):
                        // Como não tenho acesso aos setters, deixo aqui o aviso.
                        // Para este código funcionar, tens de adicionar:
                        // virtual void drenar(int a, int n) { agua -= a; nutrientes -= n; }
                        // na classe Planta.h e chamar aqui:

                        // Exemplo de chamada se criares o método 'drenar' na classe Planta:
                        vizinha->drenar(rouboAgua, rouboNutrientes);
                    }
                }
            }
        }
    }
}