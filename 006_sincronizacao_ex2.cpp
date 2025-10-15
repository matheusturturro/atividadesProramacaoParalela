/*---------------------------------
Exercícios
---------------------------------*/

/*
 Utilize o código base abaixo para a resolução dos exercícios.
 Ao final de cada código, escreva um parágrafo com suas palavras

 a) Qual é o objetivo do código em detalhes.
 b) O que o seu código faz, etapa por etapa em detalhes.
 c) Ao final de cada exercício, ouvirei uma explicação sua sobre o que está sendo feito.
 
 */

 /*
  Explicações, datas:

  exercício 1 e 2 hoje: 07/10/2025.
  exercício 3 e 4 14/10/2025.
  exercício 5     21/10/2025.
 */


#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <omp.h>

// Função para calcular as raízes de uma equação de segundo grau
// Retorna um std::pair contendo as raízes x1 e x2.
// Se não houver raízes reais, ambas serão 0.
std::pair<double, double> resolver_bhaskara(double a, double b, double c) {
    double delta = (b * b) - (4 * a * c);

    if (delta < 0) {
        return {0.0, 0.0};
    }

    double x1 = 0.0;
    double x2 = 0.0;
    const double denominador = 2 * a;
    const double raiz_delta = std::sqrt(delta);

    #pragma omp parallel sections default(shared)
    {
        #pragma omp section
        {
            x1 = (-b + raiz_delta) / denominador;
        }
        #pragma omp section
        {
            x2 = (-b - raiz_delta) / denominador;
        }
    }

    return {x1, x2};
}

int main() {
    // Solicita ao usuário a quantidade de equações a resolver
    int N = 0;
    std::cout << "Digite a quantidade de equacoes do segundo grau a serem resolvidas: ";
    std::cin >> N;

    if (N <= 0) {
        std::cerr << "Quantidade invalida. Encerrando o programa.\n";
        return 1;
    }

    // Habilita paralelismo aninhado para permitir seções paralelas dentro de loops paralelos
    omp_set_max_active_levels(2);
    omp_set_nested(1);

    // Vetores para armazenar os coeficientes
    std::vector<double> a(N), b(N), c(N);

    std::cout << "Informe os coeficientes (a b c) de cada equacao, separados por espaco:\n";
    for (int i = 0; i < N; ++i) {
        std::cout << "Equacao " << i + 1 << ": ";
        std::cin >> a[i] >> b[i] >> c[i];
        if (a[i] == 0.0) {
            std::cerr << "O coeficiente 'a' nao pode ser zero em uma equacao de segundo grau. Ajuste o valor.\n";
            return 1;
        }
    }

    std::vector<std::pair<double, double>> raizes(N);
    int equacoes_com_raizes_reais = 0;
    int equacoes_sem_raizes_reais = 0;

    // Cronometra o tempo total para resolver todas as equações
    const double inicio = omp_get_wtime();

    #pragma omp parallel for schedule(static) reduction(+:equacoes_com_raizes_reais, equacoes_sem_raizes_reais)
    for (int i = 0; i < N; ++i) {
        const double delta = (b[i] * b[i]) - (4 * a[i] * c[i]);
        raizes[i] = resolver_bhaskara(a[i], b[i], c[i]);

        if (delta >= 0) {
            equacoes_com_raizes_reais += 1;
        } else {
            equacoes_sem_raizes_reais += 1;
        }
    }

    const double fim = omp_get_wtime();
    const double tempo_gasto = fim - inicio;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "\nTempo gasto para resolver as " << N << " equacoes: " << tempo_gasto << " segundos.\n";
    std::cout << "Equacoes com raizes reais: " << equacoes_com_raizes_reais << '\n';
    std::cout << "Equacoes sem raizes reais: " << equacoes_sem_raizes_reais << '\n';

    const int exemplos_para_mostrar = std::min(N, 5);
    if (exemplos_para_mostrar > 0) {
        std::cout << "\nExemplos das primeiras equacoes resolvidas:\n";
        for (int i = 0; i < exemplos_para_mostrar; ++i) {
            const auto& resultado = raizes[i];
            const double delta = (b[i] * b[i]) - (4 * a[i] * c[i]);
            std::cout << "Equacao " << i + 1 << " -> a=" << a[i] << ", b=" << b[i] << ", c=" << c[i] << " | ";
            if (delta >= 0) {
                std::cout << "Raizes reais: x1=" << resultado.first << ", x2=" << resultado.second << '\n';
            } else {
                std::cout << "Sem raizes reais (delta < 0)\n";
            }
        }
    }

    std::cout << "\nExplicacao: Este codigo pede ao usuario quantas equacoes do segundo grau deseja resolver, coleta os coeficientes de cada uma e usa OpenMP para calcular as raizes em paralelo, registrando o tempo total de execucao. Dentro do laco paralelo, cada thread calcula o delta e aplica a formula de Bhaskara, acumulando quantas equacoes possuem raizes reais ou nao. Ao final, o programa exibe o tempo gasto, a quantidade de equacoes com e sem raizes reais e apresenta alguns exemplos de resultados calculados.\n";

    return 0;
}

/*------------------------------------------------------
 Instruções dos exercícios:
------------------------------------------------------*/
/* 1. Faça um programa que utilize OpenMP para paralelizar a resolução das equações do segundo
grau com a formula de Bhaskara.

2. crie uma entrada de dados onde o usuário decicirá a quantidade de equações a serem resolvidas.
Ao final, mostre o tempo gasto para resolver as equações, e o número de equações que possuem raízes reais e quantas não possuem.

3.Utilizam todos os conceitos do exercios das aulas 006, na mesma ordem em qual foram apresentados.
*/
