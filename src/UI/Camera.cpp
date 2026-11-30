#include "UI/Camera.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr double kGrau = 3.14159265358979323846 / 180.0;

Vetor3D menos(const Vetor3D& a, const Vetor3D& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
double ponto(const Vetor3D& a, const Vetor3D& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
Vetor3D cruz(const Vetor3D& a, const Vetor3D& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
Vetor3D norm(const Vetor3D& a) {
    double n = std::sqrt(ponto(a, a));
    return n > 0 ? Vetor3D{a.x / n, a.y / n, a.z / n} : a;
}

struct Base {
    Vetor3D olho, f, s, u;
};

Base base(const Camera& c) {
    Base b;
    b.olho = c.posicao();
    b.f = norm(menos(c.alvo, b.olho));
    b.s = norm(cruz(b.f, {0, 0, 1}));
    b.u = cruz(b.s, b.f);
    return b;
}

double planoPerto(const Camera& c) { return std::max(c.distancia * 0.01, 1e-3); }
double planoLonge(const Camera& c) { return c.distancia * 100.0 + 100.0; }

}  // namespace

Vetor3D Camera::posicao() const {
    double y = yaw * kGrau, p = pitch * kGrau;
    return {alvo.x + distancia * std::cos(p) * std::cos(y), alvo.y + distancia * std::cos(p) * std::sin(y),
            alvo.z + distancia * std::sin(p)};
}

void Camera::orbita(float dx, float dy) {
    yaw -= dx * 0.4f;
    pitch = std::clamp(pitch + dy * 0.4f, -89.0f, 89.0f);
}

void Camera::pan(float dx, float dy) {
    Base b = base(*this);
    double k = distancia * 0.0012;
    alvo = {alvo.x - b.s.x * dx * k + b.u.x * dy * k, alvo.y - b.s.y * dx * k + b.u.y * dy * k,
            alvo.z - b.s.z * dx * k + b.u.z * dy * k};
}

void Camera::zoom(float passos) { distancia = std::clamp(distancia * std::pow(0.9f, passos), 0.01f, 1e5f); }

void Camera::enquadra(const Vetor3D& min, const Vetor3D& max) {
    alvo = {(min.x + max.x) / 2, (min.y + max.y) / 2, (min.z + max.z) / 2};
    Vetor3D d = menos(max, min);
    double raio = std::max(0.5 * std::sqrt(ponto(d, d)), 0.5);
    distancia = static_cast<float>(1.1 * raio / std::sin(0.5 * fovGraus * kGrau));
}

void Camera::matrizVisao(float m[16]) const {
    Base b = base(*this);
    const double v[16] = {b.s.x, b.u.x, -b.f.x, 0, b.s.y, b.u.y, -b.f.y, 0, b.s.z, b.u.z, -b.f.z, 0,
                          -ponto(b.s, b.olho), -ponto(b.u, b.olho), ponto(b.f, b.olho), 1};
    for (int i = 0; i < 16; ++i) m[i] = static_cast<float>(v[i]);
}

void Camera::matrizProjecao(float aspecto, float m[16]) const {
    double n = planoPerto(*this), f = planoLonge(*this);
    double t = 1.0 / std::tan(0.5 * fovGraus * kGrau);
    for (int i = 0; i < 16; ++i) m[i] = 0.0f;
    m[0] = static_cast<float>(t / aspecto);
    m[5] = static_cast<float>(t);
    m[10] = static_cast<float>((f + n) / (n - f));
    m[11] = -1.0f;
    m[14] = static_cast<float>(2.0 * f * n / (n - f));
}

bool Camera::paraTela(const Vetor3D& p, float aspecto, float& nx, float& ny) const {
    Base b = base(*this);
    Vetor3D r = menos(p, b.olho);
    double xe = ponto(r, b.s), ye = ponto(r, b.u), ze = ponto(r, b.f);  // ze > 0: à frente
    if (ze <= planoPerto(*this)) return false;
    double t = 1.0 / std::tan(0.5 * fovGraus * kGrau);
    nx = static_cast<float>(t / aspecto * xe / ze);
    ny = static_cast<float>(t * ye / ze);
    return true;
}