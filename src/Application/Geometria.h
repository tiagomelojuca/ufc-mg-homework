#pragma once

#include "Core/Bezier.h"
#include "Core/OperadoresGeometricos.h"

// G (Geometria): parâmetros e dados geométricos, sem topologia nem desenho.
struct Geometria {
    struct { double largura = 2, altura = 2, profundidade = 2; } bloco;
    struct { double raio = 1, altura = 2; int divisoes = 16; } cilindro;
    struct { double raio = 1; int meridianos = 16, paralelos = 8; } esfera;

    CurvaBezier curva;            // pontos de controle e subdivisões
    SuperficieBezier superficie;  // grade nu x nv de pontos de controle e resolução (Nu, Nv)

    struct {
        double translacao[3] = {1, 0, 0};
        double rotacaoAngulo = 15, rotacaoEixo[3] = {0, 0, 1};
        double escala[3] = {1.5, 1.5, 1.5};
        Geometricos::Pivo pivo = Geometricos::Pivo::Centroide;
    } transformacao;

    Geometria();
    // Grade plana nu x nv em [0,3]^2 com uma ondulação em z (visível em aramado).
    void redefineSuperficie(int nu, int nv);
};