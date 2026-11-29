#pragma once

#include <vector>

#include "Core/EstruturaBRep.h"

namespace Adjacencia {

std::vector<Vertice *> EV(const Aresta *a); // vértices da aresta
std::vector<Aresta *> EE(const Aresta *a);  // arestas adjacentes à aresta
std::vector<Face *> FE(const Aresta *a);    // faces da aresta

} // namespace Adjacencia
