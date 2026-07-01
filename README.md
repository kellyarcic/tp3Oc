# Simulador de Pipeline de Memória Multi-Camadas (TP3)

Este projeto consiste em um simulador de arquitetura de computadores focado no gerenciamento da hierarquia de memória. O sistema simula o comportamento de uma CPU integrada a uma Unidade de Gerenciamento de Memória (MMU) operando em cascata através de três níveis de memória cache ($C1$, $C2$, $C3$), Memória RAM e um Disco Rígido (HD) baseado em arquivos físicos.

## 🚀 Funcionalidades e Características

* **Hierarquia de Memória em Cascata**: Busca de dados sequencial e dinâmica ($C1 \rightarrow C2 \rightarrow C3 \rightarrow \text{RAM} \rightarrow \text{Disco}$).
* **Política de Escrita Write-Back**: Os blocos modificados nas camadas superiores só são salvos nas camadas inferiores ou no disco quando são substituídos, minimizando acessos desnecessários e reduzindo o custo de barramento.
* **Algoritmo de Substituição LRU (Least Recently Used)**: Substituição baseada no tempo de uso recente controlado por um relógio lógico interno, aplicado tanto nas caches quanto na paginação da RAM.
* **Tratador de Interrupções**: Mecanismo que simula interrupções de hardware com salvamento e restauração de contexto da CPU.

---

## 🛠️ Arquitetura do Sistema

O simulador teste o comportamento do ecossistema de memória sob diferentes configurações de hardware (Máquinas $M1$ a $M5$), variando o tamanho de suas respectivas caches:

| Máquina | Tamanho C1 (Blocos) | Tamanho C2 (Blocos) | Tamanho C3 (Blocos) |
| :---: | :---: | :---: | :---: |
| **M1** | 8 | 16 | 32 |
| **M2** | 32 | 64 | 128 |
| **M3** | 16 | 64 | 256 |
| **M4** | 8 | 32 | 128 |
| **M5** | 16 | 32 | 64 |

---

## 📊 Resultados Obtidos

Após as correções críticas de alinhamento físico de blocos no disco e mapeamento rigoroso de tags das memórias, a execução do programa de testes `instructions2.txt` apresentou métricas de alta eficiência:

### Sumário de Desempenho (Máquina M1)

| Métrica | Valor Obtido |
| :--- | :---: |
| **Taxa de Hit C1** | 0.84% |
| **Taxa de Hit C2** | 75.89% |
| **Taxa de Hit C3** | 32.92% |
| **Taxa de Hit RAM** | 26.35% |
| **Acessos ao Disco (HD Acc)** | 2.560 |
| **Custo Total de Ciclos** | 26.849.881 |

> 💡 **Análise**: A alta taxa de acertos na Cache C2 (75.89%) demonstra a eficácia do princípio de localidade temporal e espacial proporcionado pelas subidas de blocos via LRU, reduzindo drasticamente a necessidade de leitura direta em arquivos de disco.

---

## 💻 Como Compilar e Executar

O projeto possui um `Makefile` configurado para facilitar a compilação e a limpeza dos arquivos gerados.

### 1. Compilar o Projeto
Para gerar o executável do simulador, utilize o comando:
```bash
make
./simulador
make clean_disco
