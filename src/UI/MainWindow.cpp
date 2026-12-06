#include "UI/MainWindow.h"

#include <algorithm>
#include <cstdio>

#include "UI/ConstrutorCena.h"
#include "UI/UiFramework.h"
#include "Core/Analise.h"

namespace {

constexpr ImGuiDataType kDouble = ImGuiDataType_Double;
constexpr ImGuiDataType kInt = ImGuiDataType_S32;
constexpr float kLarguraPainel = 440.0f;  // pixels lógicos

std::string ids(const std::vector<Aresta*>& v) {
    std::string s;
    for (const Aresta* a : v) s += (s.empty() ? "" : ", ") + std::to_string(a->id);
    return s;
}

}  // namespace

MainWindow::MainWindow() : Window(1360, 800, "UFC MG - Modelador B-Rep") {}

// ------------------------------------------------------------------ UI

void MainWindow::desenha() {
    // Painel fixo à esquerda; a cena ocupa o restante da janela.
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(kLarguraPainel, ImGui::GetIO().DisplaySize.y));
    ImGui::Begin("Modelador B-Rep", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
    if (ImGui::CollapsingHeader("G - Geometria", ImGuiTreeNodeFlags_DefaultOpen)) painelGeometria();
    if (ImGui::CollapsingHeader("M - Modelo", ImGuiTreeNodeFlags_DefaultOpen)) painelModelo();
    if (ImGui::CollapsingHeader("D - Desenho", ImGuiTreeNodeFlags_DefaultOpen)) painelDesenho();
    ImGui::End();

    entradaPicking();
    entradaCamera();
}

