#pragma once

#include "Core/Vetor3D.h"

struct Matriz4x4 {
  double m[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};

  static Matriz4x4 identidade();
  static Matriz4x4 translacao(double dx, double dy, double dz);
  static Matriz4x4 escala(double sx, double sy, double sz);
  static Matriz4x4 rotacao(double anguloGraus, const Vetor3D &eixo);

  Matriz4x4 operator*(const Matriz4x4 &o) const;
  Vetor3D aplica(const Vetor3D &p) const;
};
