#include "../include/ram.h"
#include <stdio.h>
#include <stdlib.h>

void criarRAMVazia(RAM *ram, int tamanho) {
    ram->tamanhoEmBlocos = tamanho / 4; 
    ram->blocos = (BlocoMemoria*) malloc(sizeof(BlocoMemoria) * ram->tamanhoEmBlocos);
    
    for(int i = 0; i < ram->tamanhoEmBlocos; i++) {
        ram->blocos[i].endBloco = i;
        ram->blocos[i].atualizado = false;
        ram->blocos[i].contadorUso = 0;
        for(int j = 0; j < 4; j++) {
            ram->blocos[i].palavras[j] = 0;
        }
    }
}

void mostrarRAM(RAM *ram) {
    printf("\n===== RAM (Por Blocos de 4 Palavras) =====\n");
    for(int i = 0; i < ram->tamanhoEmBlocos; i++) {
        printf("Bloco %d -> [%d, %d, %d, %d]\n", i, 
               ram->blocos[i].palavras[0], ram->blocos[i].palavras[1], 
               ram->blocos[i].palavras[2], ram->blocos[i].palavras[3]);
    }
    printf("==========================================\n");
}

void destruirRAM(RAM *ram) {
    free(ram->blocos);
    ram->blocos = NULL;
    ram->tamanhoEmBlocos = 0;
}

void inicializarDisco(int tamanhoTotalHD) {
    int totalBlocosHD = tamanhoTotalHD / 4;
    char nomeArquivo[50];
    
    // Tenta criar os blocos simulados em disco
    for(int i = 0; i < totalBlocosHD; i++) {
        sprintf(nomeArquivo, "disco/bloco_%d.txt", i); // <-- PREFIXO ADICIONADO AQUI!
        FILE *arq = fopen(nomeArquivo, "w");
        
        if (arq != NULL) {
            // Cada arquivo de texto armazena as 4 palavras do bloco
            fprintf(arq, "0 0 0 0");
            fclose(arq);
        }
    }
    printf("[DISCO] Memoria Externa inicializada com %d blocos.\n", totalBlocosHD);
}

// Busca o arquivo do bloco correspondente e lê suas 4 palavras
void lerBlocoDoDisco(int endBloco, BlocoMemoria *blocoDestino) {
    char nomeArquivo[60];
    sprintf(nomeArquivo, "disco/bloco_%d.txt", endBloco);
    
    FILE *arq = fopen(nomeArquivo, "r");
    
    if (arq == NULL) {
        // O bloco não existe no disco, então criamos um bloco "vazio" (com zeros)
        // Isso evita o erro e permite que a simulação continue
        for(int i = 0; i < 4; i++) {
            blocoDestino->palavras[i] = 0; 
        }
        
        // Opcional: Já salva esse bloco zerado no disco para não dar erro na próxima vez
        escreverBlocoNoDisco(endBloco, blocoDestino); 
    } else {
        // Arquivo existe, faz a leitura normal
        fscanf(arq, "%d %d %d %d", 
               &blocoDestino->palavras[0], &blocoDestino->palavras[1], 
               &blocoDestino->palavras[2], &blocoDestino->palavras[3]);
        fclose(arq);
    }
}

// Abre o arquivo do bloco e sobrescreve com as palavras atualizadas
void escreverBlocoNoDisco(int endBloco, BlocoMemoria *blocoOrigem) {
    char nomeArquivo[60];
    // Ajustado para salvar dentro da pasta disco/
    sprintf(nomeArquivo, "disco/bloco_%d.txt", endBloco); 
    
    FILE *arq = fopen(nomeArquivo, "w");
    if (arq != NULL) {
        fprintf(arq, "%d %d %d %d", 
                blocoOrigem->palavras[0], blocoOrigem->palavras[1], 
                blocoOrigem->palavras[2], blocoOrigem->palavras[3]);
        fclose(arq);
    } else {
        printf("[ERRO DISCO] Nao foi possivel escrever no bloco %d.\n", endBloco);
    }
}