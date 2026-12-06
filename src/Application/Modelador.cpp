#include "Application/Modelador.h"
#include "Application/ConsultaAdjacencia.h"

#include "Core/GeradorPrimitivas.h"
#include "Core/OperadoresEuler.h"
#include "Persistence/PersistenciaEuler.h"
#include "Persistence/PersistenciaOBJ.h"
#include "Core/Analise.h"

#include <algorithm>
#include <set>
#include <vector>

bool Modelador::executa(const RegistroOperador& r) {
    if (!Euler::aplica(modelo_, r)) return false;
    if (r.nome == "mvfs") {
        Id s = static_cast<Id>(r.args[0]);
        atual_ = modelo_.getSolido(s);
        if (s >= proxSolido_) proxSolido_ = s + 1;
    }
    historico_.push_back(r);
    return true;
}

bool Modelador::mvfs(Id s, Id f, Id v, double x, double y, double z) {
    return executa({"mvfs", {double(s), double(f), double(v), x, y, z}});
}

bool Modelador::mev(Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, double x, double y, double z) {
    return executa({"mev", {double(s), double(f1), double(f2), double(v1), double(v2), double(v3),
                            double(v4), x, y, z}});
}

bool Modelador::mef(Id s, Id f1, Id f2, Id v1, Id v2, Id v3, Id v4, Id f) {
    return executa({"mef", {double(s), double(f1), double(f2), double(v1), double(v2), double(v3),
                            double(v4), double(f)}});
}

bool Modelador::executaSequencia(const HistoricoOperadores& h) {
    if (h.empty()) return false;
    for (const auto& r : h)
        if (!executa(r)) return false;
    return true;
}

bool Modelador::novoBloco(double l, double a, double p) {
    return executaSequencia(GeradorPrimitivas::sequenciaBloco(l, a, p, proxSolido_));
}

bool Modelador::novaEsfera(double r, int meridianos, int paralelos) {
    return executaSequencia(GeradorPrimitivas::sequenciaEsfera(r, meridianos, paralelos, proxSolido_));
}

bool Modelador::novoCilindro(double r, double h, int divisoes) {
    return executaSequencia(GeradorPrimitivas::sequenciaCilindro(r, h, divisoes, proxSolido_));
}

bool Modelador::novaSuperficieBezier(const SuperficieBezier& s, int Nu, int Nv) {
    if (!executaSequencia(s.sequenciaCasca(Nu, Nv, proxSolido_))) return false;
    if (Face* verso = modelo_.fface(atual_, 1)) verso->verso = true;
    return true;
}

bool Modelador::selecionaSolido(Solido* s) {
    if (!s || modelo_.getSolido(s->id) != s) return false;
    atual_ = s;
    return true;
}

bool Modelador::excluiSolidoAtual() {
    if (!atual_) return false;
    const Id id = atual_->id;
    Solido* novoAtual = atual_->ant ? atual_->ant : atual_->prox;

    if (!modelo_.desligaSolido(atual_)) return false;

    // Todo operador de Euler tem o id do sólido em args[0]: some do histórico (e do "Salvar ops").
    historico_.erase(std::remove_if(historico_.begin(), historico_.end(),
                                    [id](const RegistroOperador& r) {
                                        return !r.args.empty() && static_cast<Id>(r.args[0]) == id;
                                    }),
                     historico_.end());
    atual_ = novoAtual;
    return true;
}

void Modelador::translada(double dx, double dy, double dz) {
    if (atual_) Geometricos::translacao(*atual_, dx, dy, dz);
}

void Modelador::escala(double sx, double sy, double sz, Geometricos::Pivo pivo) {
    if (atual_) Geometricos::escala(*atual_, sx, sy, sz, pivo);
}

void Modelador::rotaciona(double graus, const Vetor3D& eixo, Geometricos::Pivo pivo) {
    if (atual_) Geometricos::rotacao(*atual_, graus, eixo, pivo);
}

bool Modelador::extrudeAresta(int indice, double dx, double dy, double dz, int lado) {
    if (!atual_) return false;
    if (dx == 0.0 && dy == 0.0 && dz == 0.0) return false;

    const auto arestas = arestasOrdenadas(*atual_);
    if (indice < 0 || indice >= static_cast<int>(arestas.size())) return false;
    const Aresta* a = arestas[indice];
    if (!a->he1 || !a->he2) return false;

    // Semi-aresta h (va -> vb) cuja face será "esticada".
    const SemiAresta* h;
    if (lado == 1) h = a->he1;
    else if (lado == 2) h = a->he2;
    else h = (!a->he1->ciclo->face->verso && a->he2->ciclo->face->verso) ? a->he2 : a->he1;

    const SemiAresta* hn = h->prox;
    if (!hn || !hn->prox || hn->prox == h) return false;  // ciclo com menos de 3 semi-arestas

    const Face* face = h->ciclo->face;
    const Vertice* va = h->vertice;
    const Vertice* vb = hn->vertice;
    const Vertice* vn = hn->prox->vertice;
    if (va == vb) return false;

    // Ids livres para os 2 vértices e a face novos.
    Id maxV = 0, maxF = 0;
    for (const Vertice* v = atual_->vertices; v; v = v->prox) maxV = std::max(maxV, v->id);
    for (const Face* f = atual_->faces; f; f = f->prox) maxF = std::max(maxF, f->id);

    // Copia tudo o que for necessário antes de modificar a topologia.
    const Id s = atual_->id, f = face->id;
    const Id ida = va->id, idb = vb->id, idn = vn->id;
    const Id ida2 = maxV + 1, idb2 = maxV + 2, idq = maxF + 1;
    const Vetor3D pa = va->coord, pb = vb->coord;

    return mev(s, f, f, ida, idb, idb, ida2, pa.x + dx, pa.y + dy, pa.z + dz) &&   // haste em va
           mev(s, f, f, idb, idn, idn, idb2, pb.x + dx, pb.y + dy, pb.z + dz) &&   // haste em vb
           mef(s, f, f, ida2, ida, idb2, idb, idq);                                // fecha o quadrilátero
}

