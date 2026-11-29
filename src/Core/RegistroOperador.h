#pragma once

#include <string>
#include <vector>

struct RegistroOperador {
  std::string nome;         // "mvfs", "mev", "mef"
  std::vector<double> args; // ids e coordenadas, na ordem da assinatura
};

using HistoricoOperadores = std::vector<RegistroOperador>;
