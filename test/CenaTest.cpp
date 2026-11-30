
#include <cmath>
#include <cstdio>
#include <string>

#include "Application/Geometria.h"
#include "Application/Modelador.h"
#include "UI/Camera.h"
#include "UI/ConstrutorCena.h"

namespace {

int falhas = 0;

void verifica(bool ok, const std::string& msg) {
    std::printf("[%s] %s\n", ok ? "OK" : "FALHA", msg.c_str());
    if (!ok) ++falhas;
}

bool perto(double a, double b, double tol = 1e-9) { return std::fabs(a - b) <= tol; }

bool mesmaCor(const CorRGB& a, const CorRGB& b) { return a.r == b.r && a.g == b.g && a.b == b.b; }

size_t contaCor(const Cena& c, const CorRGB& cor) {
    size_t n = 0;
    for (const auto& l : c.linhas) n += mesmaCor(l.cor, cor);
    return n;
}
size_t contaPontos(const Cena& c, const CorRGB& cor) {
    size_t n = 0;
    for (const auto& p : c.pontos) n += mesmaCor(p.cor, cor);
    return n;
}

}  // namespace

int main() {
    const CorRGB base{0.8f, 0.8f, 0.8f}, c1{1, 0, 0}, c2{0, 1, 1};

    // --- M: modelador + consulta ---
    Modelador m;
    verifica(m.novoBloco(2, 3, 4), "bloco gerado");
    Contagem k = m.contagem();
    verifica(k.v == 8 && k.e == 12 && k.f == 6 && k.euler() == 2, "contagem 8/12/6");
    verifica(perto(m.areaSuperficie(), 2 * (2 * 4 + 2 * 3 + 4 * 3)), "area do bloco");
    m.translada(1, 1, 1);
    m.escala(2, 2, 2, Geometricos::Pivo::Centroide);
    verifica(perto(m.areaSuperficie(), 4 * 52.0), "area apos escala 2x (via Modelador)");

    Solido& s = *m.solidoAtual();
    auto ev = consultaAdjacencia(s, OperadorAdj::EV, 0);
    auto ee = consultaAdjacencia(s, OperadorAdj::EE, 0);
    auto fe = consultaAdjacencia(s, OperadorAdj::FE, 0);
    verifica(ev.valido && ev.vertices.size() == 2 && ev.aresta, "EV: aresta -> 2 vertices");
    verifica(ee.valido && ee.arestas.size() == 4, "EE: 4 arestas adjacentes");
    verifica(fe.valido && fe.arestas.size() == 4 && fe.face, "FE: face -> 4 arestas");
    verifica(!consultaAdjacencia(s, OperadorAdj::EE, 12).valido && !consultaAdjacencia(s, OperadorAdj::FE, 6).valido &&
                 !consultaAdjacencia(s, OperadorAdj::EV, -1).valido,
             "indices fora da faixa sao invalidos");

    // --- D: cena ---
    Cena cena;
    ConstrutorCena::todosSolidos(cena, m.modelo(), base, 1.0f);
    verifica(cena.linhas.size() == 12, "cena base: 12 linhas (arestas)");

    Cena a;
    ConstrutorCena::todosSolidos(a, m.modelo(), base, 1.0f);
    ConstrutorCena::destaque(a, ev, c1, c2, 4, 3, 10);
    verifica(contaCor(a, c1) == 1 && contaPontos(a, c2) == 2 && contaCor(a, c2) == 0, "EV: 1 linha Cor 1 + 2 pontos Cor 2");

    Cena b;
    ConstrutorCena::destaque(b, ee, c1, c2, 4, 3, 10);
    verifica(contaCor(b, c1) == 1 && contaCor(b, c2) == 4, "EE: 1 linha Cor 1 + 4 linhas Cor 2");

    Cena f;
    ConstrutorCena::destaque(f, fe, c1, c2, 4, 3, 10);
    verifica(contaCor(f, c2) == 4 && contaCor(f, c1) == 4 && contaPontos(f, c1) == 1,
             "FE: 4 linhas Cor 2 (arestas) + estrela Cor 1 (4 linhas + centroide)");
    Cena inv;
    ConstrutorCena::destaque(inv, ResultadoAdjacencia{}, c1, c2, 4, 3, 10);
    verifica(inv.linhas.empty() && inv.pontos.empty(), "selecao invalida nao desenha nada");

    // Bézier
    Geometria g;
    Cena cb;
    ConstrutorCena::curva(cb, g.curva, c1, c2, true, 1.0f);
    verifica(contaCor(cb, c1) == size_t(g.curva.subdivisoes) && contaCor(cb, c2) == 3 && cb.pontos.size() == 4,
             "curva: N segmentos + poligono de controle (3 linhas, 4 pontos)");
    Cena cs;
    ConstrutorCena::superficie(cs, g.superficie, c1, c2, false, 1.0f);
    verifica(cs.linhas.size() == 2 * 13 * 12 && cs.pontos.empty(), "superficie 12x12: 312 isolinhas, sem grade de controle");
    Cena cg;
    ConstrutorCena::superficie(cg, g.superficie, c1, c2, true, 1.0f);
    verifica(contaCor(cg, c2) == 24 && cg.pontos.size() == 16, "grade de controle 4x4: 24 linhas, 16 pontos");
    verifica(m.novaSuperficieBezier(g.superficie, 12, 12), "superficie convertida em casca B-Rep");
    Contagem kc = m.contagem();
    verifica(kc.euler() == 2 && kc.f == 12 * 12 + 1, "casca: Euler 2 e 145 faces");

    Cena gr;
    ConstrutorCena::grade(gr, 5, 1.0f, base);
    verifica(gr.linhas.size() == 22, "grade 11x11: 22 linhas");

    // --- D: câmera ---
    Camera cam;
    Vetor3D mn{-1, -2, 0}, mx{5, 4, 3};
    cam.enquadra(mn, mx);
    bool dentro = true;
    for (float aspecto : {1.0f, 1.7f})
        for (double x : {mn.x, mx.x})
            for (double y : {mn.y, mx.y})
                for (double z : {mn.z, mx.z}) {
                    float nx, ny;
                    dentro = dentro && cam.paraTela({x, y, z}, aspecto, nx, ny) && std::fabs(nx) <= 1 && std::fabs(ny) <= 1;
                }
    verifica(dentro, "enquadra: os 8 cantos da caixa ficam visiveis");
    float nx, ny;
    cam.paraTela(cam.alvo, 1.5f, nx, ny);
    verifica(perto(nx, 0, 1e-5) && perto(ny, 0, 1e-5), "alvo projeta no centro da tela");

    // Consistência paraTela x matrizes (v * P / w)
    float V[16], P[16];
    cam.orbita(30, -10);
    cam.matrizVisao(V);
    cam.matrizProjecao(1.5f, P);
    Vetor3D p{2, 1, 1};
    double e[4] = {V[0] * p.x + V[4] * p.y + V[8] * p.z + V[12], V[1] * p.x + V[5] * p.y + V[9] * p.z + V[13],
                   V[2] * p.x + V[6] * p.y + V[10] * p.z + V[14], 1};
    double cx = P[0] * e[0], cy = P[5] * e[1], cw = P[11] * e[2];
    cam.paraTela(p, 1.5f, nx, ny);
    verifica(perto(cx / cw, nx, 1e-4) && perto(cy / cw, ny, 1e-4), "paraTela == matrizes de visao/projecao");

    float y0 = cam.pitch;
    cam.orbita(0, 1000);
    verifica(cam.pitch <= 89.0f && y0 != cam.pitch, "pitch limitado a +-89 graus");
    float d0 = cam.distancia;
    cam.zoom(2);
    verifica(cam.distancia < d0, "zoom aproxima");

    std::printf(falhas ? "\n%d falha(s)\n" : "\nTodos os testes passaram\n", falhas);
    return falhas ? 1 : 0;
}