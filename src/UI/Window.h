#pragma once

#include <string>

struct GLFWwindow;

class Window {
public:
    Window(int largura, int altura, const std::string& titulo);
    virtual ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    void executa();
    bool valida() const { return janela_ != nullptr; }

protected:
    virtual void desenha() = 0;                           // interface (ImGui), dentro do frame
    virtual void desenhaCena(int /*largura*/, int /*altura*/) {}  // cena OpenGL, após limpar o fundo

    GLFWwindow* janela_ = nullptr;
};