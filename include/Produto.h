#ifndef PRODUTO_H
#define PRODUTO_H

#include <string>

// TAD Produto: armazena informacoes de um produto cadastrado
struct Produto {
    int id;
    std::string nome;
    double preco;
    int qtd;        // quantidade atual em estoque
    std::string categoria;
    std::string marca;
    std::string condicao;
};

#endif
