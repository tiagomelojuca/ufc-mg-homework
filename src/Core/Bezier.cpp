#include "Core/Bezier.h"

#include "Core/OperadoresEuler.h"

namespace {

Vetor3D lerp(const Vetor3D& a, const Vetor3D& b, double t) {
    return {(1 - t) * a.x + t * b.x, (1 - t) * a.y + t * b.y, (1 - t) * a.z + t * b.z};
}

// De Casteljau: reduz o polígono de controle até restar um ponto.
Vetor3D casteljau(std::vector<Vetor3D> p, double t) {
    if (p.empty()) return {};
    for (size_t r = 1; r < p.size(); ++r)
        for (size_t i = 0; i + r < p.size(); ++i) p[i] = lerp(p[i], p[i + 1], t);
    return p[0];
}

struct Seq {
    Id s;
    HistoricoOperadores h;

    void mvfs(Id f, Id v, const Vetor3D& p) {
        h.push_back({"mvfs", {double(s), double(f), double(v), p.x, p.y, p.z}});
    }
    void mev(Id v1, Id v2, Id v3, Id v4, const Vetor3D& p) {  // sempre na face 1
        h.push_back({"mev", {double(s), 1, 1, double(v1), double(v2), double(v3), double(v4), p.x, p.y, p.z}});
    }
    void mef(Id v1, Id v2, Id v3, Id v4, Id f) {  // sempre na face 1
        h.push_back({"mef", {double(s), 1, 1, double(v1), double(v2), double(v3), double(v4), double(f)}});
    }
};

}  // namespace

// ---------------------------------------------------------------- Curva

Vetor3D CurvaBezier::avalia(double t) const { return casteljau(controle, t); }

std::vector<Vetor3D> CurvaBezier::amostra(int n) const {
    std::vector<Vetor3D> r;
    if (controle.empty() || n < 1) return r;
    for (int i = 0; i <= n; ++i) r.push_back(avalia(double(i) / n));
    return r;
}

std::vector<Segmento> CurvaBezier::segmentos(int n) const {
    std::vector<Segmento> r;
    if (controle.empty()) return r;
    for (int i = 0; i < n; ++i) r.push_back({i, i + 1});
    return r;
}

std::vector<Segmento> CurvaBezier::poligonoControle() const {
    std::vector<Segmento> r;
    for (int i = 0; i + 1 < static_cast<int>(controle.size()); ++i) r.push_back({i, i + 1});
    return r;
}

// ------------------------------------------------------------ Superfície

Vetor3D SuperficieBezier::avalia(double u, double v) const {
    if (!valida()) return {};
    // Etapa 1: De Casteljau em v para cada linha i; etapa 2: De Casteljau em u sobre os resultados.
    std::vector<Vetor3D> coluna(nu);
    for (int i = 0; i < nu; ++i) {
        std::vector<Vetor3D> linha(controle.begin() + i * nv, controle.begin() + (i + 1) * nv);
        coluna[i] = casteljau(std::move(linha), v);
    }
    return casteljau(std::move(coluna), u);
}

std::vector<Vetor3D> SuperficieBezier::amostra(int Nu, int Nv) const {
    std::vector<Vetor3D> r;
    if (!valida() || Nu < 1 || Nv < 1) return r;
    r.reserve(size_t(Nu + 1) * (Nv + 1));
    for (int i = 0; i <= Nu; ++i)
        for (int j = 0; j <= Nv; ++j) r.push_back(avalia(double(i) / Nu, double(j) / Nv));
    return r;
}

std::vector<Segmento> SuperficieBezier::isolinhas(int Nu, int Nv) const {
    std::vector<Segmento> r;
    if (!valida() || Nu < 1 || Nv < 1) return r;
    auto idx = [Nv](int i, int j) { return i * (Nv + 1) + j; };
    for (int i = 0; i <= Nu; ++i)  // u fixo, v variando
        for (int j = 0; j < Nv; ++j) r.push_back({idx(i, j), idx(i, j + 1)});
    for (int j = 0; j <= Nv; ++j)  // v fixo, u variando
        for (int i = 0; i < Nu; ++i) r.push_back({idx(i, j), idx(i + 1, j)});
    return r;
}

std::vector<Segmento> SuperficieBezier::poligonoControle() const {
    std::vector<Segmento> r;
    if (!valida()) return r;
    for (int i = 0; i < nu; ++i)
        for (int j = 0; j < nv; ++j) {
            if (j + 1 < nv) r.push_back({i * nv + j, i * nv + j + 1});
            if (i + 1 < nu) r.push_back({i * nv + j, (i + 1) * nv + j});
        }
    return r;
}

// Construção: cadeia da linha 0 (árvore), depois, linha a linha, uma haste vertical por vértice
// (MEV) e o fechamento de cada quadrilátero (MEF). A face 1 permanece como o "verso".
HistoricoOperadores SuperficieBezier::sequenciaCasca(int Nu, int Nv, Id s) const {
    std::vector<Vetor3D> pts = amostra(Nu, Nv);
    if (pts.empty()) return {};
    Seq q{s, {}};
    auto id = [Nv](int i, int j) { return i * (Nv + 1) + j + 1; };
    auto P = [&](int i, int j) -> const Vetor3D& { return pts[size_t(i) * (Nv + 1) + j]; };

    q.mvfs(1, id(0, 0), P(0, 0));
    q.mev(id(0, 0), id(0, 0), id(0, 0), id(0, 1), P(0, 1));
    for (int j = 2; j <= Nv; ++j) q.mev(id(0, j - 1), id(0, j - 2), id(0, j - 2), id(0, j), P(0, j));

    Id face = 2;
    for (int i = 1; i <= Nu; ++i) {
        Id ref = (i == 1) ? id(0, 1) : id(i - 2, 0);
        q.mev(id(i - 1, 0), ref, ref, id(i, 0), P(i, 0));
        for (int j = 1; j <= Nv; ++j) {
            q.mev(id(i - 1, j), id(i - 1, j - 1), id(i - 1, j - 1), id(i, j), P(i, j));
            Id fim = (j == 1) ? id(i - 1, 0) : id(i, j - 2);
            q.mef(id(i, j), id(i - 1, j), id(i, j - 1), fim, face++);
        }
    }
    return q.h;
}

Solido* SuperficieBezier::paraSolido(Modelo& m, int Nu, int Nv, Id s) const {
    HistoricoOperadores h = sequenciaCasca(Nu, Nv, s);
    if (h.empty()) return nullptr;
    for (const auto& r : h)
        if (!Euler::aplica(m, r)) return nullptr;
    Solido* sol = m.getSolido(s);
    if (sol)
        if (Face* verso = m.fface(sol, 1)) verso->verso = true;
    return sol;
}