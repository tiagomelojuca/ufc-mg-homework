#pragma once

#include <vector>

#include "Core/EstruturaBRep.h"

struct Contagem {
    int v = 0, e = 0, f = 0;
    int euler() const { return v - e + f; }
};

// Gerência de memória e listas encadeadas (new/addlist/addhe/delhe/del dos slides).
class Modelo {
public:
    Modelo() = default;
    ~Modelo();
    Modelo(const Modelo&) = delete;
    Modelo& operator=(const Modelo&) = delete;

    Solido* novoSolido();
    Face* novaFace(Solido* onde);
    Ciclo* novoCiclo(Face* onde);
    Aresta* novaAresta(Solido* onde);
    Vertice* novoVertice(Solido* onde);
    SemiAresta* novaSemiAresta();

    SemiAresta* addhe(Aresta* e, Vertice* v, SemiAresta* onde, Sinal sinal);
    SemiAresta* delhe(SemiAresta* he);  // TODO

    void removeAresta(Aresta* e, Solido* s);  // TODO

    // Funções de busca
    Solido* getSolido(Id id) const;
    Face* fface(Solido* s, Id id) const;
    SemiAresta* fhe(Face* f, Id v1, Id v2) const;

    static Contagem contar(const Solido& s);
    // Verifica consistência dos ponteiros (prox/ant, pares, ciclos).
    static bool consistente(const Solido& s);

    Solido* primeiroSolido() const { return primeiros_; }
    void limpa();

private:
    Solido* primeiros_ = nullptr;  // firsts
    std::vector<SemiAresta*> semiArestas_;
    Id proxIdAresta_ = 1;
};