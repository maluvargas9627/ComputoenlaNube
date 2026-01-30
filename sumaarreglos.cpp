#include <iostream>
#include <random>
#include <chrono>

constexpr int VISIBLE = 10;   // Cantidad de elementos que se mostrarán

// Despliega una muestra inicial del arreglo recibido
void displaySample(const float* data) {
    std::cout << "< ";
    for (int i = 0; i < VISIBLE; ++i) {
        std::cout << data[i];
        if (i != VISIBLE - 1) {
            std::cout << " ; ";
        }
    }
    std::cout << " >" << std::endl;
}

// Asigna valores aleatorios al arreglo
void initializeArray(float* data, int length) {
    std::mt19937 engine(static_cast<unsigned>(time(nullptr)));
    std::uniform_real_distribution<float> range(0.0f, 99.0f);

    for (int i = 0; i < length; ++i) {
        data[i] = range(engine);
    }
}

int main() {
    std::cout << "Proceso de suma secuencial de arreglos\n\n";

    int size;
    while (true) {
        std::cout << "Introduce el tamaño del arreglo [1000 - 100000]: ";
        std::cin >> size;

        if (size >= 1000 && size <= 100000) {
            break;
        }
        std::cout << "Valor fuera de rango. Intenta nuevamente.\n";
    }

    std::cout << "Dimension final del arreglo: " << size << "\n\n";

    float* first = new float[size];
    float* second = new float[size];
    float* output = new float[size];

    // Generación de datos de entrada
    initializeArray(first, size);
    initializeArray(second, size);

    // Inicio de medición de tiempo
    auto timeStart = std::chrono::steady_clock::now();

    // Operación secuencial elemento por elemento
    for (int i = 0; i < size; ++i) {
        output[i] = first[i] + second[i];
    }

    auto timeEnd = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = timeEnd - timeStart;

    // Mostrar resultados parciales
    std::cout << "Vista previa del primer arreglo:\n";
    displaySample(first);
    std::cout << "\n";

    std::cout << "Vista previa del segundo arreglo:\n";
    displaySample(second);
    std::cout << "\n";

    std::cout << "Vista previa del arreglo resultante:\n";
    displaySample(output);
    std::cout << "\n";

    std::cout << "Duracion total del calculo: "
        << elapsed.count() << " segundos\n";

    delete[] first;
    delete[] second;
    delete[] output;

    return 0;
}