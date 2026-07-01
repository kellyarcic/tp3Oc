# Simulador de Pipeline de Memória Multi-Camadas (TP3)

Este projeto consiste em um simulador de arquitetura de computadores focado no gerenciamento da hierarquia de memória. O sistema simula o comportamento de uma CPU integrada a uma Unidade de Gerenciamento de Memória (MMU) operando em cascata através de três níveis de memória cache ($C1$, $C2$, $C3$), Memória RAM e um Disco Rígido (HD) baseado em arquivos físicos.

## 🚀 Funcionalidades e Características

* **Hierarquia de Memória em Cascata**: Busca de dados sequencial e dinâmica ($C1 \rightarrow C2 \rightarrow C3 \rightarrow \text{RAM} \rightarrow \text{Disco}$).
* **Política de Escrita Write-Back**: Os blocos modificados nas camadas superiores só são salvos nas camadas inferiores ou no disco quando são substituídos, minimizando acessos desnecessários e reduzindo o custo de barramento.
* **Algoritmo de Substituição LRU (Least Recently Used)**: Substituição baseada no tempo de uso recente controlado por um relógio lógico interno, aplicado tanto nas caches quanto na paginação da RAM.
* **Tratador de Interrupções**: Mecanismo que simula interrupções de hardware com salvamento e restauração de contexto da CPU.

---

## 🛠️ Arquitetura do Sistema

O simulador testa o comportamento do ecossistema de memória sob diferentes configurações de hardware (Máquinas $M1$ a $M5$), variando o tamanho de suas respectivas caches:

| Máquina | Tamanho C1 (Blocos) | Tamanho C2 (Blocos) | Tamanho C3 (Blocos) |
| :---: | :---: | :---: | :---: |
| **M1** | 8 | 16 | 32 |
| **M2** | 32 | 64 | 128 |
| **M3** | 16 | 64 | 256 |
| **M4** | 8 | 32 | 128 |
| **M5** | 16 | 32 | 64 |

---

## 📊 Relatório Comparativo de Desempenho

Abaixo estão consolidadas as métricas obtidas na execução do programa de testes `instructions2.txt` em todas as configurações de hardware disponíveis.

| Configuração | Hit C1 | Hit C2 | Hit C3 | Hit RAM | Acessos HD (HD Acc) | Custo Total (Ciclos) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **M1** | 0.84% | 75.89% | 32.92% | 26.35% | 2.560 | 26.849.881 |
| **M2** | 86.31% | 18.98% | 34.96% | 0.00% | 1.563 | 15.738.337 |
| **M3** | 76.20% | 50.62% | 90.18% | 0.00% | 250 | **2.772.325** |
| **M4** | 0.84% | 86.20% | 47.54% | 0.13% | 1.554 | 15.868.441 |
| **M5** | 76.20% | 32.75% | 21.74% | 4.05% | 2.605 | 26.268.805 |

> 💡 **Análise dos Resultados**: 
> * A **Máquina M3** apresentou a maior eficiência global devido ao tamanho robusto de sua cache $C3$ (256 blocos), mitigando quase por completo os gargalos de paginação na RAM e reduzindo drasticamente as operações de I/O de disco para míseros 250 acessos.
> * A **Máquina M2** obteve o melhor aproveitamento do primeiro nível ($C1$), filtrando 86.31% das requisições logo no estágio inicial do pipeline devido ao seu espaço expandido de armazenamento de blocos imediatos.

---

## 📁 Estrutura do Repositório

📁 src/: Código-fonte (.c) contendo a implementação da CPU, RAM e MMU.

📁 include/: Arquivos de cabeçalho (.h) com as definições das estruturas e funções.

📁 disco/: Pasta destino que armazena os blocos físicos simulados (bloco_X.txt).

📄 Makefile: Script de automação para compilação do sistema.

📄 .gitignore: Arquivo de descarte para evitar o envio de binários e lixo ao Git.

📄 README.md: Documentação principal do projeto.


---
## 💻 Como Compilar e Executar

O projeto possui um `Makefile` configurado para facilitar a compilação e a limpeza dos arquivos gerados.

### 1. Compilar o Projeto
Para gerar o executável do simulador, utilize o comando:
```bash
make
./simulador
make clean_disco

