#include "Persistence/PersistenciaOBJ.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <vector>

namespace PersistenciaOBJ {

namespace {

// Escreve vértices e faces de um sólido. 'offset' = vértices já escritos de sólidos anteriores
// (índices do OBJ são globais). Devolve a quantidade de vértices escritos.
int escreveSolido(std::ostream& out, const Solido& s, int offset) {
    std::vector<Vertice*> vs;
    for (Vertice* v = s.vertices; v; v = v->prox) vs.push_back(v);
    std::sort(vs.begin(), vs.end(), [](const Vertice* a, const Vertice* b) { return a->id < b->id; });

    out << "o solido_" << s.id << '\n';
    std::map<const Vertice*, int> indice;
    for (size_t i = 0; i < vs.size(); ++i) {
        indice[vs[i]] = offset + static_cast<int>(i) + 1;
        out << "v " << vs[i]->coord.x << ' ' << vs[i]->coord.y << ' ' << vs[i]->coord.z << '\n';
    }

    std::vector<Face*> fs;
    for (Face* f = s.faces; f; f = f->prox) fs.push_back(f);
    std::sort(fs.begin(), fs.end(), [](const Face* a, const Face* b) { return a->id < b->id; });
    for (const Face* f : fs) {
        if (!f->cicloExterno || !f->cicloExterno->semiAresta) continue;
        out << 'f';
        const SemiAresta* h = f->cicloExterno->semiAresta;
        do {
            out << ' ' << indice[h->vertice];
        } while ((h = h->prox) != f->cicloExterno->semiAresta);
        out << '\n';
    }
    return static_cast<int>(vs.size());
}

}  // namespace

bool salvar(const Solido& s, const std::string& caminho) {
    std::ofstream out(caminho);
    if (!out) return false;
    out.precision(10);
    escreveSolido(out, s, 0);
    return static_cast<bool>(out);
}

// Salva a lista encadeada de sólidos (primeiro, primeiro->prox, ...) num único OBJ.
bool salvar(const Solido* primeiro, const std::string& caminho) {
    if (!primeiro) return false;
    std::ofstream out(caminho);
    if (!out) return false;
    out.precision(10);
    int offset = 0;
    for (const Solido* s = primeiro; s; s = s->prox) offset += escreveSolido(out, *s, offset);
    return static_cast<bool>(out);
}

namespace {

// Índice (base 0) de um token "i", "i/t", "i//n" ou "i/t/n"; -1 se inválido.
int indiceToken(const std::string& tok, int nVertices) {
    try {
        int i = std::stoi(tok.substr(0, tok.find('/')));
        if (i > 0) i -= 1;
        else if (i < 0) i += nVertices;
        else return -1;
        return (i >= 0 && i < nVertices) ? i : -1;
    } catch (...) {
        return -1;
    }
}

}  // namespace

Solido* ler(Modelo& m, const std::string& caminho) {
    std::ifstream in(caminho);
    if (!in) return nullptr;

    std::vector<Vetor3D> coords;
    std::vector<std::vector<int>> faces;
    std::string linha;
    while (std::getline(in, linha)) {
        std::istringstream ss(linha);
        std::string tag;
        if (!(ss >> tag)) continue;
        if (tag == "v") {
            Vetor3D p;
            if (!(ss >> p.x >> p.y >> p.z)) return nullptr;
            coords.push_back(p);
        } else if (tag == "f") {
            std::vector<int> f;
            std::string tok;
            while (ss >> tok) {
                int i = indiceToken(tok, static_cast<int>(coords.size()));
                if (i < 0) return nullptr;
                f.push_back(i);
            }
            if (f.size() < 3) return nullptr;
            faces.push_back(std::move(f));
        }
    }
    if (faces.empty()) return nullptr;

    // Validação antes de alocar: cada aresta orientada aparece uma vez e tem a oposta (malha fechada).
    std::set<std::pair<int, int>> orientadas;
    for (const auto& f : faces) {
        for (size_t k = 0; k < f.size(); ++k) {
            int a = f[k], b = f[(k + 1) % f.size()];
            if (a == b || !orientadas.insert({a, b}).second) {
                std::cerr << "obj: aresta " << a + 1 << "-" << b + 1 << " degenerada ou repetida\n";
                return nullptr;
            }
        }
    }
    for (const auto& e : orientadas)
        if (!orientadas.count({e.second, e.first})) {
            std::cerr << "obj: malha aberta ou orientacao inconsistente na aresta " << e.first + 1
                      << "-" << e.second + 1 << "\n";
            return nullptr;
        }

    // Construção da topologia.
    Id idSolido = 1;
    for (Solido* s = m.primeiroSolido(); s; s = s->prox) idSolido = std::max(idSolido, s->id + 1);
    Solido* sol = m.novoSolido();
    sol->id = idSolido;

    std::vector<Vertice*> vtx(coords.size(), nullptr);
    for (const auto& f : faces)
        for (int i : f)
            if (!vtx[i]) {
                vtx[i] = m.novoVertice(sol);
                vtx[i]->id = i + 1;
                vtx[i]->coord = coords[i];
            }

    std::map<std::pair<int, int>, SemiAresta*> porAresta;
    Id idFace = 1;
    for (const auto& f : faces) {
        Face* face = m.novaFace(sol);
        face->id = idFace++;
        Ciclo* ciclo = m.novoCiclo(face);
        face->cicloExterno = ciclo;

        std::vector<SemiAresta*> hs;
        for (int i : f) {
            SemiAresta* h = m.novaSemiAresta();
            h->vertice = vtx[i];
            h->ciclo = ciclo;
            if (!vtx[i]->semiAresta) vtx[i]->semiAresta = h;
            hs.push_back(h);
        }
        for (size_t k = 0; k < hs.size(); ++k) {
            hs[k]->prox = hs[(k + 1) % hs.size()];
            hs[k]->ant = hs[(k + hs.size() - 1) % hs.size()];
            porAresta[{f[k], f[(k + 1) % f.size()]}] = hs[k];
        }
        ciclo->semiAresta = hs[0];
    }

    for (const auto& [chave, h] : porAresta) {
        if (h->aresta) continue;
        SemiAresta* oposta = porAresta[{chave.second, chave.first}];
        Aresta* a = m.novaAresta(sol);
        a->he1 = h;
        a->he2 = oposta;
        h->aresta = oposta->aresta = a;
    }
    return sol;
}

}  // namespace PersistenciaOBJ