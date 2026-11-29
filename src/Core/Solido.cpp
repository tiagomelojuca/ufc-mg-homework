#include "Core/Solido.h"

SemiAresta* SemiAresta::par() const {
    if (!aresta) return nullptr;
    return (this == aresta->he1) ? aresta->he2 : aresta->he1;
}

Modelo::~Modelo() { limpa(); }

namespace {
// Insere 'no' no início da lista cuja cabeça é 'cabeca'.
template <typename T>
void insereCabeca(T*& cabeca, T* no) {
    no->prox = cabeca;
    no->ant = nullptr;
    if (cabeca) cabeca->ant = no;
    cabeca = no;
}
}  // namespace

Solido* Modelo::novoSolido() {
    Solido* s = new Solido;
    insereCabeca(primeiros_, s);
    return s;
}

Face* Modelo::novaFace(Solido* onde) {
    Face* f = new Face;
    insereCabeca(onde->faces, f);
    f->solido = onde;
    return f;
}

Ciclo* Modelo::novoCiclo(Face* onde) {
    Ciclo* c = new Ciclo;
    insereCabeca(onde->ciclos, c);
    c->face = onde;
    return c;
}

Aresta* Modelo::novaAresta(Solido* onde) {
    Aresta* a = new Aresta;
    a->id = proxIdAresta_++;
    insereCabeca(onde->arestas, a);
    return a;
}

Vertice* Modelo::novoVertice(Solido* onde) {
    Vertice* v = new Vertice;
    insereCabeca(onde->vertices, v);
    return v;
}

SemiAresta* Modelo::novaSemiAresta() {
    SemiAresta* he = new SemiAresta;
    semiArestas_.push_back(he);
    return he;
}

SemiAresta* Modelo::addhe(Aresta* e, Vertice* v, SemiAresta* onde, Sinal sinal) {
    SemiAresta* he;
    if (onde->aresta == nullptr) {
        he = onde;  // semi-aresta "solta" (início): reaproveita
    } else {
        he = novaSemiAresta();
        onde->ant->prox = he;
        he->ant = onde->ant;
        onde->ant = he;
        he->prox = onde;
    }
    he->aresta = e;
    he->vertice = v;
    he->ciclo = onde->ciclo;
    if (sinal == Sinal::Mais)
        e->he1 = he;
    else
        e->he2 = he;
    return he;
}

SemiAresta* Modelo::delhe(SemiAresta*) { return nullptr; }  // TODO
void Modelo::removeAresta(Aresta*, Solido*) {}              // TODO

Solido* Modelo::getSolido(Id id) const {
    for (Solido* s = primeiros_; s; s = s->prox)
        if (s->id == id) return s;
    return nullptr;
}

Face* Modelo::fface(Solido* s, Id id) const {
    for (Face* f = s->faces; f; f = f->prox)
        if (f->id == id) return f;
    return nullptr;
}

SemiAresta* Modelo::fhe(Face* f, Id v1, Id v2) const {
    for (Ciclo* l = f->ciclos; l; l = l->prox) {
        SemiAresta* h = l->semiAresta;
        if (!h) continue;
        do {
            if (h->vertice->id == v1 && h->prox->vertice->id == v2) return h;
        } while ((h = h->prox) != l->semiAresta);
    }
    return nullptr;
}

Contagem Modelo::contar(const Solido& s) {
    Contagem c;
    for (Vertice* v = s.vertices; v; v = v->prox) ++c.v;
    for (Aresta* a = s.arestas; a; a = a->prox) ++c.e;
    for (Face* f = s.faces; f; f = f->prox) ++c.f;
    return c;
}

bool Modelo::consistente(const Solido& s) {
    for (Aresta* a = s.arestas; a; a = a->prox) {
        if (!a->he1 || !a->he2) return false;
        if (a->he1->aresta != a || a->he2->aresta != a) return false;
        if (a->he1->par() != a->he2 || a->he2->par() != a->he1) return false;
    }
    for (Face* f = s.faces; f; f = f->prox) {
        if (!f->cicloExterno || f->cicloExterno->face != f) return false;
        for (Ciclo* l = f->ciclos; l; l = l->prox) {
            if (l->face != f || !l->semiAresta) return false;
            SemiAresta* h = l->semiAresta;
            do {
                if (h->ciclo != l || h->prox->ant != h || !h->vertice) return false;
            } while ((h = h->prox) != l->semiAresta);
        }
    }
    return true;
}

void Modelo::limpa() {
    while (primeiros_) {
        Solido* s = primeiros_;
        primeiros_ = s->prox;
        while (s->faces) {
            Face* f = s->faces;
            s->faces = f->prox;
            while (f->ciclos) {
                Ciclo* c = f->ciclos;
                f->ciclos = c->prox;
                delete c;
            }
            delete f;
        }
        while (s->arestas) {
            Aresta* a = s->arestas;
            s->arestas = a->prox;
            delete a;
        }
        while (s->vertices) {
            Vertice* v = s->vertices;
            s->vertices = v->prox;
            delete v;
        }
        delete s;
    }
    for (SemiAresta* he : semiArestas_) delete he;
    semiArestas_.clear();
    proxIdAresta_ = 1;
}