void MainWindow::painelGeometria() {
    ImGui::Checkbox("Acumular (nao limpar o modelo ao gerar)", &acumular_);
    auto prepara = [&] {
        if (!acumular_) modelador_.limpar();
    };
    auto resultado = [&](bool ok, const char* nome) {
        status_ = ok ? std::string(nome) + " gerado" : std::string("falha ao gerar ") + nome;
        if (ok) enquadrarPendente_ = true;
    };

    if (ImGui::TreeNode("Bloco")) {
        ImGui::InputScalarN("largura, altura, profundidade", kDouble, &geo_.bloco.largura, 3);
        if (ImGui::Button("Gerar bloco")) {
            prepara();
            resultado(modelador_.novoBloco(geo_.bloco.largura, geo_.bloco.altura, geo_.bloco.profundidade), "bloco");
        }
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("Cilindro")) {
        ImGui::InputDouble("raio", &geo_.cilindro.raio);
        ImGui::InputDouble("altura", &geo_.cilindro.altura);
        ImGui::InputInt("divisoes", &geo_.cilindro.divisoes);
        if (ImGui::Button("Gerar cilindro")) {
            prepara();
            resultado(modelador_.novoCilindro(geo_.cilindro.raio, geo_.cilindro.altura, geo_.cilindro.divisoes),
                      "cilindro");
        }
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("Esfera")) {
        ImGui::InputDouble("raio", &geo_.esfera.raio);
        ImGui::InputInt("meridianos", &geo_.esfera.meridianos);
        ImGui::InputInt("paralelos", &geo_.esfera.paralelos);
        if (ImGui::Button("Gerar esfera")) {
            prepara();
            resultado(modelador_.novaEsfera(geo_.esfera.raio, geo_.esfera.meridianos, geo_.esfera.paralelos), "esfera");
        }
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("Curva de Bezier")) {
        ImGui::InputInt("subdivisoes (N)", &geo_.curva.subdivisoes);
        geo_.curva.subdivisoes = std::clamp(geo_.curva.subdivisoes, 1, 500);
        ImGui::Text("grau %d (%zu pontos)", int(geo_.curva.controle.size()) - 1, geo_.curva.controle.size());
        for (size_t i = 0; i < geo_.curva.controle.size(); ++i) {
            ImGui::PushID(int(i));
            ImGui::InputScalarN(("P" + std::to_string(i)).c_str(), kDouble, &geo_.curva.controle[i].x, 3);
            ImGui::PopID();
        }
        if (ImGui::Button("+ ponto")) {
            Vetor3D u = geo_.curva.controle.empty() ? Vetor3D{} : geo_.curva.controle.back();
            geo_.curva.controle.push_back({u.x + 1, u.y, u.z});
        }
        ImGui::SameLine();
        if (ImGui::Button("- ponto") && geo_.curva.controle.size() > 2) geo_.curva.controle.pop_back();
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("Superficie de Bezier")) {
        auto& s = geo_.superficie;
        ImGui::InputInt("resolucao Nu", &s.resolucaoU);
        ImGui::InputInt("resolucao Nv", &s.resolucaoV);
        s.resolucaoU = std::clamp(s.resolucaoU, 1, 100);
        s.resolucaoV = std::clamp(s.resolucaoV, 1, 100);
        static int dim[2] = {4, 4};
        ImGui::InputInt2("pontos de controle (nu, nv)", dim);
        dim[0] = std::clamp(dim[0], 2, 8);
        dim[1] = std::clamp(dim[1], 2, 8);
        if (ImGui::Button("Redefinir grade")) geo_.redefineSuperficie(dim[0], dim[1]);
        if (ImGui::TreeNode("Pontos de controle")) {
            for (int i = 0; i < s.nu; ++i)
                for (int j = 0; j < s.nv; ++j) {
                    ImGui::PushID(i * 100 + j);
                    ImGui::InputScalarN(("P" + std::to_string(i) + "," + std::to_string(j)).c_str(), kDouble,
                                        &s.controle[size_t(i) * s.nv + j].x, 3);
                    ImGui::PopID();
                }
            ImGui::TreePop();
        }
        if (ImGui::Button("Converter em casca B-Rep")) {
            prepara();
            resultado(modelador_.novaSuperficieBezier(s, s.resolucaoU, s.resolucaoV), "casca B-Rep");
        }
        ImGui::TreePop();
    }
}
#include <iostream>
void MainWindow::painelModelo() {
    Solido* ativo = modelador_.solidoAtual();

    // --- Análise
    Contagem c = modelador_.contagem();
    ImGui::SeparatorText("Analise");
    ImGui::Text("V = %d   E = %d   F = %d   V-E+F = %d", c.v, c.e, c.f, c.euler());
    ImGui::Text("Area de superficie: %.6f", modelador_.areaSuperficie());
    ImGui::Text("Operadores de Euler no historico: %zu", modelador_.historico().size());

    // --- Adjacência
    ImGui::SeparatorText("Adjacencia (Cor 1 = entidade, Cor 2 = resultado)");
    int op = static_cast<int>(op_);
    bool mudou = ImGui::RadioButton("EV", &op, 0);
    ImGui::SameLine();
    mudou |= ImGui::RadioButton("EE", &op, 1);
    ImGui::SameLine();
    mudou |= ImGui::RadioButton("FE", &op, 2);
    if (mudou) {
        op_ = static_cast<OperadorAdj>(op);
        indice_ = 0;
    }
    if (ativo) {
        const bool face = op_ == OperadorAdj::FE;
        const int total = face ? int(facesOrdenadas(*ativo).size()) : int(arestasOrdenadas(*ativo).size());
        indice_ = std::clamp(indice_, 0, std::max(total - 1, 0));
        ImGui::Text(face ? "Face (indice 0..%d)" : "Aresta (indice 0..%d)", total - 1);
        if (ImGui::Button("<")) indice_ = std::max(indice_ - 1, 0);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(120);
        ImGui::InputInt("##indice", &indice_);
        ImGui::SameLine();
        if (ImGui::Button(">")) indice_ = std::min(indice_ + 1, std::max(total - 1, 0));
        indice_ = std::clamp(indice_, 0, std::max(total - 1, 0));

        ResultadoAdjacencia r = consultaAdjacencia(*ativo, op_, indice_);
        if (r.valido) {
            if (op_ == OperadorAdj::EV) {
                ImGui::Text("EV(aresta %d): %zu vertices", r.aresta->id, r.vertices.size());
                for (const Vertice* v : r.vertices)
                    ImGui::BulletText("v%d (%.3f, %.3f, %.3f)", v->id, v->coord.x, v->coord.y, v->coord.z);
            } else if (op_ == OperadorAdj::EE) {
                ImGui::Text("EE(aresta %d): %zu arestas", r.aresta->id, r.arestas.size());
                ImGui::TextWrapped("ids: %s", ids(r.arestas).c_str());
            } else {
                ImGui::Text("FE(face %d): %zu arestas%s", r.face->id, r.arestas.size(), r.face->verso ? " (verso)" : "");
                ImGui::TextWrapped("ids: %s", ids(r.arestas).c_str());
            }
        }
    } else {
        ImGui::TextDisabled("Sem solido ativo.");
    }

    // --- Transformações
    ImGui::SeparatorText("Transformacoes (solido ativo)");
    auto& t = geo_.transformacao;
    int pivo = t.pivo == Geometricos::Pivo::Centroide ? 1 : 0;
    const char* pivos[] = {"Origem", "Centroide"};
    if (ImGui::Combo("pivo", &pivo, pivos, 2)) t.pivo = pivo ? Geometricos::Pivo::Centroide : Geometricos::Pivo::Origem;
    ImGui::InputScalarN("translacao", kDouble, t.translacao, 3);
    if (ImGui::Button("Transladar")) modelador_.translada(t.translacao[0], t.translacao[1], t.translacao[2]);
    ImGui::InputDouble("angulo (graus)", &t.rotacaoAngulo);
    ImGui::InputScalarN("eixo", kDouble, t.rotacaoEixo, 3);
    if (ImGui::Button("Rotacionar"))
        modelador_.rotaciona(t.rotacaoAngulo, {t.rotacaoEixo[0], t.rotacaoEixo[1], t.rotacaoEixo[2]}, t.pivo);
    ImGui::InputScalarN("escala", kDouble, t.escala, 3);
    if (ImGui::Button("Escalar")) modelador_.escala(t.escala[0], t.escala[1], t.escala[2], t.pivo);

    // --- Extrusão de Face (aresta e vértice comentados)
    ImGui::SeparatorText("Extrusao");
    auto& ex = geo_.extrusao;
    ImGui::InputScalarN("direcao", kDouble, ex.direcao, 3);
    // const char* lados[] = {"Auto (prefere verso)", "Face de he1", "Face de he2"};
    // ImGui::Combo("lado (aresta)", &ex.lado, lados, 3);
    ImGui::Checkbox("face: ao longo da normal", &ex.pelaNormal);
    if (ex.pelaNormal) ImGui::InputDouble("distancia (face)", &ex.distancia);

    const bool selFace = op_ == OperadorAdj::FE;
    ImGui::BeginDisabled(!ativo);

    // ImGui::BeginDisabled(selFace);
    // if (ImGui::Button("Extrudar aresta")) {
    //     if (modelador_.extrudeAresta(indice_, ex.direcao[0], ex.direcao[1], ex.direcao[2], ex.lado)) {
    //         indice_ = static_cast<int>(arestasOrdenadas(*ativo).size()) - 1;
    //         status_ = "aresta extrudada";
    //     } else {
    //         status_ = "extrusao de aresta falhou (veja o console)";
    //     }
    // }
    // ImGui::EndDisabled();
    // ImGui::SameLine();

    ImGui::BeginDisabled(!selFace);
    if (ImGui::Button("Extrudar face")) {
        Vetor3D d{ex.direcao[0], ex.direcao[1], ex.direcao[2]};
        const auto fs = facesOrdenadas(*ativo);
        if (ex.pelaNormal && indice_ >= 0 && indice_ < static_cast<int>(fs.size())) {
            const Vetor3D n = Analise::normalFace(*fs[indice_]);
            d = {n.x * ex.distancia, n.y * ex.distancia, n.z * ex.distancia};
        }
        // A face mantém o id (e o índice), então continua selecionada: extrusões encadeadas.
        status_ = modelador_.extrudeFace(indice_, d.x, d.y, d.z) ? "face extrudada"
                                                                  : "extrusao de face falhou (veja o console)";
    }
    ImGui::EndDisabled();

    // ImGui::InputInt("id do vertice", &ex.verticeId);
    // if (!selFace && ativo) {
    //     ResultadoAdjacencia ev = consultaAdjacencia(*ativo, OperadorAdj::EV, indice_);
    //     if (ev.valido && ev.vertices.size() == 2) {
    //         if (ImGui::Button("v = inicio da aresta")) ex.verticeId = ev.vertices[0]->id;
    //         ImGui::SameLine();
    //         if (ImGui::Button("v = fim da aresta")) ex.verticeId = ev.vertices[1]->id;
    //     }
    // }

    // if (ImGui::Button("Extrudar vertice")) {
    //     if (modelador_.extrudeVertice(ex.verticeId, ex.direcao[0], ex.direcao[1], ex.direcao[2])) {
    //         if (op_ == OperadorAdj::FE) op_ = OperadorAdj::EV;
    //         indice_ = static_cast<int>(arestasOrdenadas(*ativo).size()) - 1;  // a haste nova
    //         status_ = "vertice extrudado";
    //     } else {
    //         status_ = "extrusao de vertice falhou (veja o console)";
    //     }
    // }

    ImGui::EndDisabled();
    // if (selFace) ImGui::TextDisabled("Aresta: selecione EV/EE. Face: modo FE.");

    // --- Operadores de Euler
    ImGui::SeparatorText("Operadores de Euler");
    if (ImGui::TreeNode("MVFS")) {
        ImGui::InputScalarN("s, f, v", kInt, euler_.mvfs, 3);
        ImGui::InputScalarN("x, y, z", kDouble, euler_.mvfsXYZ, 3);
        if (ImGui::Button("Executar MVFS")) {
            if (modelador_.modelo().getSolido(euler_.mvfs[0])) status_ = "MVFS: ja existe solido com esse id";
            else {
                bool ok = modelador_.mvfs(euler_.mvfs[0], euler_.mvfs[1], euler_.mvfs[2], euler_.mvfsXYZ[0],
                                          euler_.mvfsXYZ[1], euler_.mvfsXYZ[2]);
                status_ = ok ? "MVFS executado" : "MVFS falhou";
                if (ok) enquadrarPendente_ = true;
            }
        }
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("MEV")) {
        ImGui::InputScalarN("s, f1, f2, v1, v2, v3, v4", kInt, euler_.mev, 7);
        ImGui::InputScalarN("x, y, z (novo vertice)", kDouble, euler_.mevXYZ, 3);
        if (ImGui::Button("Executar MEV")) {
            auto& e = euler_.mev;
            status_ = modelador_.mev(e[0], e[1], e[2], e[3], e[4], e[5], e[6], euler_.mevXYZ[0], euler_.mevXYZ[1],
                                     euler_.mevXYZ[2])
                          ? "MEV executado"
                          : "MEV falhou (veja o console)";
        }
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("MEF")) {
        ImGui::InputScalarN("s, f1, f2, v1, v2, v3, v4, f", kInt, euler_.mef, 8);
        if (ImGui::Button("Executar MEF")) {
            auto& e = euler_.mef;
            status_ = modelador_.mef(e[0], e[1], e[2], e[3], e[4], e[5], e[6], e[7]) ? "MEF executado"
                                                                                       : "MEF falhou (veja o console)";
        }
        ImGui::TreePop();
    }
    if (ativo && ImGui::TreeNode("Faces e vertices (ids)")) {
        ImGui::BeginChild("faces", ImVec2(0, 140), ImGuiChildFlags_Borders);
        int n = 0;
        for (const Face* f : facesOrdenadas(*ativo)) {
            if (++n > 300) break;
            std::string linha = "f" + std::to_string(f->id) + ":";
            if (f->cicloExterno && f->cicloExterno->semiAresta) {
                const SemiAresta* ini = f->cicloExterno->semiAresta;
                const SemiAresta* h = ini;
                do linha += " v" + std::to_string(h->vertice->id);
                while ((h = h->prox) != ini);
            }
            ImGui::TextUnformatted(linha.c_str());
        }
        ImGui::EndChild();
        ImGui::TreePop();
    }

    // --- Entrada/saída
    ImGui::SeparatorText("Arquivos");
    ImGui::InputText("##obj", &caminhoObj_);
    ImGui::SameLine();
    if (ImGui::Button("Salvar .obj")) status_ = modelador_.salvarOBJ(caminhoObj_) ? "OBJ salvo" : "falha ao salvar OBJ";
    ImGui::SameLine();
    if (ImGui::Button("Ler .obj")) {
        bool ok = modelador_.lerOBJ(caminhoObj_);
        status_ = ok ? "OBJ lido" : "falha ao ler OBJ (malha fechada necessaria)";
        if (ok) enquadrarPendente_ = true;
    }
    ImGui::InputText("##ops", &caminhoOps_);
    ImGui::SameLine();
    if (ImGui::Button("Salvar ops"))
        status_ = modelador_.salvarOperadores(caminhoOps_) ? "operadores salvos" : "falha ao salvar operadores";
    ImGui::SameLine();
    if (ImGui::Button("Ler ops")) {
        bool ok = modelador_.lerOperadores(caminhoOps_);
        status_ = ok ? "operadores lidos e reexecutados" : "falha ao ler operadores";
        if (ok) enquadrarPendente_ = true;
    }
    if (ImGui::Button("Limpar modelo")) {
        modelador_.limpar();
        status_ = "modelo limpo";
    }
    if (!status_.empty()) ImGui::TextColored(ImVec4(0.6f, 0.9f, 0.6f, 1.0f), "%s", status_.c_str());
}

