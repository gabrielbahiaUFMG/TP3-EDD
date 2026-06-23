#include "Sistema.h"
#include <iostream>
#include <iomanip>
#include <sstream>

// ---------------------------------------------------------------
// Converte inteiro para string (sem usar std::to_string do C++11
// para maior compatibilidade, mas pode ser usado se necessario)
// ---------------------------------------------------------------
std::string Sistema::intParaStr(int v) {
    std::ostringstream oss;
    oss << v;
    return oss.str();
}

// ---------------------------------------------------------------
// Construtor e Destrutor
// ---------------------------------------------------------------
Sistema::Sistema() {}

Sistema::~Sistema() {
    for (int i = 0; i < usuarios.tamanho(); i++) delete usuarios[i];
    for (int i = 0; i < produtos.tamanho(); i++) delete produtos[i];
    for (int i = 0; i < compras.tamanho(); i++) delete compras[i];
    for (int i = 0; i < reposicoes.tamanho(); i++) delete reposicoes[i];
    for (int i = 0; i < usuarios_compras.tamanho(); i++) delete usuarios_compras[i];
    for (int i = 0; i < produtos_compradores.tamanho(); i++) delete produtos_compradores[i];
}

// ---------------------------------------------------------------
// U: Cadastrar usuario
// ---------------------------------------------------------------
void Sistema::cadastrarUsuario(const std::string& nome, int idade,
                                const std::string& cidade, const std::string& estado,
                                const std::string& nacionalidade) {
    int id = usuarios.tamanho();
    Usuario* u = new Usuario();
    u->id = id;
    u->nome = nome;
    u->idade = idade;
    u->cidade = cidade;
    u->estado = estado;
    u->nacionalidade = nacionalidade;
    usuarios.push_back(u);

    // Historico de compras desse usuario (inicialmente vazio)
    usuarios_compras.push_back(new ListaPares());

    // Indices invertidos
    idx_usuario_nome.inserir(nome, id);
    idx_usuario_idade.inserir(intParaStr(idade), id);
    idx_usuario_cidade.inserir(cidade, id);
    idx_usuario_estado.inserir(estado, id);
    idx_usuario_nacionalidade.inserir(nacionalidade, id);

    std::cout << "U " << id << "\n";
}

// ---------------------------------------------------------------
// P: Cadastrar produto
// ---------------------------------------------------------------
void Sistema::cadastrarProduto(const std::string& nome, double preco, int qtd_inicial,
                                const std::string& categoria, const std::string& marca,
                                const std::string& condicao) {
    int id = produtos.tamanho();
    Produto* p = new Produto();
    p->id = id;
    p->nome = nome;
    p->preco = preco;
    p->qtd = qtd_inicial;
    p->categoria = categoria;
    p->marca = marca;
    p->condicao = condicao;
    produtos.push_back(p);

    // Historico de compradores desse produto (inicialmente vazio)
    produtos_compradores.push_back(new ListaPares());

    // Indices invertidos
    idx_produto_nome.inserir(nome, id);
    idx_produto_categoria.inserir(categoria, id);
    idx_produto_marca.inserir(marca, id);
    idx_produto_condicao.inserir(condicao, id);

    std::cout << "P " << id << "\n";
}

// ---------------------------------------------------------------
// R: Registrar reposicao
// ---------------------------------------------------------------
void Sistema::registrarReposicao(int timestamp,
                                  const Vetor<int>& ids, const Vetor<int>& qtds) {
    int id = reposicoes.tamanho();
    Reposicao* r = new Reposicao();
    r->id = id;
    r->timestamp = timestamp;

    for (int i = 0; i < ids.tamanho(); i++) {
        int id_prod = ids[i];
        int qtd = qtds[i];

        // Atualiza estoque
        produtos[id_prod]->qtd += qtd;

        // Armazena na reposicao (ja inserindo ordenado)
        r->produtos.inserir(id_prod, qtd);

        // Atualiza indices
        idx_reposicao_produto.inserir(intParaStr(id_prod), id);
    }

    idx_reposicao_timestamp.inserir(intParaStr(timestamp), id);
    reposicoes.push_back(r);

    std::cout << "R " << id << "\n";
}

