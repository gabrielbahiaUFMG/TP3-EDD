#ifndef LISTA_PARES_H
#define LISTA_PARES_H

// No de uma lista encadeada de pares (id, qtd)
// Usada para armazenar produtos e suas quantidades em compras e reposicoes
struct NoPar {
    int id;
    int qtd;
    NoPar* prox;

    NoPar(int i, int q) : id(i), qtd(q), prox(0) {}
};

// Lista encadeada de pares (id, qtd), mantida ordenada por id
struct ListaPares {
    NoPar* cabeca;
    int tamanho;

    ListaPares() : cabeca(0), tamanho(0) {}

    ~ListaPares() {
        NoPar* atual = cabeca;
        while (atual) {
            NoPar* prox = atual->prox;
            delete atual;
            atual = prox;
        }
    }

    // Insere par (id, qtd) mantendo ordem crescente por id
    void inserir(int id, int qtd) {
        NoPar* novo = new NoPar(id, qtd);
        if (!cabeca || id < cabeca->id) {
            novo->prox = cabeca;
            cabeca = novo;
            tamanho++;
            return;
        }
        NoPar* atual = cabeca;
        while (atual->prox && atual->prox->id < id) {
            atual = atual->prox;
        }
        novo->prox = atual->prox;
        atual->prox = novo;
        tamanho++;
    }

    // Soma qtd ao par com dado id (cria se nao existir)
    void somarOuInserir(int id, int qtd) {
        NoPar* atual = cabeca;
        while (atual) {
            if (atual->id == id) {
                atual->qtd += qtd;
                return;
            }
            atual = atual->prox;
        }
        inserir(id, qtd);
    }

    // Busca qtd de um id especifico; retorna -1 se nao encontrado
    int buscar(int id) const {
        NoPar* atual = cabeca;
        while (atual) {
            if (atual->id == id) return atual->qtd;
            atual = atual->prox;
        }
        return -1;
    }

    // Verifica se lista esta vazia
    bool vazia() const { return cabeca == 0; }
};

#endif
