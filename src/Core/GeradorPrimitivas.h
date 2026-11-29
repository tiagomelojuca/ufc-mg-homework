#pragma once

#include "Core/Solido.h"

namespace GeradorPrimitivas {

Solido *bloco(Modelo &m, double largura, double altura, double profundidade);
Solido *esfera(Modelo &m, double raio, int meridianos, int paralelos);
Solido *cilindro(Modelo &m, double raio, double altura, int divisoes);

} // namespace GeradorPrimitivas
