#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/cpu.h"
#include "../include/ram.h"
#include "../include/mmu.h"

Instrucao* lerProgramaDoArquivo(const char* nomeArquivo, int *tamPrograma) {
    FILE *arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("Erro: Nao foi possivel abrir o arquivo %s. Garanta que ele esteja na pasta correta.\n", nomeArquivo);
        exit(1);
    }

    int qtdInstrucoes = 10000; 
    Instrucao *programa = (Instrucao*) malloc(sizeof(Instrucao) * qtdInstrucoes);
    
    int i = 0;
    int op, add1, add2, add3;
    
    while (fscanf(arquivo, "%d:%d:%*d:%d:%*d:%d:%*d", &op, &add1, &add2, &add3) != EOF && i < qtdInstrucoes) {
        programa[i] = (Instrucao){op, add1, add2, add3};
        i++;
    }

    if (i > 0 && programa[i - 1].opcode != -1) {
        programa[i - 1] = (Instrucao){-1, 0, 0, 0};
    }
    
    fclose(arquivo);
    *tamPrograma = i;
    return programa;
}

void rodarSimulacaoDoArquivo(const char* nomeArquivo) {
    // No TP3, a RAM simula um tamanho menor (ex: 256 palavras = 64 blocos) 
    // enquanto o HD armazena o escopo completo (ex: 4000 palavras)
    int tamanhoRAM = 256; 
    int tamanhoHD = 4000;
    int tamPrograma = 0;

    // 1. Inicializa os arquivos de bloco do Disco rígido simulado
    inicializarDisco(tamanhoHD);

    Instrucao *programaInstrucoes = lerProgramaDoArquivo(nomeArquivo, &tamPrograma);

    // 2. Criação do programa que servirá como Tratador de Interrupção (TI)
    int tamTratador = 3;
    Instrucao *programaTratador = (Instrucao*) malloc(sizeof(Instrucao) * tamTratador);
    programaTratador[0] = (Instrucao){4, 1, 999, 0};  // LOAD REG1 com valor 999 (Sinalizando o TI)
    programaTratador[1] = (Instrucao){4, 2, 888, 0};  // LOAD REG2 com valor 888
    programaTratador[2] = (Instrucao){-1, 0, 0, 0};   // HALT (Fim do Tratador)

    int maquinas[5][3] = {
        {8, 16, 32},    // M1
        {32, 64, 128},  // M2
        {16, 64, 256},  // M3
        {8, 32, 128},   // M4
        {16, 32, 64}    // M5
    };

    // Loop executando a primeira máquina (pode alterar o limite para rodar todas)
    for(int i = 0; i < 5; i++) {
        RAM ram;
        criarRAMVazia(&ram, tamanhoRAM);
        
        // Configura todas as posições iniciais da RAM como vazias (-1) para o LRU do TP3
        for(int b = 0; b < ram.tamanhoEmBlocos; b++) {
            ram.blocos[b].endBloco = -1;
        }
        
        MMU* mmu = inicializarMMU(maquinas[i][0], maquinas[i][1], maquinas[i][2]);
        
        CPU cpu;
        carregarPrograma(&cpu, programaInstrucoes, tamPrograma);
        
        // Acopla o programa do Tratador de Interrupção na CPU
        cpu.programaTratador = programaTratador;
        cpu.tamanhoTratador = tamTratador;
        
        executarCPU(&cpu, &ram, mmu);
        
        printf("\n=================================================================================\n");
        printf("Maquina M%d ", i + 1);
        imprimirEstatisticas(mmu);
        printf("=================================================================================\n");

        liberarMMU(mmu);
        destruirRAM(&ram);
    }

    free(programaInstrucoes);
    free(programaTratador);
}

int main() {
    // Inicializa a semente de aleatoriedade para os testes de interrupção
    srand(time(NULL));
    
    rodarSimulacaoDoArquivo("instructions2.txt");

    return 0;
}