// ---------------------------------------------------------------
// C: Registrar compra
// ---------------------------------------------------------------
void Sistema::registrarCompra(int timestamp, int id_usuario,
                               const Vetor<int>& ids, const Vetor<int>& qtds) {
    // Valida estoque para todos os produtos
    for (int i = 0; i < ids.tamanho(); i++) {
        int id_prod = ids[i];
        int qtd = qtds[i];
        if (produtos[id_prod]->qtd < qtd) {
            std::cout << "C INV\n";
            return;
        }
    }

    // Compra valida: cria entidade, decrementa estoque e atualiza indices
    int id = compras.tamanho();
    Compra* c = new Compra();
    c->id = id;
    c->timestamp = timestamp;
    c->id_usuario = id_usuario;

    for (int i = 0; i < ids.tamanho(); i++) {
        int id_prod = ids[i];
        int qtd = qtds[i];

        // Decrementa estoque
        produtos[id_prod]->qtd -= qtd;

        // Armazena na compra
        c->produtos.inserir(id_prod, qtd);

        // Atualiza historico agregado por produto
        produtos_compradores[id_prod]->somarOuInserir(id_usuario, qtd);

        // Atualiza historico agregado por usuario
        usuarios_compras[id_usuario]->somarOuInserir(id_prod, qtd);

        // Indice compra -> produto
        idx_compra_produto.inserir(intParaStr(id_prod), id);
    }

    idx_compra_timestamp.inserir(intParaStr(timestamp), id);
    idx_compra_usuario.inserir(intParaStr(id_usuario), id);
    compras.push_back(c);

    std::cout << "C " << id << "\n";
}

// ---------------------------------------------------------------
// Auxiliar: obter vetor de IDs de usuario para um filtro
// ---------------------------------------------------------------
Vetor<int> Sistema::filtroUsuario(const std::string& atrib, const std::string& valor) {
    const ListaInt* lista = 0;

    if (atrib == "id") {
        // Busca direta pelo id
        Vetor<int> res;
        int id = 0;
        std::istringstream ss(valor);
        ss >> id;
        if (id >= 0 && id < usuarios.tamanho()) res.push_back(id);
        return res;
    } else if (atrib == "nome") {
        lista = idx_usuario_nome.obterLista(valor);
    } else if (atrib == "idade") {
        lista = idx_usuario_idade.obterLista(valor);
    } else if (atrib == "cidade") {
        lista = idx_usuario_cidade.obterLista(valor);
    } else if (atrib == "estado") {
        lista = idx_usuario_estado.obterLista(valor);
    } else if (atrib == "nacionalidade") {
        lista = idx_usuario_nacionalidade.obterLista(valor);
    }

    return listaParaVetor(lista);
}

// ---------------------------------------------------------------
// Auxiliar: obter vetor de IDs de produto para um filtro
// ---------------------------------------------------------------
Vetor<int> Sistema::filtroProduto(const std::string& atrib, const std::string& valor) {
    const ListaInt* lista = 0;

    if (atrib == "id") {
        Vetor<int> res;
        int id = 0;
        std::istringstream ss(valor);
        ss >> id;
        if (id >= 0 && id < produtos.tamanho()) res.push_back(id);
        return res;
    } else if (atrib == "nome") {
        lista = idx_produto_nome.obterLista(valor);
    } else if (atrib == "categoria") {
        lista = idx_produto_categoria.obterLista(valor);
    } else if (atrib == "marca") {
        lista = idx_produto_marca.obterLista(valor);
    } else if (atrib == "condicao") {
        lista = idx_produto_condicao.obterLista(valor);
    }

    return listaParaVetor(lista);
}

// ---------------------------------------------------------------
// Auxiliar: obter vetor de IDs de compra para um filtro
// ---------------------------------------------------------------
Vetor<int> Sistema::filtroCompra(const std::string& atrib, const std::string& valor) {
    const ListaInt* lista = 0;

    if (atrib == "id") {
        Vetor<int> res;
        int id = 0;
        std::istringstream ss(valor);
        ss >> id;
        if (id >= 0 && id < compras.tamanho()) res.push_back(id);
        return res;
    } else if (atrib == "timestamp") {
        lista = idx_compra_timestamp.obterLista(valor);
    } else if (atrib == "id_usuario") {
        lista = idx_compra_usuario.obterLista(valor);
    } else if (atrib == "id_produto") {
        lista = idx_compra_produto.obterLista(valor);
    }

    return listaParaVetor(lista);
}