bool Modelador::extrudeVertice(Id idVertice, double dx, double dy, double dz) {
    if (!atual_) return false;
    if (dx == 0.0 && dy == 0.0 && dz == 0.0) return false;

    const Vertice* v = nullptr;
    Id maxV = 0;
    for (const Vertice* p = atual_->vertices; p; p = p->prox) {
        maxV = std::max(maxV, p->id);
        if (p->id == idVertice) v = p;
    }
    if (!v || !v->semiAresta || v->semiAresta->vertice != v) return false;

    // Gira em torno do vértice (par()->prox também sai dele) e prefere a face verso.
    const SemiAresta* inicio = v->semiAresta;
    const SemiAresta* h = inicio;
    const SemiAresta* escolhida = inicio;
    do {
        if (h->ciclo->face->verso) {
            escolhida = h;
            break;
        }
        const SemiAresta* p = h->par();
        if (!p) break;  // vértice isolado (só MVFS)
        h = p->prox;
    } while (h && h != inicio);

    // Copia tudo antes de modificar a topologia.
    const Id s = atual_->id;
    const Id f = escolhida->ciclo->face->id;
    const Id vn = escolhida->prox->vertice->id;
    const Vetor3D p = v->coord;

    return mev(s, f, f, idVertice, vn, vn, maxV + 1, p.x + dx, p.y + dy, p.z + dz);
}

bool Modelador::extrudeFace(int indice, double dx, double dy, double dz) {
    if (!atual_) return false;
    if (dx == 0.0 && dy == 0.0 && dz == 0.0) return false;

    const auto faces = facesOrdenadas(*atual_);
    if (indice < 0 || indice >= static_cast<int>(faces.size())) return false;
    const Face* face = faces[indice];
    if (!face->cicloExterno || !face->cicloExterno->semiAresta) return false;
    if (face->ciclos != face->cicloExterno || face->ciclos->prox) return false;  // sem furos

    struct V {
        Id id;
        Vetor3D p;
    };
    std::vector<V> u;
    std::set<Id> distintos;
    const SemiAresta* ini = face->cicloExterno->semiAresta;
    const SemiAresta* h = ini;
    do {
        // Vértice repetido no ciclo (haste, por exemplo): fhe() ficaria ambíguo.
        if (!distintos.insert(h->vertice->id).second) return false;
        u.push_back({h->vertice->id, h->vertice->coord});
    } while ((h = h->prox) != ini);
    const int n = static_cast<int>(u.size());
    if (n < 3) return false;

    Id maxV = 0, maxF = 0;
    for (const Vertice* v = atual_->vertices; v; v = v->prox) maxV = std::max(maxV, v->id);
    for (const Face* f = atual_->faces; f; f = f->prox) maxF = std::max(maxF, f->id);

    const Id s = atual_->id, f = face->id;
    auto novo = [&](int k) { return maxV + 1 + k; };  // id do vértice u[k]'

    // 1) Anel: haste em cada vértice, dentro da face.
    for (int k = 0; k < n; ++k) {
        const int kn = (k + 1) % n;
        if (!mev(s, f, f, u[k].id, u[kn].id, u[kn].id, novo(k), u[k].p.x + dx, u[k].p.y + dy,
                 u[k].p.z + dz))
            return false;
    }
    // 2) Laterais: n-1 quadriláteros e o de fechamento.
    Id proxF = maxF + 1;
    for (int k = 0; k + 1 < n; ++k)
        if (!mef(s, f, f, novo(k), u[k].id, novo(k + 1), u[k + 1].id, proxF++)) return false;
    return mef(s, f, f, novo(n - 1), u[n - 1].id, novo(0), novo(1), proxF);
}

Contagem Modelador::contagem() const { return atual_ ? Modelo::contar(*atual_) : Contagem{}; }

double Modelador::areaSuperficie() const { return atual_ ? Analise::areaSuperficie(*atual_) : 0.0; }

void Modelador::limpar() {
    modelo_.limpa();
    historico_.clear();
    atual_ = nullptr;
    proxSolido_ = 1;
}

bool Modelador::salvarOBJ(const std::string& caminho) const {
    // Salva todos os sólidos do modelo (não só o último criado).
    Solido* primeiro = const_cast<Modelo&>(modelo_).primeiroSolido();
    return primeiro && PersistenciaOBJ::salvar(primeiro, caminho);
}

// Substitui o modelo; o histórico de operadores é descartado (o OBJ não é uma sequência de Euler).
bool Modelador::lerOBJ(const std::string& caminho) {
    modelo_.limpa();
    historico_.clear();
    atual_ = PersistenciaOBJ::ler(modelo_, caminho);
    proxSolido_ = atual_ ? atual_->id + 1 : 1;
    return atual_ != nullptr;
}

bool Modelador::salvarOperadores(const std::string& caminho) const {
    return PersistenciaEuler::salvar(historico_, caminho);
}

bool Modelador::lerOperadores(const std::string& caminho) {
    HistoricoOperadores lido;
    if (!PersistenciaEuler::ler(lido, caminho)) return false;
    modelo_.limpa();
    historico_.clear();
    atual_ = nullptr;
    proxSolido_ = 1;
    for (const auto& r : lido)
        if (!executa(r)) return false;
    return true;
}