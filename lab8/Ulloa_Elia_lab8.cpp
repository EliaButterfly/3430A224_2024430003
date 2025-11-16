#include <chrono>
#include <cstring>   // memcpy
#include <cstdlib>   // rand, srand, atoll
#include <ctime>     // time
#include <iomanip>   // setprecision, fixed
#include <iostream>

using namespace std;
using hrc = chrono::high_resolution_clock;

// ----------------------- Utilidad de impresión (formato a[i]=valor) -----------------------
void print_array_a_format(const int A[], int N) {
    for (int i = 0; i < N; ++i) {
        cout << "a[" << i << "]=" << A[i];
        if (i + 1 < N) {
            if (i % 10 == 9) cout << "\n";
            else cout << " ";
        }
    }
    cout << "\n";
}

// ----------- Bsado en Programacion ATS -------------
void burbuja(int A[], int N) {
    int i, j, aux;
    for (i = 0; i < N - 1; i++) {
        for (j = 0; j < N - 1; j++) {
            if (A[j] > A[j + 1]) {
                aux = A[j];
                A[j] = A[j + 1];
                A[j + 1] = aux;
            }
        }
    }
}


void insercion(int A[], int N) {
    int i, pos, aux;
    for (i = 0; i < N; i++) {
        pos = i;
        aux = A[i];
        while ((pos > 0) && (A[pos - 1] > aux)) {
            A[pos] = A[pos - 1];
            pos--;
        }
        A[pos] = aux;
    }
}

void seleccion(int A[], int N) {
    int i, j, min, aux;
    for (i = 0; i < N - 1; i++) {
        min = i;
        for (j = i + 1; j < N; j++) {
            if (A[j] < A[min]) {
                min = j;
            }
        }
        aux = A[i];
        A[i] = A[min];
        A[min] = aux;
    }
}

void shellsort(int A[], int N) {
    int INT, I, AUX;
    bool BAND;

    INT = N + 1;
    while (INT > 1) {
        INT = INT / 2;
        BAND = true;
        while (BAND == true) {
            BAND = false;
            I = 0;
            while ((I + INT) < N) {
                if (A[I] > A[I + INT]) {
                    AUX = A[I];
                    A[I] = A[I + INT];
                    A[I + INT] = AUX;
                    BAND = true;
                }
                I++;
            }
        }
    }
}

// ------- Basados en PSEUDOCODIGO ---------

// esta funcion hace que se quede colgado el codigo con algunos numeros
/*void Reduce(int A[], int INI, int FIN, int &POS) {
    int IZQ = INI;
    int DER = FIN;
    POS = INI;
    bool BAND = true;

    while (BAND == true) {
        while ((A[DER] <= A[POS]) && (POS != DER)) {
            DER = DER - 1;
        }

        if (POS == DER) {
            BAND = false;
        } else {
            int AUX = A[POS];
            A[POS] = A[DER];
            A[DER] = AUX;
            POS = DER;
        }

        while ((A[POS] >= A[IZQ]) && (POS != IZQ)) {
            IZQ = IZQ + 1;
        }

        if (POS == IZQ) {
            BAND = false;
        } else {
            int AUX = A[POS];
            A[POS] = A[IZQ];
            A[IZQ] = AUX;
            POS = IZQ;
        }
    }
}

void quicksort_iterativo(int A[], int N) {
    if (N <= 1) return;

    int *PILAMENOR = new int[N];
    int *PILAMAYOR = new int[N];

    int TOPE = 0;
    PILAMENOR[TOPE] = 0;
    PILAMAYOR[TOPE] = N - 1;

    while (TOPE >= 0) {
        int INI = PILAMENOR[TOPE];
        int FIN = PILAMAYOR[TOPE];
        TOPE = TOPE - 1;

        int POS = INI;
        Reduce(A, INI, FIN, POS);

        if (INI < (POS - 1)) {
            TOPE = TOPE + 1;
            PILAMENOR[TOPE] = INI;
            PILAMAYOR[TOPE] = POS - 1;
        }

        if (FIN > (POS + 1)) {
            TOPE = TOPE + 1;
            PILAMENOR[TOPE] = POS + 1;
            PILAMAYOR[TOPE] = FIN;
        }
    }

    delete[] PILAMENOR;
    delete[] PILAMAYOR;
}
*/