// ---------------------------------------------------------------
// Auxiliar: obter vetor de IDs de reposicao para um filtro
// ---------------------------------------------------------------
Vetor<int> Sistema::filtroReposicao(const std::string& atrib, const std::string& valor) {
    const ListaInt* lista = 0;

    if (atrib == "id") {
        Vetor<int> res;
        int id = 0;
        std::istringstream ss(valor);
        ss >> id;
        if (id >= 0 && id < reposicoes.tamanho()) res.push_back(id);
        return res;
    } else if (atrib == "timestamp") {
        lista = idx_reposicao_timestamp.obterLista(valor);
    } else if (atrib == "id_produto") {
        lista = idx_reposicao_produto.obterLista(valor);
    }

    return listaParaVetor(lista);
}

// ---------------------------------------------------------------
// Imprime segunda linha da LU: produtos comprados pelo usuario
// ---------------------------------------------------------------
void Sistema::imprimirProdutosUsuario(int id_usuario) {
    ListaPares* hist = usuarios_compras[id_usuario];
    if (!hist || hist->vazia()) return;

    NoPar* atual = hist->cabeca;
    int cnt = 1;
    while (atual) {
        std::cout << "produto_" << cnt << " " << atual->id << " " << atual->qtd;
        if (atual->prox) std::cout << " ";
        atual = atual->prox;
        cnt++;
    }
    std::cout << "\n";
}

// ---------------------------------------------------------------
// Imprime segunda linha da LP: usuarios que compraram o produto
// ---------------------------------------------------------------
void Sistema::imprimirUsuariosProduto(int id_produto) {
    ListaPares* hist = produtos_compradores[id_produto];
    if (!hist || hist->vazia()) return;

    NoPar* atual = hist->cabeca;
    int cnt = 1;
    while (atual) {
        std::cout << "usuario_" << cnt << " " << atual->id << " " << atual->qtd;
        if (atual->prox) std::cout << " ";
        atual = atual->prox;
        cnt++;
    }
    std::cout << "\n";
}

// ---------------------------------------------------------------
// Imprime segunda linha de LC: produtos da compra
// ---------------------------------------------------------------
void Sistema::imprimirProdutosCompra(Compra* c) {
    NoPar* atual = c->produtos.cabeca;
    int cnt = 1;
    while (atual) {
        std::cout << "produto_" << cnt << " " << atual->id << " " << atual->qtd;
        if (atual->prox) std::cout << " ";
        atual = atual->prox;
        cnt++;
    }
    std::cout << "\n";
}

// ---------------------------------------------------------------
// Imprime segunda linha de LR: produtos da reposicao
// ---------------------------------------------------------------
void Sistema::imprimirProdutosReposicao(Reposicao* r) {
    NoPar* atual = r->produtos.cabeca;
    int cnt = 1;
    while (atual) {
        std::cout << "produto_" << cnt << " " << atual->id << " " << atual->qtd;
        if (atual->prox) std::cout << " ";
        atual = atual->prox;
        cnt++;
    }
    std::cout << "\n";
}

// ---------------------------------------------------------------
// LU: Consultar usuarios por multiplos atributos
// ---------------------------------------------------------------
void Sistema::consultarUsuarios(const Vetor<std::string>& atribs,
                                  const Vetor<std::string>& valores) {
    // Inicia com os IDs do primeiro filtro, intersecta com os demais
    Vetor<int> resultado = filtroUsuario(atribs[0], valores[0]);

    for (int i = 1; i < atribs.tamanho(); i++) {
        Vetor<int> prox = filtroUsuario(atribs[i], valores[i]);
        // Intersecao manual de dois vetores ordenados
        Vetor<int> intersec;
        int a = 0, b = 0;
        while (a < resultado.tamanho() && b < prox.tamanho()) {
            if (resultado[a] == prox[b]) {
                intersec.push_back(resultado[a]);
                a++; b++;
            } else if (resultado[a] < prox[b]) {
                a++;
            } else {
                b++;
            }
        }
        resultado = intersec;
    }

    if (resultado.vazio()) {
        std::cout << "LU VAZIO\n";
        return;
    }

    for (int i = 0; i < resultado.tamanho(); i++) {
        int id = resultado[i];
        Usuario* u = usuarios[id];
        std::cout << "LU resultado_" << (i + 1)
                  << " usuario " << u->id
                  << " " << u->nome
                  << " " << u->idade
                  << " " << u->cidade
                  << " " << u->estado
                  << " " << u->nacionalidade << "\n";
        imprimirProdutosUsuario(id);
    }
}

