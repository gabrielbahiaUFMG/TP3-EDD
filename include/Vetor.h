#ifndef VETOR_H
#define VETOR_H

#include <stdexcept>

// Vetor dinamico generico (substitui std::vector)
// Cresce dobrando a capacidade quando necessario
template<typename T>
class Vetor {
private:
    T* dados;
    int _tamanho;
    int _capacidade;

    void redimensionar(int nova_cap) {
        T* novo = new T[nova_cap];
        for (int i = 0; i < _tamanho; i++) {
            novo[i] = dados[i];
        }
        delete[] dados;
        dados = novo;
        _capacidade = nova_cap;
    }

public:
    Vetor() : dados(0), _tamanho(0), _capacidade(0) {}

    ~Vetor() {
        delete[] dados;
    }

    // Construtor de copia
    Vetor(const Vetor& outro) : dados(0), _tamanho(0), _capacidade(0) {
        for (int i = 0; i < outro._tamanho; i++) {
            push_back(outro.dados[i]);
        }
    }

    // Operador de atribuicao
    Vetor& operator=(const Vetor& outro) {
        if (this != &outro) {
            delete[] dados;
            dados = 0;
            _tamanho = 0;
            _capacidade = 0;
            for (int i = 0; i < outro._tamanho; i++) {
                push_back(outro.dados[i]);
            }
        }
        return *this;
    }

    void push_back(const T& val) {
        if (_tamanho == _capacidade) {
            int nova_cap = (_capacidade == 0) ? 4 : _capacidade * 2;
            redimensionar(nova_cap);
        }
        dados[_tamanho++] = val;
    }

    T& operator[](int i) {
        return dados[i];
    }

    const T& operator[](int i) const {
        return dados[i];
    }

    int tamanho() const { return _tamanho; }

    bool vazio() const { return _tamanho == 0; }

    void limpar() {
        _tamanho = 0;
    }
};

#endif
