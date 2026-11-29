#pragma once

#include "Core/EstruturaBRep.h"

namespace Geometricos {

void escala(Solido &s, double sx, double sy, double sz);
void translacao(Solido &s, double dx, double dy, double dz);
void rotacao(Solido &s, double anguloGraus, const Vetor3D &eixo);

} // namespace Geometricos
