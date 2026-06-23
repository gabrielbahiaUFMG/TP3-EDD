#ifndef INDICE_INVERTIDO_H
#define INDICE_INVERTIDO_H

#include "Vetor.h"
#include <string>

// ----- Lista de inteiros encadeada (para os conjuntos de IDs) -----
struct NoInt {
    int val;
    NoInt* prox;
    NoInt(int v) : val(v), prox(0) {}
};

struct ListaInt {
    NoInt* cabeca;
    int tamanho;

    ListaInt() : cabeca(0), tamanho(0) {}

    ~ListaInt() {
        NoInt* atual = cabeca;
        while (atual) {
            NoInt* prox = atual->prox;
            delete atual;
            atual = prox;
        }
    }

    // Inserir mantendo ordem crescente (sem duplicatas)
    void inserir(int v) {
        if (!cabeca || v < cabeca->val) {
            NoInt* novo = new NoInt(v);
            novo->prox = cabeca;
            cabeca = novo;
            tamanho++;
            return;
        }
        NoInt* atual = cabeca;
        while (atual->prox && atual->prox->val < v) {
            atual = atual->prox;
        }
        if (atual->val == v) return; // ja existe
        if (atual->prox && atual->prox->val == v) return;
        NoInt* novo = new NoInt(v);
        novo->prox = atual->prox;
        atual->prox = novo;
        tamanho++;
    }

    bool vazia() const { return cabeca == 0; }
};

// ----- Entrada da tabela hash: chave string -> lista de IDs -----
struct EntradaHash {
    std::string chave;
    ListaInt* lista;
    EntradaHash* prox; // encadeamento externo

    EntradaHash(const std::string& c) : chave(c), lista(0), prox(0) {
        lista = new ListaInt();
    }
    ~EntradaHash() {
        delete lista;
    }
};

// ----- Tabela hash com encadeamento externo -----
// Chave: string, Valor: conjunto ordenado de IDs inteiros
class IndiceInvertido {
private:
    static const int NUM_BUCKETS = 1024;
    EntradaHash* tabela[NUM_BUCKETS];

    // Funcao de hash para strings (djb2)
    int hash(const std::string& s) const {
        unsigned long h = 5381;
        for (int i = 0; i < (int)s.size(); i++) {
            h = ((h << 5) + h) + (unsigned char)s[i];
        }
        return (int)(h % NUM_BUCKETS);
    }

    // Busca ou cria entrada para a chave
    EntradaHash* buscarOuCriar(const std::string& chave) {
        int b = hash(chave);
        EntradaHash* atual = tabela[b];
        while (atual) {
            if (atual->chave == chave) return atual;
            atual = atual->prox;
        }
        // Criar nova entrada
        EntradaHash* nova = new EntradaHash(chave);
        nova->prox = tabela[b];
        tabela[b] = nova;
        return nova;
    }

    // Busca entrada para a chave (somente leitura)
    const EntradaHash* buscar(const std::string& chave) const {
        int b = hash(chave);
        EntradaHash* atual = tabela[b];
        while (atual) {
            if (atual->chave == chave) return atual;
            atual = atual->prox;
        }
        return 0;
    }

public:
    IndiceInvertido() {
        for (int i = 0; i < NUM_BUCKETS; i++) tabela[i] = 0;
    }

    ~IndiceInvertido() {
        for (int i = 0; i < NUM_BUCKETS; i++) {
            EntradaHash* atual = tabela[i];
            while (atual) {
                EntradaHash* prox = atual->prox;
                delete atual;
                atual = prox;
            }
        }
    }

    // Insere id no conjunto associado a chave
    void inserir(const std::string& chave, int id) {
        EntradaHash* e = buscarOuCriar(chave);
        e->lista->inserir(id);
    }

    // Retorna a lista de IDs associada a chave (NULL se nao existir)
    const ListaInt* obterLista(const std::string& chave) const {
        const EntradaHash* e = buscar(chave);
        if (!e) return 0;
        return e->lista;
    }
};

// ----- Funcoes de intersecao de listas ordenadas -----
// Resultado e um Vetor<int> com os IDs comuns, em ordem crescente
inline Vetor<int> intersecao(const ListaInt* a, const ListaInt* b) {
    Vetor<int> res;
    if (!a || !b) return res;
    const NoInt* ia = a->cabeca;
    const NoInt* ib = b->cabeca;
    while (ia && ib) {
        if (ia->val == ib->val) {
            res.push_back(ia->val);
            ia = ia->prox;
            ib = ib->prox;
        } else if (ia->val < ib->val) {
            ia = ia->prox;
        } else {
            ib = ib->prox;
        }
    }
    return res;
}

// Intersecao de Vetor<int> (ja ordenado) com ListaInt
inline Vetor<int> intersecaoVetorLista(const Vetor<int>& v, const ListaInt* b) {
    Vetor<int> res;
    if (!b) return res;
    int i = 0;
    const NoInt* ib = b->cabeca;
    while (i < v.tamanho() && ib) {
        if (v[i] == ib->val) {
            res.push_back(v[i]);
            i++;
            ib = ib->prox;
        } else if (v[i] < ib->val) {
            i++;
        } else {
            ib = ib->prox;
        }
    }
    return res;
}

// Converte ListaInt para Vetor<int>
inline Vetor<int> listaParaVetor(const ListaInt* l) {
    Vetor<int> res;
    if (!l) return res;
    const NoInt* atual = l->cabeca;
    while (atual) {
        res.push_back(atual->val);
        atual = atual->prox;
    }
    return res;
}

#endif
