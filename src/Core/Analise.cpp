#include "Core/Analise.h"

#include <cmath>

namespace Analise
{

    namespace
    {

        Vetor3D menos(const Vetor3D &a, const Vetor3D &b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

        Vetor3D cruz(const Vetor3D &a, const Vetor3D &b)
        {
            return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
        }

    } // namespace

    double areaFace(const Face &f)
    {
        if (!f.cicloExterno || !f.cicloExterno->semiAresta)
            return 0.0;
        const SemiAresta *inicio = f.cicloExterno->semiAresta;
        const Vetor3D v0 = inicio->vertice->coord;

        // Leque: soma vetorial dos produtos (vi - v0) x (vi+1 - v0); a norma da soma é 2 * área.
        // Para faces convexas coincide com somar 0.5*||...|| de cada triângulo; para faces
        // côncavas planas continua correta.
        Vetor3D soma;
        const SemiAresta *h = inicio->prox;
        while (h->prox != inicio)
        {
            Vetor3D c = cruz(menos(h->vertice->coord, v0), menos(h->prox->vertice->coord, v0));
            soma.x += c.x;
            soma.y += c.y;
            soma.z += c.z;
            h = h->prox;
        }
        return 0.5 * std::sqrt(soma.x * soma.x + soma.y * soma.y + soma.z * soma.z);
    }

    double areaSuperficie(const Solido &s)
    {
        double total = 0.0;
        for (const Face *f = s.faces; f; f = f->prox)
            if (!f->verso)
                total += areaFace(*f);
        return total;
    }

    Vetor3D normalFace(const Face &f)
    {
        if (!f.cicloExterno || !f.cicloExterno->semiAresta)
            return {};
        const SemiAresta *inicio = f.cicloExterno->semiAresta;
        Vetor3D n;
        const SemiAresta *h = inicio;
        do
        {
            const Vetor3D &c = h->vertice->coord;
            const Vetor3D &p = h->prox->vertice->coord;
            n.x += (c.y - p.y) * (c.z + p.z);
            n.y += (c.z - p.z) * (c.x + p.x);
            n.z += (c.x - p.x) * (c.y + p.y);
        } while ((h = h->prox) != inicio);

        const double len = std::sqrt(n.x * n.x + n.y * n.y + n.z * n.z);
        if (len == 0.0)
            return {};
        return {n.x / len, n.y / len, n.z / len};
    }

} // namespace Analise