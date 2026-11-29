#pragma once

#include <vector>

#include "Core/EstruturaBRep.h"

namespace Adjacencia {

std::vector<Vertice*> EV(const Aresta* a);  // 2 vértices da aresta
std::vector<Aresta*> EE(const Aresta* a);   // arestas que compartilham um vértice com 'a' (sem 'a')
std::vector<Aresta*> FE(const Face* f);     // arestas dos loops da face (sem duplicatas)

}  // namespace Adjacencia