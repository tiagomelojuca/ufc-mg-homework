#pragma once

#include "Core/EstruturaBRep.h"
#include "Core/Matriz4x4.h"

namespace Geometricos {

enum class Pivo { Origem, Centroide };

// Média dos vértices do sólido (cada vértice contado uma vez).
Vetor3D centroide(const Solido& s);

void translacao(Solido& s, double dx, double dy, double dz);
void escala(Solido& s, double sx, double sy, double sz, Pivo pivo = Pivo::Origem);
void rotacao(Solido& s, double anguloGraus, const Vetor3D& eixo, Pivo pivo = Pivo::Origem);
void rotacaoX(Solido& s, double anguloGraus, Pivo pivo = Pivo::Origem);
void rotacaoY(Solido& s, double anguloGraus, Pivo pivo = Pivo::Origem);
void rotacaoZ(Solido& s, double anguloGraus, Pivo pivo = Pivo::Origem);

// Aplica a matriz a cada vértice da lista do sólido (uma única vez por vértice).
void aplicaMatriz(Solido& s, const Matriz4x4& mat);

}  // namespace Geometricos