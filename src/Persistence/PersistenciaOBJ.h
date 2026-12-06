#pragma once

#include <string>

#include "Core/Solido.h"

namespace PersistenciaOBJ {

bool salvar(const Solido &s, const std::string &caminho);
// Todos os sólidos da lista encadeada, a partir de "primeiro".
bool salvar(const Solido *primeiro, const std::string &caminho);
Solido *ler(Modelo &m, const std::string &caminho);

} // namespace PersistenciaOBJ