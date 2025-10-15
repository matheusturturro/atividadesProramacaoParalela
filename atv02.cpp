#include <iostream> // entrada e saida
#include <cmath> // funçoes matematicas
#include <chrono> // medir o tempo

int main() {
    int n;
    std::cout << "Quantas equações quer resolver? ";
    std::cin >> n;


    int comRaizesReais = 0, semRaizesReais = 0;
    // contar o tempo
    auto inicio = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < n; ++i) {
        double a, b, c;
        std::cout << "\nEquação " << i + 1 << ":\n";
        std::cout << "a: "; std::cin >> a;

        // se a = 0 ele repete
        while (a == 0) {
            std::cout << "'a' não pode ser zero. Digite novamente: ";
            std::cin >> a;
        }
        std::cout << "b: "; std::cin >> b;
        std::cout << "c: "; std::cin >> c;

        double delta = b*b - 4*a*c;
        // mostrar como a conta foi feita
        std::cout << "Δ = b² - 4ac = " << b << "^2 - 4*" << a << "*" << c << " = " << delta << "\n";

        if (delta > 0) {
            comRaizesReais++;
            double x1 = (-b + std::sqrt(delta)) / (2*a);
            double x2 = (-b - std::sqrt(delta)) / (2*a);
            std::cout << "Duas raízes reais: x1 = " << x1 << ", x2 = " << x2 << "\n";
        } else if (delta == 0) {
            comRaizesReais++;
            double x = -b / (2*a);
            std::cout << "Raiz real dupla: x = " << x << "\n";
        } else {
            semRaizesReais++;
            std::cout << "Sem raízes reais.\n";
        }
    }

    // mostra o tempo final
    auto fim = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duracao = fim - inicio;

    std::cout << "\nResumo:\n"
              << "Com raízes reais: " << comRaizesReais << "\n"
              << "Sem raízes reais: " << semRaizesReais << "\n"
              << "Tempo gasto: " << duracao.count() << " s\n";

    return 0;
}


