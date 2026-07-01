#include "../include/cpu.h"
#include <stdio.h>
#include <stdlib.h> 

void carregarPrograma(CPU *cpu, Instrucao *programa, int tamanho){
    cpu->programa = programa;
    cpu->tamanhoPrograma = tamanho;
}

void executarCPU(CPU *cpu, RAM *ram, MMU *mmu){
    cpu->opcode = 0;
    cpu->pc = 0;
    while(cpu->opcode != -1 && cpu->pc < cpu->tamanhoPrograma){
        Instrucao atual = cpu->programa[cpu->pc];

        cpu->opcode = atual.opcode;
        switch(cpu->opcode){
            case -1:
                printf("\n[HALT]\n");
                break;

            case 0: // SUM
                cpu->registrador1 = buscarNasMemorias(mmu, atual.add1, false, 0, ram);
                cpu->registrador2 = buscarNasMemorias(mmu, atual.add2, false, 0, ram);
                cpu->registrador1 += cpu->registrador2;
                buscarNasMemorias(mmu, atual.add3, true, cpu->registrador1, ram);

                printf("\n[SUM]");
                printf("\nRAM[%d] + RAM[%d] -> RAM[%d]\n",atual.add1,atual.add2,atual.add3);
                break;

            case 1: // SUB
                cpu->registrador1 = buscarNasMemorias(mmu, atual.add1, false, 0, ram);
                cpu->registrador2 = buscarNasMemorias(mmu, atual.add2, false, 0, ram);
                cpu->registrador1 -= cpu->registrador2;
                buscarNasMemorias(mmu, atual.add3, true, cpu->registrador1, ram);

                printf("\n[SUB]");
                printf("\nRAM[%d] - RAM[%d] -> RAM[%d]\n",atual.add1,atual.add2,atual.add3);
                break;

            case 2: // MOV REG -> RAM
                if(atual.add1 == 1){
                    buscarNasMemorias(mmu, atual.add2, true, cpu->registrador1, ram);
                }
                else{
                    buscarNasMemorias(mmu, atual.add2, true, cpu->registrador2, ram);
                }
                printf("\n[MOV REG -> RAM]\n");
                break;

            case 3: // MOV RAM -> REG
                if(atual.add1 == 1){
                    cpu->registrador1 = buscarNasMemorias(mmu, atual.add2, false, 0, ram);
                }
                else{
                    cpu->registrador2 = buscarNasMemorias(mmu, atual.add2, false, 0, ram);
                }
                printf("\n[MOV RAM -> REG]\n");
                break;

            case 4: // LOAD
                if(atual.add1 == 1){
                    cpu->registrador1 = atual.add2;
                }
                else{
                    cpu->registrador2 = atual.add2;
                }
                printf("\n[LOAD]\n");
                break;

            case 5: // COPY
                if(atual.add1 == 1){
                    cpu->programa[cpu->pc].add2 = cpu->registrador1;
                }
                else{
                    cpu->programa[cpu->pc].add2 = cpu->registrador2;
                }
                printf("\n[COPY]\n");
                break;
            default:
                printf("\nOpcode invalido.\n");
                break;
        }
        
        cpu->pc++;

        // Verifica se há uma interrupção a ser tratada (Exceto se a instrução foi um HALT)
        if (cpu->opcode != -1) {
            int probabilidade = rand() % 100; // Gera número de 0 a 99
            
            // Define uma chance de interrupção (ex: 10% de chance)
            if (probabilidade < 10) { 
                printf("\n>>> [INTERRUPÇÃO DETECTADA] <<<\n");

                // 1. Salva o contexto do programa corrente
                int pcAnterior = cpu->pc;
                int opcodeAnterior = cpu->opcode;
                Instrucao *programaAnterior = cpu->programa;
                int tamanhoAnterior = cpu->tamanhoPrograma;

                // 2. Carrega as instruções do Tratador de Interrupção (TI)
                // Nota: cpu->programaTratador e cpu->tamanhoTratador devem estar declarados na struct CPU no seu cpu.h
                cpu->programa = cpu->programaTratador;
                cpu->tamanhoPrograma = cpu->tamanhoTratador;
                cpu->pc = 0;
                cpu->opcode = 0;

                printf("-> Executando o Tratador de Interrupcao...\n");
                
                // 3. Executa o Tratador de Interrupção recursivamente até o seu término
                executarCPU(cpu, ram, mmu);

                // 4. Restaura o contexto do programa original
                cpu->programa = programaAnterior;
                cpu->tamanhoPrograma = tamanhoAnterior;
                cpu->pc = pcAnterior;
                cpu->opcode = opcodeAnterior;

                printf(">>> [FIM DA INTERRUPÇÃO] - Retornando ao programa principal <<<\n\n");
            }
        }
    }
}