void MainWindow::painelDesenho() {
    ImGui::Checkbox("Grade", &des_.grade);
    ImGui::SameLine();
    ImGui::Checkbox("Solidos", &des_.solidos);
    ImGui::SameLine();
    ImGui::Checkbox("Bezier", &des_.bezier);
    ImGui::SameLine();
    ImGui::Checkbox("Poligono/grade de controle", &des_.poligonoControle);
    ImGui::ColorEdit3("cor base", &des_.corBase.r);
    ImGui::ColorEdit3("Cor 1 (entidade)", &des_.cor1.r);
    ImGui::ColorEdit3("Cor 2 (adjacencia)", &des_.cor2.r);
    ImGui::SliderFloat("espessura base", &des_.espBase, 1.0f, 4.0f);
    ImGui::SliderFloat("espessura destaque", &des_.espAdjacencia, 1.0f, 8.0f);
    des_.espSelecao = des_.espAdjacencia + 1.0f;
    ImGui::SliderFloat("tamanho dos pontos", &des_.tamanhoPonto, 4.0f, 20.0f);
    if (ImGui::Button("Enquadrar camera")) enquadrarPendente_ = true;
    ImGui::TextDisabled("Esq: orbitar | Dir/Meio: pan | Roda: zoom");
}

void MainWindow::entradaCamera() {
    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureMouse) return;
    if (io.MouseDown[0]) camera_.orbita(io.MouseDelta.x, io.MouseDelta.y);
    if (io.MouseDown[1] || io.MouseDown[2]) camera_.pan(io.MouseDelta.x, io.MouseDelta.y);
    if (io.MouseWheel != 0.0f) camera_.zoom(io.MouseWheel);
}

