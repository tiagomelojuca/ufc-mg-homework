#pragma once

#include "Core/RegistroOperador.h"
#include "Core/Solido.h"

namespace Euler {

constexpr int SUCESSO = 0;
constexpr int ERRO = -1;

// Alto nível
Solido* mvfs(Modelo& m, Id s, Id f, Id v, double x, double y, double z);
int mev(Modelo& m, Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, double x, double y, double z);
Face* mef(Modelo& m, Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, Id f);

// Baixo nível (sobre semi-arestas)
void lmev(Modelo& m, SemiAresta* he1, SemiAresta* he2, Id v, double x, double y, double z);
Face* lmef(Modelo& m, SemiAresta* he1, SemiAresta* he2, Id f);

// Executa um registro ("mvfs"/"mev"/"mef") sobre o modelo. Retorna false em erro.
bool aplica(Modelo& m, const RegistroOperador& r);

}  // namespace Euler