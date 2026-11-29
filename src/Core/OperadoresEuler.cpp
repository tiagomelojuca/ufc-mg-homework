#include "Core/OperadoresEuler.h"

#include <iostream>

namespace Euler {

Solido* mvfs(Modelo& m, Id s, Id f, Id v, double x, double y, double z) {
    Solido* novoS = m.novoSolido();
    Face* novaF = m.novaFace(novoS);
    Ciclo* novoL = m.novoCiclo(novaF);
    Vertice* novoV = m.novoVertice(novoS);
    SemiAresta* he = m.novaSemiAresta();

    novoS->id = s;
    novaF->id = f;
    novaF->cicloExterno = novoL;
    novoL->semiAresta = he;
    he->ciclo = novoL;
    he->prox = he->ant = he;  // situação única: semi-aresta sem aresta
    he->vertice = novoV;
    he->aresta = nullptr;
    novoV->id = v;
    novoV->coord = {x, y, z};
    novoV->semiAresta = he;
    return novoS;
}

void lmev(Modelo& m, SemiAresta* he1, SemiAresta* he2, Id v, double x, double y, double z) {
    Solido* sol = he1->ciclo->face->solido;
    Aresta* novaA = m.novaAresta(sol);
    Vertice* novoV = m.novoVertice(sol);
    novoV->id = v;
    novoV->coord = {x, y, z};

    Vertice* velho = he2->vertice;

    // Semi-arestas de he1 até he2 (exclusive) passam a sair do novo vértice.
    SemiAresta* he = he1;
    while (he != he2) {
        he->vertice = novoV;
        he = he->par()->prox;
    }

    // MENOS primeiro: vale também para he1 == he2 (haste), onde a ordem importa.
    SemiAresta* hMenos = m.addhe(novaA, velho, he1, Sinal::Menos);  // velho -> novo
    SemiAresta* hMais = m.addhe(novaA, novoV, he2, Sinal::Mais);    // novo -> velho

    novoV->semiAresta = hMais;
    velho->semiAresta = hMenos;
}

Face* lmef(Modelo& m, SemiAresta* he1, SemiAresta* he2, Id f) {
    Solido* sol = he1->ciclo->face->solido;
    Face* novaF = m.novaFace(sol);
    Ciclo* novoL = m.novoCiclo(novaF);
    Aresta* novaA = m.novaAresta(sol);
    novaF->id = f;
    novaF->cicloExterno = novoL;

    SemiAresta* he = he1;
    while (he != he2) {
        he->ciclo = novoL;
        he = he->prox;
    }

    SemiAresta* nhe1 = m.addhe(novaA, he2->vertice, he1, Sinal::Menos);
    SemiAresta* nhe2 = m.addhe(novaA, he1->vertice, he2, Sinal::Mais);

    nhe1->ant->prox = nhe2;
    nhe2->ant->prox = nhe1;
    SemiAresta* temp = nhe1->ant;
    nhe1->ant = nhe2->ant;
    nhe2->ant = temp;

    novoL->semiAresta = nhe1;
    he2->ciclo->semiAresta = nhe2;
    if (he1 == he2) nhe1->ciclo = novoL;
    return novaF;
}

int mev(Modelo& m, Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, double x, double y, double z) {
    Solido* sol = m.getSolido(s);
    if (!sol) {
        std::cerr << "mev: solido " << s << " nao encontrado\n";
        return ERRO;
    }
    Face* face1 = m.fface(sol, f1);
    if (!face1) {
        std::cerr << "mev: face " << f1 << " nao encontrada no solido " << s << "\n";
        return ERRO;
    }
    Face* face2 = m.fface(sol, f2);
    if (!face2) {
        std::cerr << "mev: face " << f2 << " nao encontrada no solido " << s << "\n";
        return ERRO;
    }
    SemiAresta* he1 = m.fhe(face1, v1, v2);
    if (!he1) {
        std::cerr << "mev: aresta " << v1 << "-" << v2 << " nao encontrada na face " << f1 << "\n";
        return ERRO;
    }
    SemiAresta* he2 = m.fhe(face2, v1, v3);
    if (!he2) {
        std::cerr << "mev: aresta " << v1 << "-" << v3 << " nao encontrada na face " << f2 << "\n";
        return ERRO;
    }
    lmev(m, he1, he2, v4, x, y, z);
    return SUCESSO;
}

Face* mef(Modelo& m, Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, Id f) {
    Solido* sol = m.getSolido(s);
    if (!sol) {
        std::cerr << "mef: solido " << s << " nao encontrado\n";
        return nullptr;
    }
    Face* face1 = m.fface(sol, f1);
    Face* face2 = m.fface(sol, f2);
    if (!face1 || !face2) {
        std::cerr << "mef: face " << (face1 ? f2 : f1) << " nao encontrada no solido " << s << "\n";
        return nullptr;
    }
    SemiAresta* he1 = m.fhe(face1, v1, v2);
    if (!he1) {
        std::cerr << "mef: aresta " << v1 << "-" << v2 << " nao encontrada na face " << f1 << "\n";
        return nullptr;
    }
    SemiAresta* he2 = m.fhe(face2, v3, v4);
    if (!he2) {
        std::cerr << "mef: aresta " << v3 << "-" << v4 << " nao encontrada na face " << f2 << "\n";
        return nullptr;
    }
    return lmef(m, he1, he2, f);
}

bool aplica(Modelo& m, const RegistroOperador& r) {
    const auto& a = r.args;
    auto id = [&](size_t i) { return static_cast<Id>(a[i]); };
    if (r.nome == "mvfs" && a.size() == 6)
        return mvfs(m, id(0), id(1), id(2), a[3], a[4], a[5]) != nullptr;
    if (r.nome == "mev" && a.size() == 10)
        return mev(m, id(0), id(1), id(2), id(3), id(4), id(5), id(6), a[7], a[8], a[9]) == SUCESSO;
    if (r.nome == "mef" && a.size() == 8)
        return mef(m, id(0), id(1), id(2), id(3), id(4), id(5), id(6), id(7)) != nullptr;
    std::cerr << "operador invalido: " << r.nome << " (" << a.size() << " args)\n";
    return false;
}

}  // namespace Euler