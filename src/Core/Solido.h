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

    // Tira o sólido da lista (ele deixa de existir para busca, desenho e salvamento).
    // ATENÇÃO: não libera a memória dele (isso exigiria o Solido.cpp); limpa() não o alcança mais.
    bool desligaSolido(Solido* s) {
        if (!s || getSolido(s->id) != s) return false;
        if (s->ant) s->ant->prox = s->prox;
        else if (primeiros_ == s) primeiros_ = s->prox;
        if (s->prox) s->prox->ant = s->ant;
        s->prox = s->ant = nullptr;
        return true;
    }
    void limpa();

private:
    Solido* primeiros_ = nullptr;  // firsts
    std::vector<SemiAresta*> semiArestas_;
    Id proxIdAresta_ = 1;
};  