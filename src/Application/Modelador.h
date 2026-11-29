#pragma once

#include <string>

#include "Core/RegistroOperador.h"
#include "Core/Solido.h"

class Modelador {
public:
  Modelador() = default;

  Modelo &modelo() { return modelo_; }
  const Modelo &modelo() const { return modelo_; }
  const HistoricoOperadores &historico() const { return historico_; }

  Solido *solidoAtual() const { return atual_; }

  void novoBloco(double l, double a, double p);
  void novaEsfera(double r, int meridianos, int paralelos);
  void novoCilindro(double r, double h, int divisoes);

  bool salvarOBJ(const std::string &caminho) const;
  bool lerOBJ(const std::string &caminho);
  bool salvarOperadores(const std::string &caminho) const;
  bool lerOperadores(const std::string &caminho);

private:
  Modelo modelo_;
  Solido *atual_ = nullptr;
  HistoricoOperadores historico_;
};
