#include <cmath>
#include <cstdio>
#include <string>

#include "Core/Analise.h"
#include "Core/Bezier.h"
#include "Core/OperadoresGeometricos.h"
#include "Persistence/PersistenciaOBJ.h"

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

double bernstein(int n, int i, double t) {
    double c = 1;
    for (int k = 1; k <= i; ++k) c = c * (n - i + k) / k;
    return c * std::pow(t, i) * std::pow(1 - t, n - i);
}

// Referência: S(u,v) = sum_ij B_i(u) B_j(v) P_ij
Vetor3D porBernstein(const SuperficieBezier& s, double u, double v) {
    Vetor3D r;
    for (int i = 0; i < s.nu; ++i)
        for (int j = 0; j < s.nv; ++j) {
            double w = bernstein(s.nu - 1, i, u) * bernstein(s.nv - 1, j, v);
            const Vetor3D& p = s.controle[i * s.nv + j];
            r.x += w * p.x;
            r.y += w * p.y;
            r.z += w * p.z;
        }
    return r;
}

SuperficieBezier plana(double lado) {
    SuperficieBezier s;
    s.nu = s.nv = 4;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) s.controle.push_back({lado * i / 3.0, lado * j / 3.0, 0.0});
    return s;
}

}  // namespace

int main() {
    // --- Curva cúbica ---
    CurvaBezier c;
    c.controle = {{0, 0, 0}, {1, 2, 0}, {3, 2, 1}, {4, 0, 1}};
    c.subdivisoes = 10;
    verifica(pertoV(c.avalia(0.0), c.controle[0]), "C(0) == P0");
    verifica(pertoV(c.avalia(1.0), c.controle[3]), "C(1) == P3");
    Vetor3D meio = {(0 + 3 * 1 + 3 * 3 + 4) / 8.0, (0 + 3 * 2 + 3 * 2 + 0) / 8.0, (0 + 0 + 3 * 1 + 1) / 8.0};
    verifica(pertoV(c.avalia(0.5), meio), "C(0.5) == (P0+3P1+3P2+P3)/8");
    verifica(c.amostra().size() == 11 && c.segmentos().size() == 10, "N=10: 11 pontos, 10 segmentos");
    verifica(c.poligonoControle().size() == 3, "poligono de controle: 3 segmentos");
    CurvaBezier c5;  // grau arbitrário (quíntica)
    c5.controle = {{0, 0, 0}, {1, 1, 0}, {2, -1, 0}, {3, 1, 0}, {4, -1, 0}, {5, 0, 0}};
    verifica(pertoV(c5.avalia(0), {0, 0, 0}) && pertoV(c5.avalia(1), {5, 0, 0}), "grau 5: extremos interpolados");

    // --- Superfície plana 2 x 2 ---
    SuperficieBezier p = plana(2.0);
    verifica(pertoV(p.avalia(0, 0), {0, 0, 0}) && pertoV(p.avalia(1, 0), {2, 0, 0}) &&
                 pertoV(p.avalia(0, 1), {0, 2, 0}) && pertoV(p.avalia(1, 1), {2, 2, 0}),
             "4 cantos da superficie plana");
    verifica(pertoV(p.avalia(0.3, 0.7), {0.6, 1.4, 0}), "S(0.3, 0.7) == (0.6, 1.4, 0)");

    Modelo m;
    Solido* s = p.paraSolido(m, 8, 6);
    verifica(s != nullptr, "casca B-Rep gerada");
    if (!s) return 1;
    Contagem k = Modelo::contar(*s);
    std::printf("  V=%d E=%d F=%d  V-E+F=%d\n", k.v, k.e, k.f, k.euler());
    verifica(k.v == 63 && k.e == 110 && k.f == 49, "casca 8x6: V=63 E=110 F=49");
    verifica(k.euler() == 2 && Modelo::consistente(*s), "V - E + F == 2 e consistente");

    bool frente = true;
    for (Face* f = s->faces; f; f = f->prox) {
        if (f->verso) continue;
        const SemiAresta* h = f->cicloExterno->semiAresta;
        const Vetor3D &a = h->vertice->coord, &b = h->prox->vertice->coord, &d = h->prox->prox->vertice->coord;
        double nz = (b.x - a.x) * (d.y - a.y) - (b.y - a.y) * (d.x - a.x);
        frente = frente && nz > 0;
    }
    verifica(frente, "todos os quadrilateros orientados com normal +z (Su x Sv)");

    double area = Analise::areaSuperficie(*s);
    std::printf("  area da superficie plana = %.6f (esperado ~4)\n", area);
    verifica(perto(area, 4.0, 1e-9), "area ~ 4.0");

    // Transformações e .obj
    Geometricos::escala(*s, 2, 2, 2, Geometricos::Pivo::Centroide);
    verifica(perto(Analise::areaSuperficie(*s), 16.0, 1e-9), "area apos escala 2x == 16");
    verifica(PersistenciaOBJ::salvar(*s, "casca_teste.obj"), ".obj salvo");
    Modelo m2;
    Solido* r = PersistenciaOBJ::ler(m2, "casca_teste.obj");
    verifica(r != nullptr, ".obj lido");
    if (r) {
        Contagem k2 = Modelo::contar(*r);
        verifica(k2.v == k.v && k2.e == k.e && k2.f == k.f && k2.euler() == 2, ".obj relido: mesmas contagens");
    }
    std::remove("casca_teste.obj");

    // --- Superfície curva: De Casteljau == Bernstein; área maior que a da base ---
    SuperficieBezier cu = plana(2.0);
    cu.controle[1 * 4 + 1].z = 1.5;
    cu.controle[2 * 4 + 2].z = -0.8;
    cu.controle[1 * 4 + 2].z = 0.7;
    bool igual = true;
    for (double u : {0.0, 0.2, 0.5, 0.9, 1.0})
        for (double v : {0.0, 0.35, 0.8, 1.0}) igual = igual && pertoV(cu.avalia(u, v), porBernstein(cu, u, v), 1e-12);
    verifica(igual, "superficie curva: De Casteljau == formula de Bernstein");
    Modelo mc;
    Solido* sc = cu.paraSolido(mc, 12, 12);
    verifica(sc && Modelo::contar(*sc).euler() == 2 && Modelo::consistente(*sc), "casca curva: Euler 2 e consistente");
    verifica(sc && Analise::areaSuperficie(*sc) > 4.0, "casca curva: area > 4");
    verifica(cu.isolinhas(12, 12).size() == 2 * 13 * 12, "isolinhas: 2 * 13 * 12 segmentos");

    // Casos mínimos
    for (auto [nu, nv] : {std::pair<int, int>{1, 1}, {1, 5}, {5, 1}, {2, 2}}) {
        Modelo mm;
        Solido* x = p.paraSolido(mm, nu, nv);
        verifica(x && Modelo::contar(*x).euler() == 2 && Modelo::consistente(*x) &&
                     perto(Analise::areaSuperficie(*x), 4.0, 1e-9),
                 "casca " + std::to_string(nu) + "x" + std::to_string(nv) + ": Euler 2, area 4");
    }

    std::printf(falhas ? "\n%d falha(s)\n" : "\nTodos os testes passaram\n", falhas);
    return falhas ? 1 : 0;
}