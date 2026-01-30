#include <iostream>
#include <random>
#include <omp.h>

constexpr int BLOCK_SIZE = 100;   // Tamaño de bloque para OpenMP
constexpr int PRINT_LIMIT = 10;   // Cantidad de valores a mostrar por arreglo

// Muestra los primeros PRINT_LIMIT elementos de un arreglo
void showSample(const float* data) {
    std::cout << "{ ";
    for (int i = 0; i < PRINT_LIMIT; ++i) {
        std::cout << data[i];
        if (i != PRINT_LIMIT - 1) {
            std::cout << " | ";
        }
    }
    std::cout << " }" << std::endl;
}

// Inicializa un arreglo con números pseudoaleatorios
void generateRandomValues(float* data, int length) {
    std::mt19937 generator(static_cast<unsigned>(time(nullptr)));
    std::uniform_real_distribution<float> distribution(0.0f, 99.0f);

    for (int i = 0; i < length; ++i) {
        data[i] = distribution(generator);
    }
}

int main() {
    int n;

    std::cout << "Introduce el tamaño del arreglo (1000 - 100000): ";
    std::cin >> n;

    // Ajuste del tamaño a los límites permitidos
    n = (n < 1000) ? 1000 : (n > 100000 ? 100000 : n);

    std::cout << "\nOperacion: Suma paralela de arreglos\n";
    std::cout << "Dimension utilizada: " << n << "\n\n";

    float* vector1 = new float[n];
    float* vector2 = new float[n];
    float* result = new float[n];

    // Cargar datos de entrada
    generateRandomValues(vector1, n);
    generateRandomValues(vector2, n);

    double t_start = omp_get_wtime();

    // Procesamiento paralelo de la suma elemento a elemento
#pragma omp parallel for schedule(static, BLOCK_SIZE)
    for (int i = 0; i < n; ++i) {
        result[i] = vector1[i] + vector2[i];
    }

    double t_end = omp_get_wtime();

    // Mostrar una muestra de los arreglos
    std::cout << "Muestra de vector 1:\n";
    showSample(vector1);
    std::cout << "\n";

    std::cout << "Muestra de vector 2:\n";
    showSample(vector2);
    std::cout << "\n";

    std::cout << "Muestra del resultado (suma):\n";
    showSample(result);
    std::cout << "\n";

    std::cout << "Tiempo total de ejecucion: "
        << (t_end - t_start) << " segundos\n";

    delete[] vector1;
    delete[] vector2;
    delete[] result;

    return 0;
}
