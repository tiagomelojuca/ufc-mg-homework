#include <cstdio>
#include <cstdlib>

#include "Application/Modelador.h"

namespace {

int falhas = 0;

void verifica(bool ok, const char* msg) {
    std::printf("[%s] %s\n", ok ? "OK" : "FALHA", msg);
    if (!ok) ++falhas;
}

// Bloco só com MVFS, MEV e MEF. Base v1..v4 (z=0), topo v5..v8 (z=h).
// Faces: 1 = base, 2 = topo, 3..6 = laterais.
bool constroiBloco(Modelador& m, double w, double d, double h) {
    const int s = 1;
    bool ok = m.mvfs(s, 1, 1, 0, 0, 0);
    // Base: cadeia de arestas e fechamento (cria a face 2)
    ok = ok && m.mev(s, 1, 1, 1, 1, 1, 2, w, 0, 0);
    ok = ok && m.mev(s, 1, 1, 2, 1, 1, 3, w, d, 0);
    ok = ok && m.mev(s, 1, 1, 3, 2, 2, 4, 0, d, 0);
    ok = ok && m.mef(s, 1, 1, 1, 2, 4, 3, 2);
    // Arestas verticais na face 2
    ok = ok && m.mev(s, 2, 2, 1, 2, 2, 5, 0, 0, h);
    ok = ok && m.mev(s, 2, 2, 2, 3, 3, 6, w, 0, h);
    ok = ok && m.mev(s, 2, 2, 3, 4, 4, 7, w, d, h);
    ok = ok && m.mev(s, 2, 2, 4, 1, 1, 8, 0, d, h);
    // Laterais (a face 2 restante vira o topo)
    ok = ok && m.mef(s, 2, 2, 5, 1, 6, 2, 3);
    ok = ok && m.mef(s, 2, 2, 6, 2, 7, 3, 4);
    ok = ok && m.mef(s, 2, 2, 7, 3, 8, 4, 5);
    ok = ok && m.mef(s, 2, 2, 8, 4, 5, 6, 6);
    return ok;
}

}  // namespace

int main() {
    const char* arquivo = "bloco_euler_teste.txt";

    Modelador a;
    verifica(constroiBloco(a, 2, 3, 4), "bloco construido com MVFS/MEV/MEF");
    Solido* s = a.solidoAtual();
    verifica(s != nullptr, "solido atual definido");
    if (!s) return 1;

    Contagem c = Modelo::contar(*s);
    std::printf("V=%d E=%d F=%d  V-E+F=%d\n", c.v, c.e, c.f, c.euler());
    verifica(c.v == 8 && c.e == 12 && c.f == 6, "bloco tem 8 vertices, 12 arestas, 6 faces");
    verifica(c.euler() == 2, "V - E + F == 2");
    verifica(Modelo::consistente(*s), "ponteiros consistentes");

    verifica(a.salvarOperadores(arquivo), "operadores salvos");

    Modelador b;
    verifica(b.lerOperadores(arquivo), "operadores lidos e reexecutados");
    Solido* s2 = b.solidoAtual();
    verifica(s2 != nullptr, "solido reconstruido");
    if (s2) {
        Contagem c2 = Modelo::contar(*s2);
        verifica(c2.v == c.v && c2.e == c.e && c2.f == c.f, "contagens iguais apos reconstrucao");
        verifica(c2.euler() == 2, "reconstruido satisfaz Euler");
        verifica(Modelo::consistente(*s2), "reconstruido consistente");
        verifica(b.historico().size() == a.historico().size(), "historico com mesmo tamanho");
    }

    std::remove(arquivo);
    std::printf(falhas ? "\n%d falha(s)\n" : "\nTodos os testes passaram\n", falhas);
    return falhas ? 1 : 0;
}