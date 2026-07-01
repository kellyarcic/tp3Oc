#ifndef CPU_H
#define CPU_H

#include "instrucao.h"
#include "ram.h"
#include "mmu.h"

typedef struct {
    Instrucao *programa;
    int tamanhoPrograma;
    Instrucao *programaTratador; // Adicionado para o TP3
    int tamanhoTratador;         // Adicionado para o TP3
    int pc;
    int opcode;
    int registrador1;
    int registrador2;
} CPU;

void carregarPrograma(CPU *cpu, Instrucao *programa, int tamanho);
void executarCPU(CPU *cpu, RAM *ram, MMU *mmu);

#endif