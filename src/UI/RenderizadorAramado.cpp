#include "UI/RenderizadorAramado.h"

#include "UI/UiFramework.h"

void RenderizadorAramado::desenha(const Cena& cena, const Camera& camera, int x, int y, int largura,
                                  int altura) const {
    if (largura <= 0 || altura <= 0) return;
    glViewport(x, y, largura, altura);

    float proj[16], vis[16];
    camera.matrizProjecao(static_cast<float>(largura) / altura, proj);
    camera.matrizVisao(vis);
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(proj);
    glMatrixMode(GL_MODELVIEW);
    glLoadMatrixf(vis);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_POINT_SMOOTH);

    // Linhas, agrupadas por espessura consecutiva.
    bool aberto = false;
    float espAtual = -1.0f;
    for (const Linha& l : cena.linhas) {
        if (!aberto || l.espessura != espAtual) {
            if (aberto) glEnd();
            glLineWidth(l.espessura);
            glBegin(GL_LINES);
            aberto = true;
            espAtual = l.espessura;
        }
        glColor3f(l.cor.r, l.cor.g, l.cor.b);
        glVertex3d(l.a.x, l.a.y, l.a.z);
        glVertex3d(l.b.x, l.b.y, l.b.z);
    }
    if (aberto) glEnd();

    // Pontos, agrupados por tamanho consecutivo.
    aberto = false;
    espAtual = -1.0f;
    for (const Ponto& p : cena.pontos) {
        if (!aberto || p.tamanho != espAtual) {
            if (aberto) glEnd();
            glPointSize(p.tamanho);
            glBegin(GL_POINTS);
            aberto = true;
            espAtual = p.tamanho;
        }
        glColor3f(p.cor.r, p.cor.g, p.cor.b);
        glVertex3d(p.p.x, p.p.y, p.p.z);
    }
    if (aberto) glEnd();

    glLineWidth(1.0f);
    glPointSize(1.0f);
    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_POINT_SMOOTH);
}