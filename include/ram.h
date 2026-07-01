#ifndef RAM_H
#define RAM_H

#include "bloco.h"

typedef struct {
    BlocoMemoria *blocos;
    int tamanhoEmBlocos;
} RAM;

void criarRAMVazia(RAM *ram, int tamanho);
void mostrarRAM(RAM *ram);
void destruirRAM(RAM *ram);

// --- NOVAS FUNÇÕES PARA O TP3 (DISCO) ---
void inicializarDisco(int tamanhoTotalHD);
void lerBlocoDoDisco(int endBloco, BlocoMemoria *blocoDestino);
void escreverBlocoNoDisco(int endBloco, BlocoMemoria *blocoOrigem); // <-- GARANTA ESTE PONTO E VÍRGULA!

#endif