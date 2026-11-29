#include "Application/Modelador.h"

#include "Core/OperadoresEuler.h"
#include "Persistence/PersistenciaEuler.h"

bool Modelador::executa(const RegistroOperador& r) {
    if (!Euler::aplica(modelo_, r)) return false;
    if (r.nome == "mvfs") atual_ = modelo_.getSolido(static_cast<Id>(r.args[0]));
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

void Modelador::novoBloco(double, double, double) {}  // TODO
void Modelador::novaEsfera(double, int, int) {}       // TODO
void Modelador::novoCilindro(double, double, int) {}  // TODO

bool Modelador::salvarOBJ(const std::string&) const { return false; }  // TODO
bool Modelador::lerOBJ(const std::string&) { return false; }           // TODO

bool Modelador::salvarOperadores(const std::string& caminho) const {
    return PersistenciaEuler::salvar(historico_, caminho);
}

bool Modelador::lerOperadores(const std::string& caminho) {
    HistoricoOperadores lido;
    if (!PersistenciaEuler::ler(lido, caminho)) return false;
    modelo_.limpa();
    historico_.clear();
    atual_ = nullptr;
    for (const auto& r : lido)
        if (!executa(r)) return false;
    return true;
}