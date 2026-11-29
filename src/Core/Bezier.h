#pragma once

#include <vector>

#include "Core/RegistroOperador.h"
#include "Core/Solido.h"
#include "Core/Vetor3D.h"

struct Segmento {
    int a, b;  // índices em uma lista de pontos
};

struct CurvaBezier {
    std::vector<Vetor3D> controle;  // P0..Pn (grau n)
    int subdivisoes = 20;           // N: número de segmentos

    Vetor3D avalia(double t) const;                 // De Casteljau, t em [0,1]
    std::vector<Vetor3D> amostra() const { return amostra(subdivisoes); }
    std::vector<Vetor3D> amostra(int n) const;      // n+1 pontos
    std::vector<Segmento> segmentos() const { return segmentos(subdivisoes); }
    std::vector<Segmento> segmentos(int n) const;   // (i, i+1), i = 0..n-1
    std::vector<Segmento> poligonoControle() const; // segmentos entre pontos de controle
};

struct SuperficieBezier {
    int nu = 0, nv = 0;             // pontos de controle em u e em v ((m+1) x (n+1))
    std::vector<Vetor3D> controle;  // nu * nv, controle[i * nv + j]
    int resolucaoU = 10, resolucaoV = 10;  // Nu, Nv: subdivisões

    Vetor3D avalia(double u, double v) const;  // De Casteljau em duas etapas
    std::vector<Vetor3D> amostra() const { return amostra(resolucaoU, resolucaoV); }
    // Grade (Nu+1) x (Nv+1); vértice (i, j) = S(i/Nu, j/Nv) no índice i * (Nv+1) + j.
    std::vector<Vetor3D> amostra(int Nu, int Nv) const;
    // Isolinhas (arestas da grade) em v (u fixo) e em u (v fixo), para aramado.
    std::vector<Segmento> isolinhas() const { return isolinhas(resolucaoU, resolucaoV); }
    std::vector<Segmento> isolinhas(int Nu, int Nv) const;
    std::vector<Segmento> poligonoControle() const;

    bool valida() const { return nu >= 1 && nv >= 1 && controle.size() == size_t(nu) * size_t(nv); }

    // Casca B-Rep (via MVFS/MEV/MEF): Nu*Nv quadriláteros (normal = Su x Sv) + 1 face "verso"
    // (id 1, marcada com Face::verso) que fecha a topologia, V - E + F = 2.
    HistoricoOperadores sequenciaCasca(Id s = 1) const { return sequenciaCasca(resolucaoU, resolucaoV, s); }
    HistoricoOperadores sequenciaCasca(int Nu, int Nv, Id s = 1) const;
    Solido* paraSolido(Modelo& m, Id s = 1) const { return paraSolido(m, resolucaoU, resolucaoV, s); }
    Solido* paraSolido(Modelo& m, int Nu, int Nv, Id s = 1) const;
};