void MainWindow::entradaPicking() {
    ImGuiIO& io = ImGui::GetIO();

    // Delete (ou Backspace) exclui o sólido selecionado, desde que não se esteja digitando num campo.
    if ((ImGui::IsKeyPressed(ImGuiKey_Delete, false) || ImGui::IsKeyPressed(ImGuiKey_Backspace, false)) &&
        !io.WantTextInput) {
        if (const Solido* s = modelador_.solidoAtual()) {
            const Id id = s->id;
            if (modelador_.excluiSolidoAtual()) {
                indice_ = 0;  // o índice antigo pertencia ao sólido removido
                status_ = "solido " + std::to_string(id) + " excluido";
            }
        }
    }

    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        cliqueIni_ = io.MousePos;
        cliqueValido_ = !io.WantCaptureMouse;
    }
    if (!cliqueValido_ || !ImGui::IsMouseReleased(ImGuiMouseButton_Left)) return;
    cliqueValido_ = false;

    // Se o mouse andou, foi orbitar a câmera, não clicar.
    const float dx = io.MousePos.x - cliqueIni_.x, dy = io.MousePos.y - cliqueIni_.y;
    if (dx * dx + dy * dy > 16.0f) return;

    Solido* primeiro = modelador_.modelo().primeiroSolido();
    if (!primeiro || !des_.solidos) return;

    const float x0 = std::min(kLarguraPainel, io.DisplaySize.x * 0.5f);
    const Picking::Viewport vp{x0, 0.0f, io.DisplaySize.x - x0, io.DisplaySize.y};

    // Procura em todos os sólidos; o sólido da aresta clicada passa a ser o ativo.
    const Picking::Alvo alvo = Picking::alvo(primeiro, camera_, vp, io.MousePos.x, io.MousePos.y);
    if (!alvo.solido || !modelador_.selecionaSolido(alvo.solido)) return;

    if (op_ == OperadorAdj::FE) op_ = OperadorAdj::EV;  // FE seleciona face; picking seleciona aresta
    indice_ = alvo.aresta;
    status_ = "solido " + std::to_string(alvo.solido->id) + ", aresta " +
              std::to_string(arestasOrdenadas(*alvo.solido)[alvo.aresta]->id) +
              " selecionada (Delete exclui o solido)";
}

