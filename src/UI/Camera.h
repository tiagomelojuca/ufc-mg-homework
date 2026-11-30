#pragma once

#include "Core/Vetor3D.h"

// Câmera orbital (eixo z para cima).
struct Camera {
    Vetor3D alvo{0, 0, 0};
    float distancia = 10.0f;
    float yaw = -60.0f, pitch = 25.0f;  // graus
    float fovGraus = 45.0f;

    void orbita(float dx, float dy);
    void pan(float dx, float dy);
    void zoom(float passos);
    void enquadra(const Vetor3D& min, const Vetor3D& max);

    Vetor3D posicao() const;
    // Matrizes em ordem de coluna (OpenGL).
    void matrizVisao(float m[16]) const;
    void matrizProjecao(float aspecto, float m[16]) const;
    // Projeta um ponto para coordenadas normalizadas [-1,1]; false se estiver atrás da câmera.
    bool paraTela(const Vetor3D& p, float aspecto, float& nx, float& ny) const;
};