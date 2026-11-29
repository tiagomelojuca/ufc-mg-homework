#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

#include "Core/Analise.h"
#include "Core/GeradorPrimitivas.h"
#include "Core/OperadoresGeometricos.h"

namespace {

int falhas = 0;

void verifica(bool ok, const std::string& msg) {
    std::printf("[%s] %s\n", ok ? "OK" : "FALHA", msg.c_str());
    if (!ok) ++falhas;
}

bool perto(double a, double b, double tol = 1e-9) { return std::fabs(a - b) <= tol; }
bool pertoV(const Vetor3D& a, const Vetor3D& b, double tol = 1e-9) {
    return perto(a.x, b.x, tol) && perto(a.y, b.y, tol) && perto(a.z, b.z, tol);
}

Vertice* vertice(Solido& s, Id id) {
    for (Vertice* v = s.vertices; v; v = v->prox)
        if (v->id == id) return v;
    return nullptr;
}

}  // namespace

int main() {
    using namespace Geometricos;

    Modelo m;
    Solido* s = GeradorPrimitivas::bloco(m, 2, 2, 2);
    verifica(s != nullptr, "bloco 2x2x2 gerado");
    if (!s) return 1;

    verifica(perto(Analise::areaSuperficie(*s), 24.0), "area inicial == 24");

    // Translação: cada vértice deslocado exatamente uma vez
    Modelo mref;
    Solido* ref = GeradorPrimitivas::bloco(mref, 2, 2, 2);
    translacao(*s, 1.5, -2.0, 3.0);
    bool umaVez = true;
    for (Vertice* v = ref->vertices; v; v = v->prox) {
        Vertice* w = vertice(*s, v->id);
        umaVez = umaVez && w && pertoV(w->coord, {v->coord.x + 1.5, v->coord.y - 2.0, v->coord.z + 3.0});
    }
    verifica(umaVez, "translacao: cada vertice deslocado exatamente uma vez");
    verifica(pertoV(centroide(*s), {2.5, -1.0, 4.0}), "translacao: centroide deslocado");
    verifica(perto(Analise::areaSuperficie(*s), 24.0), "area apos translacao == 24");

    // Rotação em torno do centroide: centroide e área preservados
    Vetor3D c0 = centroide(*s);
    rotacao(*s, 37.0, {1, 2, 3}, Pivo::Centroide);
    verifica(pertoV(centroide(*s), c0), "rotacao (centroide): centroide preservado");
    verifica(perto(Analise::areaSuperficie(*s), 24.0), "area apos rotacao == 24");
    rotacao(*s, 20.0, {0, 1, 1}, Pivo::Origem);  // em torno da origem também preserva a área
    verifica(perto(Analise::areaSuperficie(*s), 24.0), "area apos rotacao (origem) == 24");

    // Escala uniforme 2x em torno do centroide
    Vetor3D c1 = centroide(*s);
    escala(*s, 2, 2, 2, Pivo::Centroide);
    verifica(pertoV(centroide(*s), c1), "escala (centroide): centroide preservado");
    double area = Analise::areaSuperficie(*s);
    std::printf("  area apos escala 2x = %.6f (esperado 96)\n", area);
    verifica(perto(area, 96.0), "area apos escala 2x == 96");

    // Topologia intacta
    Contagem c = Modelo::contar(*s);
    verifica(c.v == 8 && c.e == 12 && c.f == 6 && c.euler() == 2 && Modelo::consistente(*s),
             "topologia intacta (8/12/6, Euler 2)");

    // Pivôs: escala 2x em bloco com canto na origem
    {
        Modelo ma, mb;
        Solido* a = GeradorPrimitivas::bloco(ma, 2, 2, 2);
        Solido* b = GeradorPrimitivas::bloco(mb, 2, 2, 2);
        escala(*a, 2, 2, 2, Pivo::Origem);
        escala(*b, 2, 2, 2, Pivo::Centroide);
        verifica(pertoV(centroide(*a), {2, 2, 2}), "escala pela origem: centroide vai a (2,2,2)");
        verifica(pertoV(centroide(*b), {1, 1, 1}), "escala pelo centroide: centroide fica em (1,1,1)");
    }

    // Rotação 90° em Z em torno da origem: (2,0,0) -> (0,2,0)
    {
        Modelo mr;
        Solido* r = GeradorPrimitivas::bloco(mr, 2, 2, 2);
        rotacaoZ(*r, 90.0);
        verifica(pertoV(vertice(*r, 2)->coord, {0, 2, 0}), "rotacaoZ(90): (2,0,0) -> (0,2,0)");
        Solido* r2 = GeradorPrimitivas::bloco(mr, 2, 2, 2, 2);
        rotacaoX(*r2, 90.0);
        rotacaoY(*r2, 90.0);
        verifica(perto(Analise::areaSuperficie(*r2), 24.0), "rotacaoX/Y preservam area");
    }

    std::printf(falhas ? "\n%d falha(s)\n" : "\nTodos os testes passaram\n", falhas);
    return falhas ? 1 : 0;
}