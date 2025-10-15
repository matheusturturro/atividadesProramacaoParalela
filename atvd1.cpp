
// Disciplina de Programação Paralela – IESB
// Prof. Rodrigo Gonçalves

// Atividade 1 – Respostas

// 1. Defina e explique o conceito de speedup em programação paralela.
// a) O speedup (aceleração) mede o quanto um programa executa mais rápido quando é utilizado processamento paralelo em relação à execução sequencial. 
// Fórmula:
//     Speedup (S) = Tempo sequencial / Tempo paralelo

// b) Para um programa que leva 200s em 1 processador e 60s em 4 processadores:
    S = 200 / 60 ≈ 3,33

// 2. Considere o trecho em C:
//     b = (p + q) * r + s * t;
// Valores nos registradores:
//     R0 = p
//     R1 = q
//     R2 = r
//     R3 = s
//     R4 = t

// a) Código em instruções de máquina simples:
    1. add R5, R0, R1      // R5 = p + q
    2. mul R6, R5, R2      // R6 = (p + q) * r
    3. mul R7, R3, R4      // R7 = s * t
    4. add R8, R6, R7      // R8 = ((p + q) * r) + (s * t)
    5. mov b, R8           // b = resultado

// b) Instruções que podem ser executadas em paralelo:
//     - Instrução 2 depende da 1.
//     - Instrução 3 é independente das anteriores.
//     - Instrução 4 depende das 2 e 3.
//     Assim, instruções 2 e 3 podem ser executadas em paralelo após a 1.

// c) Grafo de dependências:
//     [1] → [2] → 
//               ↘
//                 [4] → [5]
//               ↗
//     [3] →

// d) Grau máximo de paralelismo ILP: 2 (instruções 2 e 3 podem ser paralelas).

// 3. Diferença entre program order e parallel scheduling:
//     - Program order: ordem original das instruções no código.
//     - Parallel scheduling: reordenação das instruções para execução paralela, respeitando dependências.
//     Respeitar a ordem do programa é importante para garantir a corretude dos resultados.

// 4. "Achieving efficient processing almost always comes down to accessing data efficiently":
//     Significa que o desempenho depende muito de como os dados são acessados. Exemplo: acessar elementos de um vetor sequencialmente (acesso eficiente) é mais rápido do que acessar de forma aleatória (ineficiente).

// 5. Redução do consumo de energia:
//     - Usar modos de baixo consumo (sleep).
//     - Escalonamento dinâmico de frequência (DVFS).
//     - Desligamento de partes não usadas do processador.
//     - Processadores especializados (DSPs, ARM Cortex-M, Intel Atom, Apple M1).
//     Funções: executar tarefas específicas com menor energia, ajustar frequência conforme demanda, desligar partes inativas.

// 7. Memória: local para armazenar dados temporários ou permanentes.
//     Tipos: RAM (volátil), ROM (não volátil), cache, registradores.
//     Funcionamento: RAM armazena dados temporários, cache acelera acesso, registradores armazenam dados imediatos.
//     Exemplo: RAM usada para armazenar variáveis de um programa em execução.

// 8. Diagrama da hierarquia de memória:Q
//     Registradores (1 ciclo) → L1 (4 ciclos) → L2 (12 ciclos) → L3 (40 ciclos) → DRAM (100-300 ciclos)

// 9. Localidade espacial: acessar dados próximos uns dos outros (ex: vetor).
//     Localidade temporal: acessar o mesmo dado repetidamente em curto intervalo.

// 10. (Cache example 2) – Tabela a ser completada conforme o exemplo fornecido.

// 11. Simulação de cache (2 linhas, 4 bytes cada, LRU):

// | Acesso | Endereço | Hit/Miss | Estado do Cache (linha 0, linha 1) |
// |--------|----------|----------|-------------------------------------|
// |   1    |  0x0     |  Miss    | [0x0-0x3], [empty]                  |
// |   2    |  0x1     |  Hit     | [0x0-0x3], [empty]                  |
// |   3    |  0x2     |  Hit     | [0x0-0x3], [empty]                  |
// |   4    |  0x4     |  Miss    | [0x0-0x3], [0x4-0x7]                |
// |   5    |  0x8     |  Miss    | [0x4-0x7], [0x8-0xB]                |
// |   6    |  0xC     |  Miss    | [0x8-0xB], [0xC-0xF]                |
// |   7    |  0x4     |  Miss    | [0xC-0xF], [0x4-0x7]                |
// |   8    |  0x0     |  Miss    | [0x4-0x7], [0x0-0x3]                |

// 12. Evict: remover uma linha do cache para dar lugar a outra. Exemplo: ao acessar um novo bloco, o bloco menos recentemente usado é removido.

// 13. Stalls podem ocorrer por dependências de dados, latência de memória ou recursos ocupados, mesmo em processadores modernos.

// (Fim)