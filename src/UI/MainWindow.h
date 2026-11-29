#pragma once

#include "Application/Modelador.h"
#include "UI/RenderizadorAramado.h"
#include "UI/Window.h"

class MainWindow : public Window {
public:
  MainWindow();

protected:
  void desenha() override;

private:
  Modelador modelador_;
  RenderizadorAramado renderizador_;
};
