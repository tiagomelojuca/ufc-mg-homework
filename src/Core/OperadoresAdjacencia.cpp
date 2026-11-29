#include "Core/OperadoresAdjacencia.h"

#include <algorithm>

namespace Adjacencia {

namespace {

void adiciona(std::vector<Aresta*>& v, Aresta* a) {
    if (a && std::find(v.begin(), v.end(), a) == v.end()) v.push_back(a);
}

}  // namespace

std::vector<Vertice*> EV(const Aresta* a) {
    std::vector<Vertice*> r;
    if (!a || !a->he1 || !a->he2) return r;
    r.push_back(a->he1->vertice);  // início de he1
    r.push_back(a->he2->vertice);  // início de he2 = fim de he1
    return r;
}

std::vector<Aresta*> EE(const Aresta* a) {
    std::vector<Aresta*> r;
    if (!a) return r;
    // Gira em torno de cada extremo: partindo de uma semi-aresta que sai do vértice,
    // a próxima é par()->prox (também sai do vértice).
    for (SemiAresta* inicio : {a->he1, a->he2}) {
        if (!inicio) continue;
        SemiAresta* h = inicio;
        do {
            if (h->aresta != a) adiciona(r, h->aresta);
            SemiAresta* p = h->par();
            if (!p) break;
            h = p->prox;
        } while (h && h != inicio);
    }
    return r;
}

std::vector<Aresta*> FE(const Face* f) {
    std::vector<Aresta*> r;
    if (!f) return r;
    for (Ciclo* l = f->ciclos; l; l = l->prox) {
        SemiAresta* h = l->semiAresta;
        if (!h) continue;
        do {
            adiciona(r, h->aresta);
        } while ((h = h->prox) != l->semiAresta);
    }
    return r;
}

}  // namespace Adjacencia