#include "Application/ConsultaAdjacencia.h"

#include <algorithm>

std::vector<Aresta*> arestasOrdenadas(const Solido& s) {
    std::vector<Aresta*> r;
    for (Aresta* a = s.arestas; a; a = a->prox) r.push_back(a);
    std::sort(r.begin(), r.end(), [](const Aresta* x, const Aresta* y) { return x->id < y->id; });
    return r;
}

std::vector<Face*> facesOrdenadas(const Solido& s) {
    std::vector<Face*> r;
    for (Face* f = s.faces; f; f = f->prox) r.push_back(f);
    std::sort(r.begin(), r.end(), [](const Face* x, const Face* y) { return x->id < y->id; });
    return r;
}

ResultadoAdjacencia consultaAdjacencia(const Solido& s, OperadorAdj op, int indice) {
    ResultadoAdjacencia r;
    r.op = op;
    if (op == OperadorAdj::FE) {
        auto fs = facesOrdenadas(s);
        if (indice < 0 || indice >= static_cast<int>(fs.size())) return r;
        r.face = fs[indice];
        r.arestas = Adjacencia::FE(r.face);
    } else {
        auto as = arestasOrdenadas(s);
        if (indice < 0 || indice >= static_cast<int>(as.size())) return r;
        r.aresta = as[indice];
        if (op == OperadorAdj::EV) r.vertices = Adjacencia::EV(r.aresta);
        else r.arestas = Adjacencia::EE(r.aresta);
    }
    r.valido = true;
    return r;
}