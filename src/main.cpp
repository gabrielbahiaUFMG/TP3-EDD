#include "Sistema.h"
#include "Vetor.h"
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    Sistema sistema;
    std::string linha;

    while (std::getline(std::cin, linha)) {
        if (linha.empty()) continue;

        std::istringstream ss(linha);
        std::string cmd;
        ss >> cmd;

        // ----------------------------------------------------------------
        // U <nome> <idade> <cidade> <estado> <nacionalidade>
        // ----------------------------------------------------------------
        if (cmd == "U") {
            std::string nome, cidade, estado, nacionalidade;
            int idade;
            ss >> nome >> idade >> cidade >> estado >> nacionalidade;
            sistema.cadastrarUsuario(nome, idade, cidade, estado, nacionalidade);

        // ----------------------------------------------------------------
        // P <nome> <preco> <qtd_inicial> <categoria> <marca> <condicao>
        // ----------------------------------------------------------------
        } else if (cmd == "P") {
            std::string nome, categoria, marca, condicao;
            double preco;
            int qtd_inicial;
            ss >> nome >> preco >> qtd_inicial >> categoria >> marca >> condicao;
            sistema.cadastrarProduto(nome, preco, qtd_inicial, categoria, marca, condicao);

        // ----------------------------------------------------------------
        // R <timestamp> <id_prod_1> <qtd_1> ... <id_prod_k> <qtd_k>
        // ----------------------------------------------------------------
        } else if (cmd == "R") {
            int timestamp;
            ss >> timestamp;

            Vetor<int> ids, qtds;
            int id_prod, qtd;
            while (ss >> id_prod >> qtd) {
                ids.push_back(id_prod);
                qtds.push_back(qtd);
            }
            sistema.registrarReposicao(timestamp, ids, qtds);

        // ----------------------------------------------------------------
        // C <timestamp> <id_usuario> <id_prod_1> <qtd_1> ... <id_prod_k> <qtd_k>
        // ----------------------------------------------------------------
        } else if (cmd == "C") {
            int timestamp, id_usuario;
            ss >> timestamp >> id_usuario;

            Vetor<int> ids, qtds;
            int id_prod, qtd;
            while (ss >> id_prod >> qtd) {
                ids.push_back(id_prod);
                qtds.push_back(qtd);
            }
            sistema.registrarCompra(timestamp, id_usuario, ids, qtds);

        // ----------------------------------------------------------------
        // LU <atrib_1> <val_1> ... <atrib_k> <val_k>
        // ----------------------------------------------------------------
        } else if (cmd == "LU") {
            Vetor<std::string> atribs, valores;
            std::string a, v;
            while (ss >> a >> v) {
                atribs.push_back(a);
                valores.push_back(v);
            }
            sistema.consultarUsuarios(atribs, valores);

        // ----------------------------------------------------------------
        // LP <atrib_1> <val_1> ... <atrib_k> <val_k>
        // ----------------------------------------------------------------
        } else if (cmd == "LP") {
            Vetor<std::string> atribs, valores;
            std::string a, v;
            while (ss >> a >> v) {
                atribs.push_back(a);
                valores.push_back(v);
            }
            sistema.consultarProdutos(atribs, valores);

        // ----------------------------------------------------------------
        // LC <atrib_1> <val_1> ... <atrib_k> <val_k>
        // ----------------------------------------------------------------
        } else if (cmd == "LC") {
            Vetor<std::string> atribs, valores;
            std::string a, v;
            while (ss >> a >> v) {
                atribs.push_back(a);
                valores.push_back(v);
            }
            sistema.consultarCompras(atribs, valores);

        // ----------------------------------------------------------------
        // LR <atrib_1> <val_1> ... <atrib_k> <val_k>
        // ----------------------------------------------------------------
        } else if (cmd == "LR") {
            Vetor<std::string> atribs, valores;
            std::string a, v;
            while (ss >> a >> v) {
                atribs.push_back(a);
                valores.push_back(v);
            }
            sistema.consultarReposicoes(atribs, valores);
        }
    }

    return 0;
}
