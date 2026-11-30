#include "UI/MainWindow.h"

int main() {
    MainWindow janela;
    if (!janela.valida()) return 1;
    janela.executa();
    return 0;
}