#include "Application/Geometria.h"

#include <cmath>

Geometria::Geometria() {
    curva.controle = {{-3, -2, 0}, {-1, 3, 1}, {1, -3, 2}, {3, 2, 0}};
    curva.subdivisoes = 30;
    superficie.resolucaoU = superficie.resolucaoV = 12;
    redefineSuperficie(4, 4);
}

void Geometria::redefineSuperficie(int nu, int nv) {
    superficie.nu = nu;
    superficie.nv = nv;
    superficie.controle.clear();
    for (int i = 0; i < nu; ++i)
        for (int j = 0; j < nv; ++j) {
            double fu = nu > 1 ? double(i) / (nu - 1) : 0.0, fv = nv > 1 ? double(j) / (nv - 1) : 0.0;
            double z = 1.5 * std::sin(3.14159265358979 * fu) * std::sin(3.14159265358979 * fv);
            superficie.controle.push_back({3.0 * fu, 3.0 * fv, z});
        }
}