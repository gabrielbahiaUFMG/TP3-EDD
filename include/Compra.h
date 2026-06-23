#ifndef COMPRA_H
#define COMPRA_H

#include "ListaPares.h"

// TAD Compra: armazena informacoes de uma compra valida
struct Compra {
    int id;
    int timestamp;
    int id_usuario;
    ListaPares produtos;  // lista de (id_produto, qtd), ordenada por id_produto

    Compra() : id(0), timestamp(0), id_usuario(0) {}
};

#endif
