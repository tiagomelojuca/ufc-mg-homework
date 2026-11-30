#pragma once

#include "Core/EstruturaBRep.h"

namespace Analise {

// Área de uma face (loop externo, leque de triângulos a partir do primeiro vértice).
double areaFace(const Face& f);
// Soma das áreas de todas as faces do sólido.
double areaSuperficie(const Solido& s);
// Normal unitária da face
Vetor3D normalFace(const Face& f);

}  // namespace Analise