#pragma once

#include "Application/ConsultaAdjacencia.h"
#include "Core/Bezier.h"
#include "Core/Solido.h"
#include "UI/Cena.h"

// Ponte M/G -> D: converte modelo e geometria em linhas e pontos. Não usa OpenGL.
namespace ConstrutorCena {

void grade(Cena& c, int metade, float passo, CorRGB cor);  // plano z = 0
void solido(Cena& c, const Solido& s, CorRGB cor, float espessura);
void todosSolidos(Cena& c, const Modelo& m, CorRGB cor, float espessura);

// Cor 1: entidade selecionada. Cor 2: adjacência resultante.
//  EV: aresta (cor 1) + 2 vértices (cor 2, pontos grandes)
//  EE: aresta (cor 1) + arestas adjacentes (cor 2)
//  FE: face (cor 1: estrela do centroide aos vértices) + arestas da face (cor 2)
void destaque(Cena& c, const ResultadoAdjacencia& r, CorRGB cor1, CorRGB cor2, float espSelecao,
              float espAdjacencia, float tamanhoPonto);

void curva(Cena& c, const CurvaBezier& cv, CorRGB corCurva, CorRGB corPoligono, bool poligono, float espessura);
void superficie(Cena& c, const SuperficieBezier& s, CorRGB corSuperficie, CorRGB corGrade, bool grade,
                float espessura);

}  // namespace ConstrutorCena