#ifndef USUARIO_H
#define USUARIO_H

#include <string>

// TAD Usuario: armazena informacoes de um usuario cadastrado
struct Usuario {
    int id;
    std::string nome;
    int idade;
    std::string cidade;
    std::string estado;
    std::string nacionalidade;
};

#endif
