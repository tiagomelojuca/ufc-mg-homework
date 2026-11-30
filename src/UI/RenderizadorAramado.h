#pragma once

#include "UI/Camera.h"
#include "UI/Cena.h"

// D (Desenho): pipeline OpenGL (pipeline fixa) exclusivamente aramado. Só conhece Cena e Camera.
class RenderizadorAramado {
public:
    // Desenha na região (x, y, largura, altura) do framebuffer, em pixels (origem no canto inferior esquerdo).
    void desenha(const Cena& cena, const Camera& camera, int x, int y, int largura, int altura) const;
};