// ---------------------------------------------------------------
// LP: Consultar produtos por multiplos atributos
// ---------------------------------------------------------------
void Sistema::consultarProdutos(const Vetor<std::string>& atribs,
                                  const Vetor<std::string>& valores) {
    Vetor<int> resultado = filtroProduto(atribs[0], valores[0]);

    for (int i = 1; i < atribs.tamanho(); i++) {
        Vetor<int> prox = filtroProduto(atribs[i], valores[i]);
        Vetor<int> intersec;
        int a = 0, b = 0;
        while (a < resultado.tamanho() && b < prox.tamanho()) {
            if (resultado[a] == prox[b]) {
                intersec.push_back(resultado[a]);
                a++; b++;
            } else if (resultado[a] < prox[b]) {
                a++;
            } else {
                b++;
            }
        }
        resultado = intersec;
    }

    if (resultado.vazio()) {
        std::cout << "LP VAZIO\n";
        return;
    }

    for (int i = 0; i < resultado.tamanho(); i++) {
        int id = resultado[i];
        Produto* p = produtos[id];
        std::cout << "LP resultado_" << (i + 1)
                  << " produto " << p->id
                  << " " << p->nome
                  << " " << std::fixed << std::setprecision(2) << p->preco
                  << " " << p->qtd
                  << " " << p->categoria
                  << " " << p->marca
                  << " " << p->condicao << "\n";
        imprimirUsuariosProduto(id);
    }
}

// ---------------------------------------------------------------
// LC: Consultar compras por multiplos atributos
// ---------------------------------------------------------------
void Sistema::consultarCompras(const Vetor<std::string>& atribs,
                                 const Vetor<std::string>& valores) {
    Vetor<int> resultado = filtroCompra(atribs[0], valores[0]);

    for (int i = 1; i < atribs.tamanho(); i++) {
        Vetor<int> prox = filtroCompra(atribs[i], valores[i]);
        Vetor<int> intersec;
        int a = 0, b = 0;
        while (a < resultado.tamanho() && b < prox.tamanho()) {
            if (resultado[a] == prox[b]) {
                intersec.push_back(resultado[a]);
                a++; b++;
            } else if (resultado[a] < prox[b]) {
                a++;
            } else {
                b++;
            }
        }
        resultado = intersec;
    }

    if (resultado.vazio()) {
        std::cout << "LC VAZIO\n";
        return;
    }

    for (int i = 0; i < resultado.tamanho(); i++) {
        int id = resultado[i];
        Compra* c = compras[id];
        std::cout << "LC resultado_" << (i + 1)
                  << " compra " << c->id
                  << " timestamp " << c->timestamp
                  << " usuario " << c->id_usuario << "\n";
        imprimirProdutosCompra(c);
    }
}

// ---------------------------------------------------------------
// LR: Consultar reposicoes por multiplos atributos
// ---------------------------------------------------------------
void Sistema::consultarReposicoes(const Vetor<std::string>& atribs,
                                    const Vetor<std::string>& valores) {
    Vetor<int> resultado = filtroReposicao(atribs[0], valores[0]);

    for (int i = 1; i < atribs.tamanho(); i++) {
        Vetor<int> prox = filtroReposicao(atribs[i], valores[i]);
        Vetor<int> intersec;
        int a = 0, b = 0;
        while (a < resultado.tamanho() && b < prox.tamanho()) {
            if (resultado[a] == prox[b]) {
                intersec.push_back(resultado[a]);
                a++; b++;
            } else if (resultado[a] < prox[b]) {
                a++;
            } else {
                b++;
            }
        }
        resultado = intersec;
    }

    if (resultado.vazio()) {
        std::cout << "LR VAZIO\n";
        return;
    }

    for (int i = 0; i < resultado.tamanho(); i++) {
        int id = resultado[i];
        Reposicao* r = reposicoes[id];
        std::cout << "LR resultado_" << (i + 1)
                  << " reposicao " << r->id
                  << " timestamp " << r->timestamp << "\n";
        imprimirProdutosReposicao(r);
    }
}
