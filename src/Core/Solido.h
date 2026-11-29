#pragma once

#include "Core/EstruturaBRep.h"

// Gerência de memória e listas encadeadas (new/addlist/addhe/delhe/del dos
// slides).
class Modelo {
public:
  ~Modelo();

  Solido *novoSolido();
  Face *novaFace(Solido *onde);
  Ciclo *novoCiclo(Face *onde);
  Aresta *novaAresta(Solido *onde);
  Vertice *novoVertice(Solido *onde);
  SemiAresta *novaSemiAresta();

  SemiAresta *addhe(Aresta *e, Vertice *v, SemiAresta *onde, Sinal sinal);
  SemiAresta *delhe(SemiAresta *he);

  void removeAresta(Aresta *e, Solido *s);

  // Funções de busca
  Solido *getSolido(Id id) const;
  Face *fface(Solido *s, Id id) const;
  SemiAresta *fhe(Face *f, Id v1, Id v2) const;

  Solido *primeiroSolido() const { return primeiros_; }
  void limpa();

private:
  Solido *primeiros_ = nullptr; // firsts
};
