#include "UI/Window.h"

#include "UI/UiFramework.h"

Window::Window(int largura, int altura, const std::string &titulo) {
  if (!glfwInit())
    return;

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

  janela_ = glfwCreateWindow(largura, altura, titulo.c_str(), nullptr, nullptr);
  if (!janela_) {
    glfwTerminate();
    return;
  }
  glfwMakeContextCurrent(janela_);
  glfwSwapInterval(1);

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(janela_, true);
  ImGui_ImplOpenGL3_Init("#version 130");
}

Window::~Window() {
  if (!janela_)
    return;
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  glfwDestroyWindow(janela_);
  glfwTerminate();
}

void Window::executa() {
  while (janela_ && !glfwWindowShouldClose(janela_)) {
    glfwPollEvents();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    desenha();

    ImGui::Render();
    int w = 0, h = 0;
    glfwGetFramebufferSize(janela_, &w, &h);
    glViewport(0, 0, w, h);
    glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    desenhaCena(w, h);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(janela_);
  }
}
