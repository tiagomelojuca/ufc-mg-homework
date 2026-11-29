#pragma once

#include "Core/RegistroOperador.h"
#include "Core/Solido.h"

// Primitivas construídas exclusivamente com MVFS, MEV e MEF.
// As funções sequencia*() devolvem a lista de operadores (vazia se parâmetros inválidos);
// as demais executam a sequência no modelo e devolvem o sólido de id 's' (nullptr em erro).
namespace GeradorPrimitivas {

// Bloco com um canto na origem: x = largura, y = profundidade, z = altura.
HistoricoOperadores sequenciaBloco(double largura, double altura, double profundidade, Id s = 1);
// Cilindro com eixo em z, base em z = 0. Requer divisoes >= 3.
HistoricoOperadores sequenciaCilindro(double raio, double altura, int divisoes, Id s = 1);
// Esfera centrada na origem. Requer meridianos >= 3 e paralelos >= 1.
HistoricoOperadores sequenciaEsfera(double raio, int meridianos, int paralelos, Id s = 1);

Solido* bloco(Modelo& m, double largura, double altura, double profundidade, Id s = 1);
Solido* esfera(Modelo& m, double raio, int meridianos, int paralelos, Id s = 1);
Solido* cilindro(Modelo& m, double raio, double altura, int divisoes, Id s = 1);

}  // namespace GeradorPrimitivas