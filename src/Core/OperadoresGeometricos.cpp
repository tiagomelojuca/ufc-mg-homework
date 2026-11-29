#include "Core/OperadoresGeometricos.h"

namespace Geometricos {

namespace {

// T(c) * M * T(-c): aplica M em torno do ponto c.
Matriz4x4 emTorno(const Matriz4x4& mat, const Vetor3D& c) {
    return Matriz4x4::translacao(c.x, c.y, c.z) * mat * Matriz4x4::translacao(-c.x, -c.y, -c.z);
}

Vetor3D pontoPivo(const Solido& s, Pivo p) { return p == Pivo::Centroide ? centroide(s) : Vetor3D{}; }

}  // namespace

Vetor3D centroide(const Solido& s) {
    Vetor3D soma;
    int n = 0;
    for (const Vertice* v = s.vertices; v; v = v->prox) {
        soma.x += v->coord.x;
        soma.y += v->coord.y;
        soma.z += v->coord.z;
        ++n;
    }
    if (n == 0) return {};
    return {soma.x / n, soma.y / n, soma.z / n};
}

void aplicaMatriz(Solido& s, const Matriz4x4& mat) {
    for (Vertice* v = s.vertices; v; v = v->prox) v->coord = mat.aplica(v->coord);
}

void translacao(Solido& s, double dx, double dy, double dz) {
    aplicaMatriz(s, Matriz4x4::translacao(dx, dy, dz));
}

void escala(Solido& s, double sx, double sy, double sz, Pivo pivo) {
    aplicaMatriz(s, emTorno(Matriz4x4::escala(sx, sy, sz), pontoPivo(s, pivo)));
}

void rotacao(Solido& s, double anguloGraus, const Vetor3D& eixo, Pivo pivo) {
    aplicaMatriz(s, emTorno(Matriz4x4::rotacao(anguloGraus, eixo), pontoPivo(s, pivo)));
}

void rotacaoX(Solido& s, double a, Pivo pivo) { rotacao(s, a, {1, 0, 0}, pivo); }
void rotacaoY(Solido& s, double a, Pivo pivo) { rotacao(s, a, {0, 1, 0}, pivo); }
void rotacaoZ(Solido& s, double a, Pivo pivo) { rotacao(s, a, {0, 0, 1}, pivo); }

}  // namespace Geometricos