#include "UI/Picking.h"

#include <algorithm>
#include <cmath>

namespace Picking {

namespace {

// Distância ao quadrado do ponto (px,py) ao segmento (ax,ay)-(bx,by).
double distSegmento2(double px, double py, double ax, double ay, double bx, double by) {
    const double dx = bx - ax, dy = by - ay;
    const double len2 = dx * dx + dy * dy;
    double t = len2 > 0.0 ? ((px - ax) * dx + (py - ay) * dy) / len2 : 0.0;
    t = std::clamp(t, 0.0, 1.0);
    const double cx = ax + t * dx - px, cy = ay + t * dy - py;
    return cx * cx + cy * cy;
}

struct Melhor {
    int indice = -1;
    double dist2 = 0.0, prof = 0.0;
};

constexpr double kEmpate2 = 1.0;  // ~1 pixel de diferença

Melhor arestaMaisProxima(const Solido& s, const Camera& camera, const Picking::Viewport& vp, float mx, float my,
                         float tolerancia) {
    if (vp.largura <= 0.0f || vp.altura <= 0.0f) return {};
    const float aspecto = vp.largura / vp.altura;
    const Vetor3D olho = camera.posicao();

    // Coordenadas normalizadas [-1,1] (y para cima) -> pixels da janela (y para baixo).
    auto paraPixel = [&](const Vetor3D& p, double& sx, double& sy) {
        float nx, ny;
        if (!camera.paraTela(p, aspecto, nx, ny)) return false;
        sx = vp.x + (nx * 0.5 + 0.5) * vp.largura;
        sy = vp.y + (0.5 - ny * 0.5) * vp.altura;
        return true;
    };

    const auto arestas = arestasOrdenadas(s);
    const double tol2 = double(tolerancia) * tolerancia;

    int melhor = -1;
    double melhorDist2 = tol2, melhorProf = 0.0;

    for (size_t i = 0; i < arestas.size(); ++i) {
        const Aresta* a = arestas[i];
        if (!a->he1 || !a->he2) continue;
        const Vetor3D& pa = a->he1->vertice->coord;
        const Vetor3D& pb = a->he2->vertice->coord;

        double ax, ay, bx, by;
        if (!paraPixel(pa, ax, ay) || !paraPixel(pb, bx, by)) continue;  // atrás da câmera

        const double d2 = distSegmento2(mx, my, ax, ay, bx, by);
        if (d2 > tol2) continue;

        // Desempate: sem depth test, arestas sobrepostas na tela ficam a ~mesma distância;
        // vence a mais próxima da câmera (ponto médio).
        const double mxw = 0.5 * (pa.x + pb.x) - olho.x, myw = 0.5 * (pa.y + pb.y) - olho.y,
                     mzw = 0.5 * (pa.z + pb.z) - olho.z;
        const double prof = mxw * mxw + myw * myw + mzw * mzw;

        const bool bemMaisPerto = d2 < melhorDist2 - kEmpate2;
        const bool empate = std::abs(d2 - melhorDist2) <= kEmpate2;
        if (melhor < 0 || bemMaisPerto || (empate && prof < melhorProf)) {
            melhor = static_cast<int>(i);
            melhorDist2 = std::min(d2, melhorDist2);
            melhorProf = prof;
        }
    }
    return {melhor, melhorDist2, melhorProf};
}

}  // namespace

int aresta(const Solido& s, const Camera& camera, const Viewport& vp, float mx, float my, float tolerancia) {
    return arestaMaisProxima(s, camera, vp, mx, my, tolerancia).indice;
}

Alvo alvo(Solido* primeiro, const Camera& camera, const Viewport& vp, float mx, float my, float tolerancia) {
    Alvo r;
    Melhor best;
    for (Solido* s = primeiro; s; s = s->prox) {
        const Melhor m = arestaMaisProxima(*s, camera, vp, mx, my, tolerancia);
        if (m.indice < 0) continue;
        const bool melhor = !r.solido || m.dist2 < best.dist2 - kEmpate2 ||
                            (std::abs(m.dist2 - best.dist2) <= kEmpate2 && m.prof < best.prof);
        if (melhor) {
            r = {s, m.indice};
            best = m;
        }
    }
    return r;
}

}  // namespace Picking