// Lista de Exercícios — Programação Paralela (OpenMP)
// Prof. Rodrifo Gonçalves.

// Exercício 1 — “Hello World” Paralelo
// a) Crie uma região paralela com #pragma omp parallel.
// b) Cada thread deve imprimir uma mensagem indicando seu número (omp_get_thread_num()) e o total de threads (omp_get_num_threads()).
// c) Configure o programa para rodar com 4 threads.

// -----------------------------------------------------

// Exercício 2 — Paralelizando um for simples
// a) Crie um vetor v de tamanho 100 e inicialize todos os elementos com o valor 1.
// b) Escreva um loop sequencial que soma todos os elementos.
// c) Refaça o loop com #pragma omp parallel for reduction(+:soma).
// d) Compare os resultados e explique por que a diretiva reduction é necessária.

// -----------------------------------------------------

// Exercício 3 — Expressão Vetorial
// Implemente a expressão: a[i] = x[i]^2 + y[i]^2 + z[i]^2 para vetores de tamanho 1.000.000.
// a) Faça a versão sequencial.
// b) Paralelize com #pragma omp parallel for schedule(static).
// c) Mostre o tempo total de execução em cada versão.

// -----------------------------------------------------

// Exercício 4 — Medindo tempo por thread
// Adapte o código do exercício anterior para:
// a) Medir e exibir o tempo total de execução.
// b) Medir e exibir o tempo gasto por cada thread.
// c) Mostrar quantas threads foram utilizadas no cálculo.

// -----------------------------------------------------

// Exercício 5 — Escalonamento
// Use novamente o cálculo de a[i] = x[i]^2 + y[i]^2 + z[i]^2, mas:
// a) Execute com schedule(static) e schedule(dynamic, 1000).
// b) Compare os tempos em diferentes quantidades de threads (2, 4, 8).
// c) Explique em quais situações static e dynamic são mais adequados.



#include <omp.h>

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

namespace {

// Tamanho padrao utilizado nos vetores do exercicio de expressao vetorial.
constexpr std::size_t kExpressionSize = 1'000'000;

// Estrutura que guarda os vetores de entrada usados na expressao a[i].
struct ExpressionInputs {
    std::vector<double> x;
    std::vector<double> y;
    std::vector<double> z;
};

// Cria vetores x, y, z com valores deterministas para garantir reproducibilidade.
ExpressionInputs make_inputs(std::size_t n) {
    ExpressionInputs inputs{std::vector<double>(n), std::vector<double>(n), std::vector<double>(n)};
    for (std::size_t i = 0; i < n; ++i) {
        inputs.x[i] = 0.001 * static_cast<double>(i);
        inputs.y[i] = 0.002 * static_cast<double>(i) + 1.0;
        inputs.z[i] = 0.003 * static_cast<double>(i) + 2.0;
    }
    return inputs;
}

// Computa a expressao a[i] em paralelo usando schedule(static).
double run_expression_static(const std::vector<double>& x,
                             const std::vector<double>& y,
                             const std::vector<double>& z,
                             std::vector<double>& a) {
    const std::size_t n = x.size();
    double start = omp_get_wtime();
#pragma omp parallel for schedule(static)
    for (std::size_t i = 0; i < n; ++i) {
        a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }
    return omp_get_wtime() - start;
}

// Computa a expressao a[i] em paralelo usando schedule(dynamic, chunk_size).
double run_expression_dynamic(const std::vector<double>& x,
                              const std::vector<double>& y,
                              const std::vector<double>& z,
                              std::vector<double>& a,
                              int chunk_size) {
    const std::size_t n = x.size();
    double start = omp_get_wtime();
#pragma omp parallel for schedule(dynamic, chunk_size)
    for (std::size_t i = 0; i < n; ++i) {
        a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }
    return omp_get_wtime() - start;
}

}  // namespace

// Exercicio 1: classico "Hello World" paralelo usando quatro threads fixas.
void exercise1() {
    std::cout << "\nExercicio 1 - \"Hello World\" Paralelo\n";
    omp_set_dynamic(0);           // Garantimos que o runtime nao ajuste o numero de threads.
    omp_set_num_threads(4);       // Define quatro threads para a regiao paralela a seguir.
#pragma omp parallel
    {
        const int tid = omp_get_thread_num();    // Identificador da thread corrente.
        const int total = omp_get_num_threads(); // Quantidade de threads participantes.
#pragma omp critical
        {
            std::cout << "Ola da thread " << tid << " de " << total << '\n';
        }
    }
}

// Exercicio 2: compara uma soma sequencial com uma versao paralela usando reduction.
void exercise2() {
    std::cout << "\nExercicio 2 - Paralelizando um for simples\n";
    constexpr std::size_t n = 100;
    std::vector<int> v(n, 1);  // Vetor inicializado com 1 para facilitar a verificacao.

    long long soma_sequencial = 0;
    for (int valor : v) {
        soma_sequencial += valor;  // Soma tradicional sequencial.
    }

    long long soma_paralela = 0;
#pragma omp parallel for reduction(+ : soma_paralela)
    for (std::size_t i = 0; i < n; ++i) {
        soma_paralela += v[i];     // Cada thread acumula e a reduction combina os resultados.
    }

    std::cout << "Soma sequencial: " << soma_sequencial << '\n';
    std::cout << "Soma paralela:   " << soma_paralela << '\n';
    std::cout << "A diretiva reduction garante que cada thread acumule sua parte da soma "
                 "e combine o resultado de forma segura.\n";
}

