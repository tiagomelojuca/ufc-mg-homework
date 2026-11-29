#include "Core/Matriz4x4.h"

Matriz4x4 Matriz4x4::identidade() { return Matriz4x4{}; }
Matriz4x4 Matriz4x4::translacao(double, double, double) {
  return Matriz4x4{};
} // TODO
Matriz4x4 Matriz4x4::escala(double, double, double) {
  return Matriz4x4{};
} // TODO
Matriz4x4 Matriz4x4::rotacao(double, const Vetor3D &) {
  return Matriz4x4{};
} // TODO
Matriz4x4 Matriz4x4::operator*(const Matriz4x4 &) const {
  return Matriz4x4{};
} // TODO
Vetor3D Matriz4x4::aplica(const Vetor3D &p) const { return p; } // TODO