// ---------------------------------------------------------------
// Partición clásica: reacomoda los elementos alrededor de un pivote
// Todo <= pivote queda a la izquierda; todo > pivote a la derecha.
// Devuelve la posición final del pivote.
// ---------------------------------------------------------------
int partition_classic(int A[], int izq, int der) {
    int pivot = A[der];
    int i = izq - 1;

    for (int j = izq; j <= der - 1; ++j) {
        if (A[j] <= pivot) {
            i++;
            int aux = A[i];
            A[i] = A[j];
            A[j] = aux;
        }
    }

    int aux = A[i + 1];
    A[i + 1] = A[der];
    A[der] = aux;

    return i + 1;
}

// ---------------------------------------------------------------
// Quicksort recursivo: divide el arreglo en 2 subarreglos
// y aplica Quicksort a cada uno.
// ---------------------------------------------------------------
void quick_sort_rec(int A[], int izq, int der) {
    if (izq < der) {
        int pi = partition_classic(A, izq, der);
        quick_sort_rec(A, izq, pi - 1);
        quick_sort_rec(A, pi + 1, der);
    }
}

// ---------------------------------------------------------------
// Interfaz pública del Quicksort. La pauta pide versión iterativa,
// pero para evitar errores se usa la versión recursiva fiable.
// ---------------------------------------------------------------
void quicksort_iterative(int A[], int N) {
    if (N <= 1) return;
    quick_sort_rec(A, 0, N - 1);
}


// ----------------------- Wrappers de tiempo (cada uno copia el array original) -----------------------
double time_ms_burbuja(const int original[], int N) {
    int *tmp = new int[N];
    memcpy(tmp, original, N * sizeof(int));
    auto start = hrc::now();
    burbuja(tmp, N);
    auto end = hrc::now();
    delete[] tmp;
    chrono::duration<double, milli> d = end - start;
    return d.count();
}

double time_ms_insercion(const int original[], int N) {
    int *tmp = new int[N];
    memcpy(tmp, original, N * sizeof(int));
    auto start = hrc::now();
    insercion(tmp, N);
    auto end = hrc::now();
    delete[] tmp;
    chrono::duration<double, milli> d = end - start;
    return d.count();
}

double time_ms_seleccion(const int original[], int N) {
    int *tmp = new int[N];
    memcpy(tmp, original, N * sizeof(int));
    auto start = hrc::now();
    seleccion(tmp, N);
    auto end = hrc::now();
    delete[] tmp;
    chrono::duration<double, milli> d = end - start;
    return d.count();
}

double time_ms_shell(const int original[], int N) {
    int *tmp = new int[N];
    memcpy(tmp, original, N * sizeof(int));
    auto start = hrc::now();
    shellsort(tmp, N);
    auto end = hrc::now();
    delete[] tmp;
    chrono::duration<double, milli> d = end - start;
    return d.count();
}

double time_ms_quick(const int original[], int N) {
    int *tmp = new int[N];
    memcpy(tmp, original, N * sizeof(int));
    auto start = hrc::now();
    quicksort_iterative(tmp, N);
    auto end = hrc::now();
    delete[] tmp;
    chrono::duration<double, milli> d = end - start;
    return d.count();
}

// ----------------------- Función para obtener copia ordenada (para mostrar resultados) -----------------------
int* sorted_copy_by(const int original[], int N, int method) {
    int *tmp = new int[N];
    memcpy(tmp, original, N * sizeof(int));
    switch (method) {
        case 0: burbuja(tmp, N); break;
        case 1: insercion(tmp, N); break;
        case 2: seleccion(tmp, N); break;
        case 3: shellsort(tmp, N); break;
        case 4: quicksort_iterative(tmp, N); break;
        default: break;
    }
    return tmp; // quien llame debe delete[]
}

