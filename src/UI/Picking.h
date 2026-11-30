#pragma once

#include "Application/ConsultaAdjacencia.h"
#include "Core/Solido.h"
#include "UI/Camera.h"

// Picking em espaço de tela
namespace Picking {

// Região da cena na janela, em pixels lógicos (origem no canto superior esquerdo, como o mouse do ImGui).
struct Viewport {
    float x, y, largura, altura;
};

// Aresta de 's' mais próxima do ponto (mx, my) a até 'tolerancia' pixels.
// Retorna o índice em arestasOrdenadas(s), ou -1 se nenhuma estiver perto.
int aresta(const Solido& s, const Camera& camera, const Viewport& vp, float mx, float my,
           float tolerancia = 8.0f);

}  // namespace Picking