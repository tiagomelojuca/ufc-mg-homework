#pragma once

#include <vector>

#include "Core/OperadoresAdjacencia.h"
#include "Core/Solido.h"

// M (Modelo): consulta de adjacência sobre o sólido, por índice nas listas ordenadas por id.
enum class OperadorAdj { EV, EE, FE };

struct ResultadoAdjacencia {
    bool valido = false;
    OperadorAdj op = OperadorAdj::EV;
    const Aresta* aresta = nullptr;  // entidade selecionada (EV, EE)
    const Face* face = nullptr;      // entidade selecionada (FE)
    std::vector<Vertice*> vertices;  // resultado de EV
    std::vector<Aresta*> arestas;    // resultado de EE e FE
};

std::vector<Aresta*> arestasOrdenadas(const Solido& s);
std::vector<Face*> facesOrdenadas(const Solido& s);

// EV e EE selecionam uma aresta; FE seleciona uma face. 'indice' começa em 0.
ResultadoAdjacencia consultaAdjacencia(const Solido& s, OperadorAdj op, int indice);