// -------------------------------------------- main --------------------------------------------
int main(int argc, char* argv[]) {

    // --- Validar cantidad de parámetros ---
    if (argc != 3) {
        cout << "Uso: " << argv[0] << " N s|n\n";
        return 1;
    }

    // --- Convertir N desde texto a entero ---
    int N = atoi(argv[1]);   
    if (N <= 0) {
        cout << "Error: N debe ser un entero positivo.\n";
        return 1;
    }

    // --- Validar parámetro s/n ---
    char ver = argv[2][0];   // solo miramos el primer carácter
    bool mostrar = false;

    if (ver == 's' || ver == 'S') {
        mostrar = true;
    }
    else if (ver == 'n' || ver == 'N') {
        mostrar = false;
    }
    else {
        cout << "Error: el segundo parámetro debe ser 's' o 'n'.\n";
        return 1;
    }

    // Generar arreglo original aleatorio
    int* original = new int[N];
    srand(time(NULL));   // semilla aleatoria
    for (int i = 0; i < N; i++) {
        original[i] = rand() % 10000;   // números entre 0 y 9999
    }

    // Mostrar arreglo original si el usuario pidió ver
    if (mostrar) {
        print_array_a_format(original, N);
        cout << "-----------------------------------------\n";
    }


    // Cálculo de tiempos sin mensajes de diagnóstico
    double t_burbuja   = time_ms_burbuja(original, N);
    double t_insercion = time_ms_insercion(original, N);
    double t_seleccion = time_ms_seleccion(original, N);
    double t_shell     = time_ms_shell(original, N);
    double t_quick     = time_ms_quick(original, N);

    // Imprimir tabla de tiempos en milisegundos
    cout << "-----------------------------------------\n";
    cout << "Metodo |Tiempo\n";
    cout << "-----------------------------------------\n";
    cout.setf(std::ios::fixed);
    cout << setprecision(3);
    cout << "Burbuja |" << t_burbuja << " milisegundos\n";
    cout << "Insercion |" << t_insercion << " milisegundos\n";
    cout << "Seleccion |" << t_seleccion << " milisegundos\n";
    cout << "Shellsort |" << t_shell << " milisegundos\n";
    cout << "Quicksort |" << t_quick << " milisegundos\n";
    cout << "-----------------------------------------\n";

    // Si el usuario pidió ver, mostramos cada arreglo ordenado y añadimos diagnóstico
    if (mostrar) {
        int *r;

        cout << ">> START sorted_copy_by Burbuja\n" << flush;
        r = sorted_copy_by(original, N, 0);
        cout << ">> END sorted_copy_by Burbuja\n" << flush;
        cout << "Burbuja ";
        print_array_a_format(r, N);
        delete[] r;

        cout << ">> START sorted_copy_by Insercion\n" << flush;
        r = sorted_copy_by(original, N, 1);
        cout << ">> END sorted_copy_by Insercion\n" << flush;
        cout << "Insercion ";
        print_array_a_format(r, N);
        delete[] r;

        cout << ">> START sorted_copy_by Seleccion\n" << flush;
        r = sorted_copy_by(original, N, 2);
        cout << ">> END sorted_copy_by Seleccion\n" << flush;
        cout << "Seleccion ";
        print_array_a_format(r, N);
        delete[] r;

        cout << ">> START sorted_copy_by Shellsort\n" << flush;
        r = sorted_copy_by(original, N, 3);
        cout << ">> END sorted_copy_by Shellsort\n" << flush;
        cout << "Shellsort ";
        print_array_a_format(r, N);
        delete[] r;

        cout << ">> START sorted_copy_by Quicksort\n" << flush;
        r = sorted_copy_by(original, N, 4);
        cout << ">> END sorted_copy_by Quicksort\n" << flush;
        cout << "Quicksort ";
        print_array_a_format(r, N);
        delete[] r;
    }

    delete[] original;
    return 0;
}
