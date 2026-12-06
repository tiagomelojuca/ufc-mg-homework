#pragma once

#include <string>

#include "Core/Bezier.h"
#include "Core/OperadoresGeometricos.h"
#include "Core/RegistroOperador.h"
#include "Core/Solido.h"

class Modelador {
public:
    Modelador() = default;

    Modelo& modelo() { return modelo_; }
    const Modelo& modelo() const { return modelo_; }
    const HistoricoOperadores& historico() const { return historico_; }

    Solido* solidoAtual() const { return atual_; }
    bool selecionaSolido(Solido* s);  // torna 's' o sólido ativo (deve pertencer ao modelo)
    bool excluiSolidoAtual();         // remove o sólido ativo; o vizinho vira o ativo

    // Operadores de Euler: executam e registram no histórico (só se bem-sucedidos).
    bool mvfs(Id s, Id f, Id v, double x, double y, double z);
    bool mev(Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, double x, double y, double z);
    bool mef(Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, Id f);

    // Primitivas (via MVFS/MEV/MEF, registradas no histórico). Retornam false se inválidas.
    bool novoBloco(double largura, double altura, double profundidade);
    bool novaEsfera(double raio, int meridianos, int paralelos);
    bool novoCilindro(double raio, double altura, int divisoes);

    // Casca B-Rep a partir de uma superfície de Bézier discretizada (Nu x Nv).
    bool novaSuperficieBezier(const SuperficieBezier& s, int Nu, int Nv);

    // Transformações sobre o sólido ativo.
    void translada(double dx, double dy, double dz);
    void escala(double sx, double sy, double sz, Geometricos::Pivo pivo);
    void rotaciona(double graus, const Vetor3D& eixo, Geometricos::Pivo pivo);
    
    // Operação de extrude, faz a extrusão do objeto a partir do id, pelo vetor (dx, dy, dz)
    bool extrudeAresta(int indice, double dx, double dy, double dz, int lado = 0);
    bool extrudeVertice(Id idVertice, double dx, double dy, double dz);
    bool extrudeFace(int indice, double dx, double dy, double dz);

    // Análise do sólido ativo (zeros se não houver).
    Contagem contagem() const;
    double areaSuperficie() const;

    void limpar();  // descarta modelo, histórico e sólido ativo

    bool salvarOBJ(const std::string& caminho) const;
    bool lerOBJ(const std::string& caminho);
    bool salvarOperadores(const std::string& caminho) const;
    bool lerOperadores(const std::string& caminho);  // reconstrói o sólido por replay

private:
    bool executa(const RegistroOperador& r);
    bool executaSequencia(const HistoricoOperadores& h);

    Modelo modelo_;
    Solido* atual_ = nullptr;
    Id proxSolido_ = 1;
    HistoricoOperadores historico_;
};