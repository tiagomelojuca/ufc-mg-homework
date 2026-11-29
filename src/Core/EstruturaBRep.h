#pragma once

#include "Core/Vetor3D.h"

using Id = int;

struct Solido;
struct Face;
struct Ciclo;
struct SemiAresta;
struct Aresta;
struct Vertice;

enum class Sinal { Mais, Menos };

struct Vertice {
    Id id = 0;
    SemiAresta* semiAresta = nullptr;  // vedge
    Vetor3D coord;                     // vcoord
    Vertice *prox = nullptr, *ant = nullptr;
};

struct Aresta {
    Id id = 0;
    SemiAresta *he1 = nullptr, *he2 = nullptr;
    Aresta *prox = nullptr, *ant = nullptr;
};

struct SemiAresta {
    Aresta* aresta = nullptr;                    // edg
    Vertice* vertice = nullptr;                  // vtx (vértice inicial)
    Ciclo* ciclo = nullptr;                      // wloop
    SemiAresta *prox = nullptr, *ant = nullptr;  // nxt, prv

    SemiAresta* par() const;  // Mate
};

struct Ciclo {
    SemiAresta* semiAresta = nullptr;  // ledg
    Face* face = nullptr;              // lface
    Ciclo *prox = nullptr, *ant = nullptr;
};

struct Face {
    Id id = 0;
    Solido* solido = nullptr;       // fsolid
    Ciclo* cicloExterno = nullptr;  // flout
    Ciclo* ciclos = nullptr;        // floops
    Vetor3D equacao;                // feq (normal) // TODO
    bool verso = false;  
    Face *prox = nullptr, *ant = nullptr;
};

struct Solido {
    Id id = 0;
    Face* faces = nullptr;
    Aresta* arestas = nullptr;
    Vertice* vertices = nullptr;
    Solido *prox = nullptr, *ant = nullptr;
};