// Exercicio 3: avalia a expressao vetorial em versao sequencial e paralela, medindo tempos.
void exercise3(const std::vector<double>& x,
               const std::vector<double>& y,
               const std::vector<double>& z) {
    std::cout << "\nExercicio 3 - Expressao Vetorial\n";
    const std::size_t n = x.size();
    std::vector<double> a_seq(n, 0.0);  // Resultado sequencial.
    std::vector<double> a_par(n, 0.0);  // Resultado paralelo.

    double start_seq = omp_get_wtime();
    for (std::size_t i = 0; i < n; ++i) {
        a_seq[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
    }
    double tempo_seq = omp_get_wtime() - start_seq;

    double tempo_par = run_expression_static(x, y, z, a_par);

    double diferenca = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
        diferenca += std::abs(a_seq[i] - a_par[i]);  // Valida que os resultados sao equivalentes.
    }

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Tempo sequencial: " << tempo_seq << " s\n";
    std::cout << "Tempo paralelo (static): " << tempo_par << " s\n";
    std::cout << "Diferenca absoluta acumulada: " << diferenca << '\n';
}

// Exercicio 4: mede tempo total e por thread ao calcular a mesma expressao vetorial.
void exercise4(const std::vector<double>& x,
               const std::vector<double>& y,
               const std::vector<double>& z) {
    std::cout << "\nExercicio 4 - Medindo tempo por thread\n";
    const std::size_t n = x.size();
    std::vector<double> a(n, 0.0);
    std::vector<double> tempos_threads(static_cast<std::size_t>(omp_get_max_threads()), 0.0);

    int threads_utilizadas = 0;
    double inicio_total = omp_get_wtime();
#pragma omp parallel
    {
        const int tid = omp_get_thread_num();
        const double inicio = omp_get_wtime();  // Marca tempo individual antes do for.
#pragma omp single
        {
            threads_utilizadas = omp_get_num_threads();  // Captura quantidade real de threads.
        }
#pragma omp for schedule(static)
        for (std::size_t i = 0; i < n; ++i) {
            a[i] = x[i] * x[i] + y[i] * y[i] + z[i] * z[i];
        }
        const double fim = omp_get_wtime();
        tempos_threads[static_cast<std::size_t>(tid)] = fim - inicio;  // Guarda tempo por thread.
    }
    double tempo_total = omp_get_wtime() - inicio_total;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Tempo total paralelo: " << tempo_total << " s\n";
    std::cout << "Threads utilizadas: " << threads_utilizadas << '\n';
    for (int t = 0; t < threads_utilizadas; ++t) {
        std::cout << "Thread " << t << ": " << tempos_threads[static_cast<std::size_t>(t)] << " s\n";
    }
}

// Exercicio 5: compara escalonamento static vs dynamic variando numero de threads.
void exercise5(const std::vector<double>& x,
               const std::vector<double>& y,
               const std::vector<double>& z) {
    std::cout << "\nExercicio 5 - Escalonamento\n";
    const std::size_t n = x.size();
    std::vector<double> a(n, 0.0);

    const int chunk = 1000;  // Tamanho de bloco usado na politica dynamic.
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Threads | static (s) | dynamic(" << chunk << ") (s)\n";
    std::cout << "---------------------------------------------\n";

    for (int threads : {2, 4, 8}) {
        omp_set_num_threads(threads);
        double tempo_static = run_expression_static(x, y, z, a);
        omp_set_num_threads(threads);
        double tempo_dynamic = run_expression_dynamic(x, y, z, a, chunk);
        std::cout << std::setw(7) << threads << " | " << std::setw(11) << tempo_static << " | "
                  << std::setw(16) << tempo_dynamic << '\n';
    }

    std::cout << "Static e ideal quando o trabalho por iteracao e balanceado. "
                 "Dynamic ajuda quando ha variacao de custo entre iteracoes ou quando o balanceamento "
                 "nao e conhecido previamente.\n";
}

int main() {
    std::cout << "Resolucao da lista de exercicios - Programacao Paralela (OpenMP)\n";

    exercise1();  // Hello world paralelo com 4 threads.
    exercise2();  // Comparacao de soma sequencial vs paralela.

    ExpressionInputs inputs = make_inputs(kExpressionSize);  // Prepara dados compartilhados.

    exercise3(inputs.x, inputs.y, inputs.z);  // Expressao vetorial sequencial e paralela.
    exercise4(inputs.x, inputs.y, inputs.z);  // Medicao de tempos por thread.
    exercise5(inputs.x, inputs.y, inputs.z);  // Analise de escalonamento static vs dynamic.

    return 0;
}
