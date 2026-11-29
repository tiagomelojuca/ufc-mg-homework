#include <cmath>
#include <cstdio>
#include <string>

#include "Core/Analise.h"
#include "Core/GeradorPrimitivas.h"
#include "Core/OperadoresAdjacencia.h"

namespace {

int falhas = 0;

void verifica(bool ok, const std::string& msg) {
    std::printf("[%s] %s\n", ok ? "OK" : "FALHA", msg.c_str());
    if (!ok) ++falhas;
}

bool perto(double a, double b, double tol = 1e-9) { return std::fabs(a - b) <= tol; }

}  // namespace

int main() {
    Modelo m;
    Solido* s = GeradorPrimitivas::bloco(m, 2, 4, 3);  // 2 x 3 x 4 (largura x profundidade x altura)
    verifica(s != nullptr, "bloco gerado");
    if (!s) return 1;

    // Aresta e face de exemplo
    Aresta* a = s->arestas;
    Face* f = s->faces;
    auto ev = Adjacencia::EV(a);
    auto ee = Adjacencia::EE(a);
    auto fe = Adjacencia::FE(f);
    std::printf("  EV(aresta %d) = %zu vertices\n", a->id, ev.size());
    std::printf("  EE(aresta %d) = %zu arestas adjacentes\n", a->id, ee.size());
    std::printf("  FE(face %d)   = %zu arestas\n", f->id, fe.size());
    verifica(ev.size() == 2 && ev[0] != ev[1], "EV: 2 vertices distintos");
    verifica(ee.size() == 4, "EE: 4 arestas adjacentes");
    verifica(fe.size() == 4, "FE: 4 arestas na face");

    // Propriedades em todas as arestas/faces
    bool evOk = true, eeOk = true, simetria = true, feOk = true;
    for (Aresta* x = s->arestas; x; x = x->prox) {
        auto vs = Adjacencia::EV(x);
        auto es = Adjacencia::EE(x);
        evOk = evOk && vs.size() == 2 && vs[0] != vs[1];
        eeOk = eeOk && es.size() == 4;
        for (Aresta* y : es) {
            if (y == x) eeOk = false;
            auto volta = Adjacencia::EE(y);
            bool achou = false;
            for (Aresta* z : volta) achou = achou || z == x;
            simetria = simetria && achou;
        }
    }
    for (Face* g = s->faces; g; g = g->prox) feOk = feOk && Adjacencia::FE(g).size() == 4;
    verifica(evOk, "EV: 2 vertices distintos em todas as arestas");
    verifica(eeOk, "EE: 4 adjacentes (sem a propria) em todas as arestas");
    verifica(simetria, "EE: relacao simetrica");
    verifica(feOk, "FE: 4 arestas em todas as faces");

    // Área do bloco 2 x 3 x 4: 2*(2*3 + 2*4 + 3*4) = 52
    double area = Analise::areaSuperficie(*s);
    std::printf("  area do bloco = %.6f (esperado 52)\n", area);
    verifica(perto(area, 52.0), "area do bloco == 52");

    // Cilindro: 2 * (n/2 r^2 sin(2pi/n)) + n * (2 r sin(pi/n)) * h
    {
        Modelo mc;
        const int n = 16;
        const double r = 1.5, h = 2.0;
        Solido* c = GeradorPrimitivas::cilindro(mc, r, h, n);
        double esperado = n * r * r * std::sin(2 * M_PI / n) + n * 2 * r * std::sin(M_PI / n) * h;
        double obtido = c ? Analise::areaSuperficie(*c) : -1;
        std::printf("  area do cilindro = %.6f (esperado %.6f)\n", obtido, esperado);
        verifica(c && perto(obtido, esperado, 1e-9), "area do cilindro poligonal confere");
    }

    // Esfera: faces triangulares/quadrilateras; area ~ 4 pi r^2 (por baixo)
    {
        Modelo me;
        Solido* e = GeradorPrimitivas::esfera(me, 1.0, 32, 16);
        double obtido = e ? Analise::areaSuperficie(*e) : -1;
        double ref = 4 * M_PI;
        std::printf("  area da esfera = %.6f (4*pi = %.6f)\n", obtido, ref);
        verifica(e && obtido < ref && obtido > 0.95 * ref, "area da esfera proxima de 4*pi*r^2");
        bool fe3 = true;
        for (Face* g = e->faces; g; g = g->prox) {
            size_t k = Adjacencia::FE(g).size();
            fe3 = fe3 && (k == 3 || k == 4);
        }
        verifica(fe3, "FE da esfera: faces com 3 ou 4 arestas");
    }

    std::printf(falhas ? "\n%d falha(s)\n" : "\nTodos os testes passaram\n", falhas);
    return falhas ? 1 : 0;
}