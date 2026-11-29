#include "Core/Solido.h"

SemiAresta *SemiAresta::par() const { return nullptr; } // TODO

Modelo::~Modelo() { limpa(); }

Solido *Modelo::novoSolido() { return nullptr; }           // TODO
Face *Modelo::novaFace(Solido *) { return nullptr; }       // TODO
Ciclo *Modelo::novoCiclo(Face *) { return nullptr; }       // TODO
Aresta *Modelo::novaAresta(Solido *) { return nullptr; }   // TODO
Vertice *Modelo::novoVertice(Solido *) { return nullptr; } // TODO
SemiAresta *Modelo::novaSemiAresta() { return nullptr; }   // TODO

SemiAresta *Modelo::addhe(Aresta *, Vertice *, SemiAresta *, Sinal) {
  return nullptr;
}                                                           // TODO
SemiAresta *Modelo::delhe(SemiAresta *) { return nullptr; } // TODO
void Modelo::removeAresta(Aresta *, Solido *) {}            // TODO

Solido *Modelo::getSolido(Id) const { return nullptr; }           // TODO
Face *Modelo::fface(Solido *, Id) const { return nullptr; }       // TODO
SemiAresta *Modelo::fhe(Face *, Id, Id) const { return nullptr; } // TODO

void Modelo::limpa() {} // TODO
