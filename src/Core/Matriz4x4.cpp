#include "Core/Matriz4x4.h"

#include <cmath>

Matriz4x4 Matriz4x4::identidade() { return Matriz4x4{}; }

Matriz4x4 Matriz4x4::translacao(double dx, double dy, double dz) {
    Matriz4x4 r;
    r.m[0][3] = dx;
    r.m[1][3] = dy;
    r.m[2][3] = dz;
    return r;
}

Matriz4x4 Matriz4x4::escala(double sx, double sy, double sz) {
    Matriz4x4 r;
    r.m[0][0] = sx;
    r.m[1][1] = sy;
    r.m[2][2] = sz;
    return r;
}

// Rodrigues; eixo é normalizado. Eixo nulo => identidade.
Matriz4x4 Matriz4x4::rotacao(double anguloGraus, const Vetor3D& eixo) {
    Matriz4x4 r;
    const double n = std::sqrt(eixo.x * eixo.x + eixo.y * eixo.y + eixo.z * eixo.z);
    if (n == 0.0) return r;
    const double x = eixo.x / n, y = eixo.y / n, z = eixo.z / n;
    const double rad = anguloGraus * 3.14159265358979323846 / 180.0;
    const double c = std::cos(rad), s = std::sin(rad), t = 1.0 - c;
    r.m[0][0] = t * x * x + c;
    r.m[0][1] = t * x * y - s * z;
    r.m[0][2] = t * x * z + s * y;
    r.m[1][0] = t * x * y + s * z;
    r.m[1][1] = t * y * y + c;
    r.m[1][2] = t * y * z - s * x;
    r.m[2][0] = t * x * z - s * y;
    r.m[2][1] = t * y * z + s * x;
    r.m[2][2] = t * z * z + c;
    return r;
}

Matriz4x4 Matriz4x4::operator*(const Matriz4x4& o) const {
    Matriz4x4 r;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            double soma = 0.0;
            for (int k = 0; k < 4; ++k) soma += m[i][k] * o.m[k][j];
            r.m[i][j] = soma;
        }
    return r;
}

Vetor3D Matriz4x4::aplica(const Vetor3D& p) const {
    return {m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3],
            m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3],
            m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3]};
}