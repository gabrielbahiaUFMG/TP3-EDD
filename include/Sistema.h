#ifndef SISTEMA_H
#define SISTEMA_H

#include "Usuario.h"
#include "Produto.h"
#include "Compra.h"
#include "Reposicao.h"
#include "IndiceInvertido.h"
#include "Vetor.h"
#include <string>

// ---------------------------------------------------------------
// Sistema MercadoDCC
// Gerencia usuarios, produtos, compras e reposicoes,
// mantendo indices invertidos para consultas por atributo.
// ---------------------------------------------------------------
class Sistema {
private:
    // Armazenamento principal (vetores dinamicos proprios)
    Vetor<Usuario*>    usuarios;
    Vetor<Produto*>    produtos;
    Vetor<Compra*>     compras;
    Vetor<Reposicao*>  reposicoes;

    // Indices invertidos por atributo textual
    IndiceInvertido idx_usuario_nome;
    IndiceInvertido idx_usuario_idade;
    IndiceInvertido idx_usuario_cidade;
    IndiceInvertido idx_usuario_estado;
    IndiceInvertido idx_usuario_nacionalidade;

    IndiceInvertido idx_produto_nome;
    IndiceInvertido idx_produto_categoria;
    IndiceInvertido idx_produto_marca;
    IndiceInvertido idx_produto_condicao;

    // Indices para compras
    IndiceInvertido idx_compra_timestamp;
    IndiceInvertido idx_compra_usuario;
    IndiceInvertido idx_compra_produto;

    // Indices para reposicoes
    IndiceInvertido idx_reposicao_timestamp;
    IndiceInvertido idx_reposicao_produto;

    // Historico agregado: para cada usuario, quais produtos comprou e qtd total
    // usuarios_compras[id_usuario] -> ListaPares (id_produto, qtd_total)
    Vetor<ListaPares*> usuarios_compras;

    // Historico agregado: para cada produto, quais usuarios compraram e qtd total
    // produtos_compradores[id_produto] -> ListaPares (id_usuario, qtd_total)
    Vetor<ListaPares*> produtos_compradores;

    // Auxiliares de consulta
    Vetor<int> consultarIndiceTexto(IndiceInvertido& idx, const std::string& valor);

    // Obtém conjunto de IDs de usuarios que correspondem ao atributo+valor
    Vetor<int> filtroUsuario(const std::string& atrib, const std::string& valor);
    Vetor<int> filtroProduto(const std::string& atrib, const std::string& valor);
    Vetor<int> filtroCompra(const std::string& atrib, const std::string& valor);
    Vetor<int> filtroReposicao(const std::string& atrib, const std::string& valor);

    // Impressao de produtos comprados por usuario
    void imprimirProdutosUsuario(int id_usuario);
    // Impressao de usuarios compradores de produto
    void imprimirUsuariosProduto(int id_produto);
    // Impressao dos produtos de uma compra
    void imprimirProdutosCompra(Compra* c);
    // Impressao dos produtos de uma reposicao
    void imprimirProdutosReposicao(Reposicao* r);

    // Converte int para string
    static std::string intParaStr(int v);

public:
    Sistema();
    ~Sistema();

    // Operacoes principais
    void cadastrarUsuario(const std::string& nome, int idade,
                          const std::string& cidade, const std::string& estado,
                          const std::string& nacionalidade);

    void cadastrarProduto(const std::string& nome, double preco, int qtd_inicial,
                          const std::string& categoria, const std::string& marca,
                          const std::string& condicao);

    void registrarReposicao(int timestamp, const Vetor<int>& ids, const Vetor<int>& qtds);

    void registrarCompra(int timestamp, int id_usuario,
                         const Vetor<int>& ids, const Vetor<int>& qtds);

    void consultarUsuarios(const Vetor<std::string>& atribs,
                           const Vetor<std::string>& valores);

    void consultarProdutos(const Vetor<std::string>& atribs,
                           const Vetor<std::string>& valores);

    void consultarCompras(const Vetor<std::string>& atribs,
                          const Vetor<std::string>& valores);

    void consultarReposicoes(const Vetor<std::string>& atribs,
                             const Vetor<std::string>& valores);
};

#endif
