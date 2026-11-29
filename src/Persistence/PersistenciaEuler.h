#pragma once

#include <string>

#include "Core/RegistroOperador.h"

namespace PersistenciaEuler {

// Formato texto: uma operação por linha ("nome arg1 arg2 ..."); '#' inicia comentário.
bool salvar(const HistoricoOperadores& h, const std::string& caminho);
bool ler(HistoricoOperadores& h, const std::string& caminho);

}  // namespace PersistenciaEuler