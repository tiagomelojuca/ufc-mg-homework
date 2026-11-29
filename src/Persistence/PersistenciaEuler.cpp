#include "Persistence/PersistenciaEuler.h"

#include <fstream>
#include <sstream>

namespace PersistenciaEuler {

bool salvar(const HistoricoOperadores& h, const std::string& caminho) {
    std::ofstream out(caminho);
    if (!out) return false;
    out.precision(17);
    for (const auto& r : h) {
        out << r.nome;
        for (double a : r.args) out << ' ' << a;
        out << '\n';
    }
    return static_cast<bool>(out);
}

bool ler(HistoricoOperadores& h, const std::string& caminho) {
    std::ifstream in(caminho);
    if (!in) return false;
    HistoricoOperadores lido;
    std::string linha;
    while (std::getline(in, linha)) {
        auto pos = linha.find('#');
        if (pos != std::string::npos) linha.erase(pos);
        std::istringstream ss(linha);
        RegistroOperador r;
        if (!(ss >> r.nome)) continue;
        double v;
        while (ss >> v) r.args.push_back(v);
        if (!ss.eof()) return false;  // token não numérico
        lido.push_back(std::move(r));
    }
    h = std::move(lido);
    return true;
}

}  // namespace PersistenciaEuler