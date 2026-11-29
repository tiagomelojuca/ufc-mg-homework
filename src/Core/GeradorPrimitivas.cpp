#include "Core/GeradorPrimitivas.h"

#include <cmath>

#include "Core/OperadoresEuler.h"

namespace GeradorPrimitivas {

namespace {

using Aneis = std::vector<std::vector<Vetor3D>>;

struct Seq {
    Id s;
    HistoricoOperadores h;

    void mvfs(Id f, Id v, const Vetor3D& p) {
        h.push_back({"mvfs", {double(s), double(f), double(v), p.x, p.y, p.z}});
    }
    void mev(Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, const Vetor3D& p) {
        h.push_back({"mev", {double(s), double(f1), double(f2), double(v1), double(v2), double(v3),
                             double(v4), p.x, p.y, p.z}});
    }
    void mef(Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, Id f) {
        h.push_back({"mef", {double(s), double(f1), double(f2), double(v1), double(v2), double(v3),
                             double(v4), double(f)}});
    }
};

// Prisma generalizado: n vértices por anel, A.size() anéis (>= 1).
// Anel r tem vértices de id r*n+1 .. r*n+n. Face 1 = tampa do anel 0 (sentido inverso),
// face 2 = tampa do último anel; laterais recebem ids a partir de 3.
void construirPrisma(Seq& q, const Aneis& A, Id& proxFace) {
    const int n = static_cast<int>(A[0].size());
    const int P = static_cast<int>(A.size());
    auto vid = [n](int r, int k) { return r * n + k; };  // k começa em 1

    q.mvfs(1, 1, A[0][0]);
    q.mev(1, 1, 1, 1, 1, 2, A[0][1]);
    for (int k = 3; k <= n; ++k) q.mev(1, 1, k - 1, k - 2, k - 2, k, A[0][k - 1]);
    q.mef(1, 1, 1, 2, n, n - 1, 2);
    proxFace = 3;

    for (int L = 1; L < P; ++L) {
        for (int k = 1; k <= n; ++k) {
            int prox = k % n + 1;
            q.mev(2, 2, vid(L - 1, k), vid(L - 1, prox), vid(L - 1, prox), vid(L, k), A[L][k - 1]);
        }
        for (int k = 1; k < n; ++k)
            q.mef(2, 2, vid(L, k), vid(L - 1, k), vid(L, k + 1), vid(L - 1, k + 1), proxFace++);
        q.mef(2, 2, vid(L, n), vid(L - 1, n), vid(L, 1), vid(L, 2), proxFace++);
    }
}

// Transforma a face 'face' (loop com vértices u[0..m-1], nessa ordem) num leque de triângulos
// em torno de um novo vértice 'polo'.
void leque(Seq& q, Id face, const std::vector<Id>& u, Id polo, const Vetor3D& p, Id& proxFace) {
    const int m = static_cast<int>(u.size());
    q.mev(face, face, u[0], u[1], u[1], polo, p);
    for (int k = 1; k <= m - 1; ++k)
        q.mef(face, face, polo, u[k - 1], u[k], u[(k + 1) % m], proxFace++);
}

Solido* executa(Modelo& m, const HistoricoOperadores& h, Id s) {
    if (h.empty()) return nullptr;
    for (const auto& r : h)
        if (!Euler::aplica(m, r)) return nullptr;
    return m.getSolido(s);
}

}  // namespace

HistoricoOperadores sequenciaBloco(double largura, double altura, double profundidade, Id s) {
    Seq q{s, {}};
    const double w = largura, d = profundidade, h = altura;
    Aneis A = {{{0, 0, 0}, {w, 0, 0}, {w, d, 0}, {0, d, 0}}, {{0, 0, h}, {w, 0, h}, {w, d, h}, {0, d, h}}};
    Id prox = 0;
    construirPrisma(q, A, prox);
    return q.h;
}

HistoricoOperadores sequenciaCilindro(double raio, double altura, int divisoes, Id s) {
    if (divisoes < 3) return {};
    Seq q{s, {}};
    Aneis A(2);
    for (int k = 0; k < divisoes; ++k) {
        double t = 2.0 * M_PI * k / divisoes;
        A[0].push_back({raio * std::cos(t), raio * std::sin(t), 0.0});
        A[1].push_back({raio * std::cos(t), raio * std::sin(t), altura});
    }
    Id prox = 0;
    construirPrisma(q, A, prox);
    return q.h;
}

HistoricoOperadores sequenciaEsfera(double raio, int meridianos, int paralelos, Id s) {
    if (meridianos < 3 || paralelos < 1) return {};
    const int n = meridianos, P = paralelos;
    Seq q{s, {}};
    Aneis A(P);
    for (int i = 1; i <= P; ++i) {
        double lat = -M_PI / 2.0 + M_PI * i / (P + 1);
        for (int k = 0; k < n; ++k) {
            double t = 2.0 * M_PI * k / n;
            A[i - 1].push_back({raio * std::cos(lat) * std::cos(t), raio * std::cos(lat) * std::sin(t),
                                raio * std::sin(lat)});
        }
    }
    Id prox = 0;
    construirPrisma(q, A, prox);

    // Face 1: anel 0 em ordem 1, n, n-1, ..., 2. Face 2: último anel em ordem 1..n.
    std::vector<Id> sul{1}, norte;
    for (int k = n; k >= 2; --k) sul.push_back(k);
    for (int k = 1; k <= n; ++k) norte.push_back((P - 1) * n + k);
    leque(q, 1, sul, n * P + 1, {0, 0, -raio}, prox);
    leque(q, 2, norte, n * P + 2, {0, 0, raio}, prox);
    return q.h;
}

Solido* bloco(Modelo& m, double l, double a, double p, Id s) {
    return executa(m, sequenciaBloco(l, a, p, s), s);
}
Solido* cilindro(Modelo& m, double r, double a, int n, Id s) {
    return executa(m, sequenciaCilindro(r, a, n, s), s);
}
Solido* esfera(Modelo& m, double r, int me, int pa, Id s) {
    return executa(m, sequenciaEsfera(r, me, pa, s), s);
}

}  // namespace GeradorPrimitivas