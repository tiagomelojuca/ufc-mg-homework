#include "UI/ConstrutorCena.h"

namespace ConstrutorCena {

void grade(Cena& c, int metade, float passo, CorRGB cor) {
    const double e = metade * passo;
    for (int i = -metade; i <= metade; ++i) {
        c.linhas.push_back({{i * double(passo), -e, 0}, {i * double(passo), e, 0}, cor, 1.0f});
        c.linhas.push_back({{-e, i * double(passo), 0}, {e, i * double(passo), 0}, cor, 1.0f});
    }
}

void solido(Cena& c, const Solido& s, CorRGB cor, float espessura) {
    for (const Aresta* a = s.arestas; a; a = a->prox) {
        if (!a->he1 || !a->he2) continue;
        c.linhas.push_back({a->he1->vertice->coord, a->he2->vertice->coord, cor, espessura});
    }
}

void todosSolidos(Cena& c, const Modelo& m, CorRGB cor, float espessura) {
    for (const Solido* s = m.primeiroSolido(); s; s = s->prox) solido(c, *s, cor, espessura);
}

void destaque(Cena& c, const ResultadoAdjacencia& r, CorRGB cor1, CorRGB cor2, float espSelecao,
              float espAdjacencia, float tamanhoPonto) {
    if (!r.valido) return;
    auto linhaAresta = [&](const Aresta* a, CorRGB cor, float esp) {
        if (a && a->he1 && a->he2) c.linhas.push_back({a->he1->vertice->coord, a->he2->vertice->coord, cor, esp});
    };

    for (const Aresta* a : r.arestas) linhaAresta(a, cor2, espAdjacencia);
    for (const Vertice* v : r.vertices) c.pontos.push_back({v->coord, cor2, tamanhoPonto});

    if (r.aresta) linhaAresta(r.aresta, cor1, espSelecao);
    if (r.face && r.face->cicloExterno && r.face->cicloExterno->semiAresta) {
        const SemiAresta* ini = r.face->cicloExterno->semiAresta;
        Vetor3D centro;
        int n = 0;
        const SemiAresta* h = ini;
        do {
            centro.x += h->vertice->coord.x;
            centro.y += h->vertice->coord.y;
            centro.z += h->vertice->coord.z;
            ++n;
        } while ((h = h->prox) != ini);
        centro = {centro.x / n, centro.y / n, centro.z / n};
        h = ini;
        do {
            c.linhas.push_back({centro, h->vertice->coord, cor1, espSelecao});
        } while ((h = h->prox) != ini);
        c.pontos.push_back({centro, cor1, tamanhoPonto * 0.7f});
    }
}

void curva(Cena& c, const CurvaBezier& cv, CorRGB corCurva, CorRGB corPoligono, bool poligono, float espessura) {
    auto pts = cv.amostra();
    for (const auto& s : cv.segmentos()) c.linhas.push_back({pts[s.a], pts[s.b], corCurva, espessura * 1.5f});
    if (!poligono) return;
    for (const auto& s : cv.poligonoControle())
        c.linhas.push_back({cv.controle[s.a], cv.controle[s.b], corPoligono, 1.0f});
    for (const auto& p : cv.controle) c.pontos.push_back({p, corPoligono, 6.0f});
}

void superficie(Cena& c, const SuperficieBezier& s, CorRGB corSuperficie, CorRGB corGrade, bool grade,
                float espessura) {
    auto pts = s.amostra();
    for (const auto& seg : s.isolinhas()) c.linhas.push_back({pts[seg.a], pts[seg.b], corSuperficie, espessura});
    if (!grade) return;
    for (const auto& seg : s.poligonoControle())
        c.linhas.push_back({s.controle[seg.a], s.controle[seg.b], corGrade, 1.0f});
    for (const auto& p : s.controle) c.pontos.push_back({p, corGrade, 6.0f});
}

}  // namespace ConstrutorCena