#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>

#include "Application/Modelador.h"
#include "Core/GeradorPrimitivas.h"
#include "Persistence/PersistenciaOBJ.h"

namespace {

int falhas = 0;

void verifica(bool ok, const std::string& msg) {
    std::printf("[%s] %s\n", ok ? "OK" : "FALHA", msg.c_str());
    if (!ok) ++falhas;
}

void testa(const char* nome, Modelo& m, Solido* s, int v, int e, int f) {
    std::string n = nome;
    verifica(s != nullptr, n + ": gerado");
    if (!s) return;
    Contagem c = Modelo::contar(*s);
    std::printf("  %s: V=%d E=%d F=%d  V-E+F=%d\n", nome, c.v, c.e, c.f, c.euler());
    verifica(c.v == v && c.e == e && c.f == f, n + ": contagens esperadas");
    verifica(c.euler() == 2, n + ": V - E + F == 2");
    verifica(Modelo::consistente(*s), n + ": consistente");

    std::string arq = n + "_teste.obj";
    verifica(PersistenciaOBJ::salvar(*s, arq), n + ": .obj salvo");
    Modelo m2;
    Solido* s2 = PersistenciaOBJ::ler(m2, arq);
    verifica(s2 != nullptr, n + ": .obj lido");
    if (s2) {
        Contagem c2 = Modelo::contar(*s2);
        verifica(c2.v == c.v && c2.f == c.f, n + ": vertices e faces iguais apos reler");
        verifica(c2.e == c.e && c2.euler() == 2, n + ": arestas iguais e Euler == 2 apos reler");
        verifica(Modelo::consistente(*s2), n + ": relido consistente");
    }
    std::remove(arq.c_str());
    (void)m;
}

}  // namespace

int main() {
    {
        Modelo m;
        testa("bloco", m, GeradorPrimitivas::bloco(m, 2, 4, 3), 8, 12, 6);
    }
    {
        Modelo m;
        const int n = 12;
        testa("cilindro", m, GeradorPrimitivas::cilindro(m, 1.0, 2.0, n), 2 * n, 3 * n, n + 2);
    }
    {
        Modelo m;
        const int me = 12, pa = 6;
        testa("esfera", m, GeradorPrimitivas::esfera(m, 1.0, me, pa), 2 + me * pa, me * (2 * pa + 1),
              me * (pa + 1));
    }
    {
        Modelo m;
        testa("esfera_min", m, GeradorPrimitivas::esfera(m, 1.0, 3, 1), 5, 9, 6);
    }
    {
        Modelo m;
        testa("cilindro_min", m, GeradorPrimitivas::cilindro(m, 1.0, 1.0, 3), 6, 9, 5);
    }
    {
        Modelo m;
        verifica(GeradorPrimitivas::cilindro(m, 1, 1, 2) == nullptr, "cilindro invalido rejeitado");
        verifica(GeradorPrimitivas::esfera(m, 1, 2, 1) == nullptr, "esfera invalida rejeitada");
    }

    // .obj externo: cubo com faces quadradas e formato v/vt/vn
    {
        const char* arq = "cubo_externo_teste.obj";
        std::ofstream(arq) << "v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\nv 0 0 1\nv 1 0 1\nv 1 1 1\nv 0 1 1\n"
                              "vt 0 0\nvn 0 0 1\n"
                              "f 1/1/1 4/1/1 3/1/1 2/1/1\nf 5//1 6//1 7//1 8//1\nf 1 2 6 5\n"
                              "f 2 3 7 6\nf 3 4 8 7\nf 4 1 5 8\n";
        Modelo m;
        Solido* s = PersistenciaOBJ::ler(m, arq);
        verifica(s != nullptr, "obj externo (quads, v/vt/vn) lido");
        if (s) {
            Contagem c = Modelo::contar(*s);
            verifica(c.v == 8 && c.e == 12 && c.f == 6 && c.euler() == 2, "obj externo: 8/12/6, Euler 2");
            verifica(Modelo::consistente(*s), "obj externo consistente");
        }
        std::ofstream(arq) << "v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n";
        Modelo m2;
        verifica(PersistenciaOBJ::ler(m2, arq) == nullptr, "malha aberta rejeitada");
        std::remove(arq);
    }

    // Modelador: primitiva registrada no histórico e reconstruída por replay
    {
        const char* arq = "esfera_ops_teste.txt";
        Modelador a;
        verifica(a.novaEsfera(1.0, 8, 4) && a.novoBloco(1, 1, 1), "modelador: esfera e bloco (2 solidos)");
        verifica(a.salvarOperadores(arq), "modelador: operadores salvos");
        Modelador b;
        verifica(b.lerOperadores(arq), "modelador: operadores lidos");
        verifica(b.historico().size() == a.historico().size(), "modelador: historico igual");
        Contagem c = Modelo::contar(*b.solidoAtual());
        verifica(c.v == 8 && c.euler() == 2, "modelador: ultimo solido e o bloco");
        std::remove(arq);
    }

    std::printf(falhas ? "\n%d falha(s)\n" : "\nTodos os testes passaram\n", falhas);
    return falhas ? 1 : 0;
}