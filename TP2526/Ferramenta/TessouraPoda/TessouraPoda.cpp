#include "TessouraPoda.h"
#include "../../Jardim/Jardim.h"
#include "../../Planta/Planta.h"
#include <iostream>

TessouraPoda::TessouraPoda() : Ferramenta('t') {}

unique_ptr<Ferramenta> TessouraPoda::clone() const { return make_unique<TessouraPoda>(*this); }
string TessouraPoda::getTipo() const { return "Tesoura de Poda"; }

bool TessouraPoda::usar(Jardim& jardim, int l, int c) {
    Planta* p = jardim.getPlanta(l, c);
    if (p != nullptr) {
        // Agora usa o método polimórfico getBeleza() em vez de verificar o tipo string
        if (p->getBeleza() == Beleza::FEIA) {
            jardim.removerPlanta(l, c);
            cout << "Planta feia cortada com sucesso!" << endl;
        } else {
            cout << "Esta planta nao e feia (e "
                      << (p->getBeleza() == Beleza::BONITA ? "Bonita" : "Neutra")
                      << "), a tesoura recusa-se a cortar." << endl;
        }
    } else {
        cout << "Nao ha planta aqui para podar." << endl;
    }
    return false; // Tesoura nunca gasta
}