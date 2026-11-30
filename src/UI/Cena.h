#pragma once

#include <algorithm>
#include <vector>

#include "Core/Vetor3D.h"

// D (Desenho): descrição geométrica pura da cena a desenhar (linhas e pontos coloridos).
struct CorRGB {
    float r, g, b;
};

struct Linha {
    Vetor3D a, b;
    CorRGB cor;
    float espessura = 1.0f;
};

struct Ponto {
    Vetor3D p;
    CorRGB cor;
    float tamanho = 1.0f;
};

struct Cena {
    std::vector<Linha> linhas;
    std::vector<Ponto> pontos;

    // Caixa envolvente; false se a cena estiver vazia.
    bool limites(Vetor3D& min, Vetor3D& max) const {
        bool vazia = true;
        auto inclui = [&](const Vetor3D& p) {
            if (vazia) min = max = p;
            vazia = false;
            min = {std::min(min.x, p.x), std::min(min.y, p.y), std::min(min.z, p.z)};
            max = {std::max(max.x, p.x), std::max(max.y, p.y), std::max(max.z, p.z)};
        };
        for (const auto& l : linhas) {
            inclui(l.a);
            inclui(l.b);
        }
        for (const auto& p : pontos) inclui(p.p);
        return !vazia;
    }
};

struct ParametrosDesenho {
    bool grade = true;
    bool solidos = true;
    bool bezier = true;
    bool poligonoControle = true;

    CorRGB corBase{0.85f, 0.85f, 0.85f};
    CorRGB cor1{1.0f, 0.15f, 0.15f};   // entidade selecionada
    CorRGB cor2{0.10f, 1.0f, 0.90f};   // adjacência resultante
    CorRGB corGrade{0.25f, 0.25f, 0.28f};
    CorRGB corBezier{1.0f, 0.75f, 0.2f};
    CorRGB corControle{0.7f, 0.45f, 0.95f};

    float espBase = 1.2f, espSelecao = 4.0f, espAdjacencia = 3.0f, tamanhoPonto = 10.0f;
};