#ifndef REPOSICAO_H
#define REPOSICAO_H

#include "ListaPares.h"

// TAD Reposicao: armazena informacoes de uma reposicao de estoque
struct Reposicao {
    int id;
    int timestamp;
    ListaPares produtos;  // lista de (id_produto, qtd), ordenada por id_produto

    Reposicao() : id(0), timestamp(0) {}
};

#endif
