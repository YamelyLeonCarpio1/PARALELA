#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <omp.h> // Solo si quieres usar OpenMP

using namespace std;
using namespace chrono;

int main(int argc, char* argv[]) {
    int n = 1000; // Tamaño por defecto
    if (argc > 1) n = atoi(argv[1]);

    // Inicializar matrices
    vector<vector<int>> A(n, vector<int>(n));
    vector<vector<int>> B(n, vector<int>(n));
    vector<vector<int>> C(n, vector<int>(n));

    // RNG: enteros 1..10
    mt19937 rng(high_resolution_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist(1, 10);

    // Llenado aleatorio
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            A[i][j] = dist(rng);
            B[i][j] = dist(rng);
        }

    // Transponer B para mejorar localidad
    vector<vector<int>> Bt(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            Bt[j][i] = B[i][j];

    // Medir tiempo
    auto start = high_resolution_clock::now();

    // Multiplicación de matrices
    #pragma omp parallel for // Puedes quitar esta línea si no usas OpenMP
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            int sum = 0;
            for (int k = 0; k < n; ++k)
                sum += A[i][k] * Bt[j][k];
            C[i][j] = sum;
        }

    auto end = high_resolution_clock::now();
    double ms = duration<double, milli>(end - start).count();

    // Calcular checksum
    long long checksum = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            checksum += C[i][j];

    // Mostrar resultados
    cout << "Tiempo ejecucion: " << ms << " ms\n";
    cout << "Checksum: " << checksum << endl;

    return 0;
}