// ------------------------------------------------------------- Desenho

Cena MainWindow::montaCena() const {
    Cena cena;
    if (des_.grade) ConstrutorCena::grade(cena, 5, 1.0f, des_.corGrade);
    if (des_.solidos) ConstrutorCena::todosSolidos(cena, modelador_.modelo(), des_.corBase, des_.espBase);
    if (des_.bezier) {
        ConstrutorCena::curva(cena, geo_.curva, des_.corBezier, des_.corControle, des_.poligonoControle, des_.espBase);
        ConstrutorCena::superficie(cena, geo_.superficie, des_.corBezier, des_.corControle, des_.poligonoControle,
                                   des_.espBase);
    }
    if (des_.solidos && modelador_.solidoAtual())
        ConstrutorCena::destaque(cena, consultaAdjacencia(*modelador_.solidoAtual(), op_, indice_), des_.cor1,
                                 des_.cor2, des_.espSelecao, des_.espAdjacencia, des_.tamanhoPonto);
    return cena;
}

void MainWindow::enquadra() {
    // Enquadra só o conteúdo (sem a grade).
    Cena conteudo;
    ConstrutorCena::todosSolidos(conteudo, modelador_.modelo(), des_.corBase, 1.0f);
    if (des_.bezier) {
        ConstrutorCena::curva(conteudo, geo_.curva, des_.corBezier, des_.corControle, false, 1.0f);
        ConstrutorCena::superficie(conteudo, geo_.superficie, des_.corBezier, des_.corControle, false, 1.0f);
    }
    Vetor3D min, max;
    if (conteudo.limites(min, max)) camera_.enquadra(min, max);
}

void MainWindow::desenhaCena(int largura, int altura) {
    if (enquadrarPendente_) {
        enquadra();
        enquadrarPendente_ = false;
    }
    // Região da cena: à direita do painel (convertendo pixels lógicos em pixels do framebuffer).
    int x0 = static_cast<int>(kLarguraPainel * ImGui::GetIO().DisplayFramebufferScale.x);
    x0 = std::min(x0, largura / 2);
    renderizador_.desenha(montaCena(), camera_, x0, 0, largura - x0, altura);
}