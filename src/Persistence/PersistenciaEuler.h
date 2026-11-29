#pragma once

#include <string>

#include "Core/RegistroOperador.h"

namespace PersistenciaEuler {

bool salvar(const HistoricoOperadores &h, const std::string &caminho);
bool ler(HistoricoOperadores &h, const std::string &caminho);

} // namespace PersistenciaEuler
