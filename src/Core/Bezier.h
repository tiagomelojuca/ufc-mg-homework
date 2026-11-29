#pragma once

#include <vector>

#include "Core/Vetor3D.h"

struct CurvaBezier {
  std::vector<Vetor3D> controle;
  Vetor3D avalia(double t) const;
  std::vector<Vetor3D> amostra(int n) const;
};

struct SuperficieBezier {
  int nu = 0, nv = 0;
  std::vector<Vetor3D> controle; // nu * nv, linha a linha
  Vetor3D avalia(double u, double v) const;
  std::vector<Vetor3D> amostra(int nAmostrasU, int nAmostrasV) const;
};
