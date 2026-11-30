#pragma once

#include <string>

#include "Application/ConsultaAdjacencia.h"
#include "Application/Geometria.h"
#include "Application/Modelador.h"
#include "UI/UiFramework.h"
#include "UI/Camera.h"
#include "UI/Cena.h"
#include "UI/RenderizadorAramado.h"
#include "UI/Window.h"
#include "UI/Picking.h"

// Organização G-M-D:
//   G (Geometria): geo_            parâmetros e pontos de controle
//   M (Modelo):    modelador_ + seleção de adjacência, operadores de Euler, transformações, análise, I/O
//   D (Desenho):   des_, camera_, renderizador_   aramado, cores 1 e 2, câmera
class MainWindow : public Window {
public:
    MainWindow();

protected:
    void desenha() override;
    void desenhaCena(int largura, int altura) override;

private:
    void painelGeometria();
    void painelModelo();
    void painelDesenho();
    void entradaPicking();
    void entradaCamera();
    void enquadra();
    Cena montaCena() const;

    // G
    Geometria geo_;

    // M
    Modelador modelador_;
    OperadorAdj op_ = OperadorAdj::EV;
    int indice_ = 0;
    bool acumular_ = false;
    std::string caminhoObj_ = "modelos/saida.obj";
    std::string caminhoOps_ = "modelos/saida_operadores.txt";
    std::string status_;
    struct {
        int mvfs[3] = {1, 1, 1};
        double mvfsXYZ[3] = {0, 0, 0};
        int mev[7] = {1, 1, 1, 1, 1, 1, 2};
        double mevXYZ[3] = {1, 0, 0};
        int mef[8] = {1, 1, 1, 1, 2, 2, 1, 2};
    } euler_;

    // D
    ImVec2 cliqueIni_{0, 0};
    bool cliqueValido_ = false;
    ParametrosDesenho des_;
    Camera camera_;
    RenderizadorAramado renderizador_;
    bool enquadrarPendente_ = true;
};