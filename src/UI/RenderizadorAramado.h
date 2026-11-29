#pragma once

#include "Application/Modelador.h"

struct CorRGB {
  float r, g, b;
};

class RenderizadorAramado {
public:
  CorRGB corEntidade{1.0f, 1.0f, 1.0f};   // cor 1: primitivas/entidades
  CorRGB corAdjacencia{1.0f, 0.5f, 0.0f}; // cor 2: adjacências

  void desenha(const Modelador &m);
};
