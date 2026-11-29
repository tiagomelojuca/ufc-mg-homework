#include "UI/MainWindow.h"

#include "UI/UiFramework.h"

MainWindow::MainWindow() : Window(1280, 720, "UFC MG - Modelador B-Rep") {}

void MainWindow::desenha() {
  ImGui::Begin("Modelador B-Rep");
  // TODO: painéis de primitivas, operadores de Euler, adjacências, geométricos,
  // análise, Bézier
  ImGui::End();

  renderizador_.desenha(modelador_);
}
