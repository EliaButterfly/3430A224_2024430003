#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
using namespace std;

/* M: Matriz de pesos.
N: Número de vértices.
V: Lista de vértices.
S: Visitados (ya con distancia mínima).
VS: No visitados (resto).
D: Distancia mínima acumulada desde el origen.
v: Vértice actual (mínimo en D[] dentro de VS).
w: Vértice vecino de v.
dv + mvw < dw → actualizar.*/

// inicializa un vector de strings. recibe el vector como un puntero.
void inicializar_vector_caracter_string (string *vector, int n) {
    int col;
    for (col = 0; col < n; col++) {
        vector[col] = " ";
    }
}

// imprime un vector de strings. recibe el vector como un puntero.
void imprimir_vector_caracter_string(string *vector, int n) {
    cout << endl;
    for (int i = 0; i < n; i++) {
        cout << "vector[" << i << "]: " << vector[i] << " ";
    }
    cout << endl;
}

// inicializa matriz nxn. recibe puntero a la matriz.
void inicializar_matriz_enteros (int **matriz, int n) {
    for (int fila = 0; fila < n; fila++) {
        for (int col = 0; col < n; col++) {
            matriz[fila][col] = -1;
        }
    }
}

// imprime matriz (int**).
void imprimir_matriz_intptr(int **matriz, int n) {
    cout << endl;
    for (int fila = 0; fila < n; fila++) {
        for (int col = 0; col < n; col++) {
            cout << matriz[fila][col] << " ";
        }
        cout << endl;
    }
}

// ---------- Prototipos adaptados (sin macro N) ----------
void leer_nodos (char *vector, int n);
void inicializar_vector_D (int *D, int **M, int n);
void inicializar_vector_caracter (char *vector, int n);
void aplicar_dijkstra (char *V, char *S, char *VS, int *D, int **M, int n);
void actualizar_VS(char *V, char *S, char *VS, int n);
int buscar_indice_caracter(char *V, int n, char caracter);
void agrega_vertice_a_S(char *S, int n, char vertice);
int elegir_vertice(char *VS, int *D, char *V, int n);
void actualizar_pesos (int *D, char *VS, int **M, char *V, char v, int n);
int calcular_minimo(int dw, int dv, int mvw);
void imprimir_vector_caracter(char *vector, int n, const char *nombre);
void imprimir_vector_entero(int *vector, int n);
void imprimir_matriz(int **matriz, int n);
void imprimir_grafo(int **matriz, char *vector, int n);

// copia contenido inicial a D[] desde la matriz M[][].
void inicializar_vector_D (int *D, int **M, int n) {
    for (int col = 0; col < n; col++) {
        D[col] = M[0][col];
    }
}

// inicializa con espacios el arreglo de caracteres.
void inicializar_vector_caracter (char *vector, int n) {
    for (int col = 0; col < n; col++) {
        vector[col] = ' ';
    }
}

// aplica el algoritmo (lógica original del profe adaptada a punteros y n).
void aplicar_dijkstra (char *V, char *S, char *VS, int *D, int **M, int n) {
    int i;
    int v;

    // inicializar vector D[] segun datos de la matriz M[][] estado inicial.
    inicializar_vector_D(D, M, n);

    printf("---------Estados iniciales ---------------------------------------\n");
    imprimir_matriz(M, n);
    printf("\n");
    imprimir_vector_caracter(S, n, "S");
    imprimir_vector_caracter(VS, n, "VS");
    imprimir_vector_entero(D, n);
    printf("------------------------------------------------------------------\n\n");

    // agrega primer vértice.
    printf("> agrega primer valor V[0] a S[] y actualiza VS[]\n\n");
    agrega_vertice_a_S(S, n, V[0]);
    imprimir_vector_caracter(S, n, "S");
    //
    actualizar_VS(V, S, VS, n);
    imprimir_vector_caracter(VS, n, "VS");
    imprimir_vector_entero(D, n);

    //
    for (i = 1; i < n; i++) {
        printf("\n> elige vertice menor en VS[] según valores en D[]\n");
        printf("> lo agrega a S[] y actualiza VS[]\n");
        v = elegir_vertice(VS, D, V, n);

        agrega_vertice_a_S(S, n, v);
        imprimir_vector_caracter(S, n, "S");

        actualizar_VS(V, S, VS, n);
        imprimir_vector_caracter(VS, n, "VS");

        actualizar_pesos(D, VS, M, V, v, n);
        imprimir_vector_entero(D, n);
    }
}

// actualizar pesos (manteniendo calcular_minimo del profe)
void actualizar_pesos (int *D, char *VS, int **M, char *V, char v, int n) {
    int i = 0;
    int indice_w, indice_v;

    printf("\n> actualiza pesos en D[]\n");

    indice_v = buscar_indice_caracter(V, n, v);
    while (i < n && VS[i] != ' ') {
        if (VS[i] != v) {
            indice_w = buscar_indice_caracter(V, n, VS[i]);
            D[indice_w] = calcular_minimo(D[indice_w], D[indice_v], M[indice_v][indice_w]);
        }
        i++;
    }
}

// calcular_minimo igual al del profe (usa -1 como "infinito")
int calcular_minimo(int dw, int dv, int mvw) {
    int min = 0;

    if (dw == -1) {
        if (dv != -1 && mvw != -1)
            min = dv + mvw;
        else
            min = -1;
    } else {
        if (dv != -1 && mvw != -1) {
            if (dw <= (dv + mvw))
                min = dw;
            else
                min = (dv + mvw);
        } else
            min = dw;
    }

    printf("dw: %d dv: %d mvw: %d min: %d\n", dw, dv, mvw, min);
    return min;
}

// agrega vértice a S[].
void agrega_vertice_a_S(char *S, int n, char vertice) {
    for (int i = 0; i < n; i++) {
        if (S[i] == ' ') {
            S[i] = vertice;
            return;
        }
    }
}

// elige vértice con menor peso en VS[].
// busca su peso en D[]. Retorna el carácter del vértice (como hace el profe).
int elegir_vertice(char *VS, int *D, char *V, int n) {
    int i = 0;
    int menor = 0;
    int peso;
    char vertice = ' ';

    while (i < n && VS[i] != ' ') {
        int idx = buscar_indice_caracter(V, n, VS[i]);
        if (idx >= 0) peso = D[idx];
        else peso = -1;
        // descarta valores infinitos (-1) y 0.
        if ((peso != -1) && (peso != 0)) {
            if (vertice == ' ') {
                menor = peso;
                vertice = VS[i];
            } else {
                if (peso < menor) {
                    menor = peso;
                    vertice = VS[i];
                }
            }
        }
        i++;
    }

    printf("\nvertice: %c\n\n", vertice);
    // si vertice es ' ' devuelve -1 para indicar error; el profe devolvía char, aquí devolvemos su código
    if (vertice == ' ') return -1;
    return vertice;
}

// retorna el índice del caracter consultado.
int buscar_indice_caracter(char *V, int n, char caracter) {
    for (int i = 0; i < n; i++) {
        if (V[i] == caracter) return i;
    }
    return -1;
}

// busca la aparición de un caracter en un vector de caracteres.
int busca_caracter(char c, char *vector, int n) {
    for (int j = 0; j < n; j++) {
        if (c == vector[j]) {
            return 1; // TRUE equivalente
        }
    }
    return 0; // FALSE equivalente
}

// actualiza VS[] cada vez que se agrega un elemento a S[].
void actualizar_VS(char *V, char *S, char *VS, int n) {
    int j;
    int k = 0;

    inicializar_vector_caracter(VS, n);

    for (j = 0; j < n; j++) {
        if (!busca_caracter(V[j], S, n)) {
            VS[k] = V[j];
            k++;
        }
    }
}

// lee datos de los nodos (usa ASCII).
void leer_nodos (char *vector, int n) {
    int inicio = 97; // 'a'
    for (int i = 0; i < n; i++) {
        vector[i] = (char)(inicio + i);
    }
}

// imprime el contenido de un vector de caracteres (nombre incluido).
void imprimir_vector_caracter(char *vector, int n, const char *nomVector) {
    for (int i = 0; i < n; i++) {
        printf("%s[%d]: %c ", nomVector, i, vector[i]);
    }
    printf("\n");
}

// imprime vector entero D.
void imprimir_vector_entero(int *vector, int n) {
    for (int i = 0; i < n; i++) {
        printf("D[%d]: %d ", i, vector[i]);
    }
    printf("\n");
}

// imprime matriz (forma similar al profe)
void imprimir_matriz(int **matriz, int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("matriz[%d,%d]: %d ", i, j, matriz[i][j]);
        }
        printf("\n");
    }
}

// genera y muestra apartado de Graphviz (manteniendo estilo del profe pero para int** y n)
void imprimir_grafo(int **matriz, char *vector, int n) {
    int i, j;
    FILE *fp;

    fp = fopen("grafo.txt", "w");
    if (!fp) {
        perror("fopen");
        return;
    }
    fprintf(fp, "%s\n", "digraph G {");
    fprintf(fp, "%s\n", "graph [rankdir=LR]");
    fprintf(fp, "%s\n", "node [style=filled fillcolor=yellow];");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i != j) {
                if (matriz[i][j] > 0) {
                    fprintf(fp, "%c%s%c [label=%d];\n", vector[i], "->", vector[j], matriz[i][j]);
                }
            }
        }
    }

    fprintf(fp, "%s\n", "}");
    fclose(fp);

    // generar png si dot y eog están disponibles (igual que profe)
    system("dot -Tpng -ografo.png grafo.txt 2>/dev/null");
    system("eog grafo.png &");
}

// -------------------- main unificado (usa la lógica del profe, adaptada a n dinámico) --------------------
int main(int argc, char **argv) {
    if (argc < 2) {
        cout << "Uso: ./dijkstra n_nodos" << endl;
        return -1;
    }

    int n = atoi(argv[1]);
    if (n <= 2) {
        cout << "Error: n debe ser mayor que 2" << endl;
        return -1;
    }

    // reservar arreglos dinámicos (sin std::vector)
    string *Vs = new string[n]; // para las funciones string del profe (no usadas mucho)
    inicializar_vector_caracter_string(Vs, n);
    imprimir_vector_caracter_string(Vs, n);

    char *V = new char[n];
    char *S = new char[n];
    char *VS = new char[n];
    int *D = new int[n];

    // crear matriz dinámica int** (inicialmente se pone -1)
    int **M = new int*[n];
    for (int i = 0; i < n; i++) M[i] = new int[n];

    inicializar_matriz_enteros(M, n);
    imprimir_matriz_intptr(M, n);

    // pedir al usuario que ingrese la matriz o usar la de ejemplo (aquí pedimos entrada)
    cout << "Ingrese la matriz " << n << "x" << n << " (fila por fila). Use -1 para sin arista:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val;
            if (!(cin >> val)) {
                cerr << "Error leyendo matriz: entrada inválida\n";
                // liberar memoria
                for (int k = 0; k < n; k++) delete[] M[k];
                delete[] M;
                delete[] V; delete[] S; delete[] VS; delete[] D; delete[] Vs;
                return -1;
            }
            M[i][j] = val;
        }
    }

    // inicializaciones y ejecución de Dijkstra con las funciones del profe (adaptadas)
    inicializar_vector_caracter(V, n);
    inicializar_vector_caracter(S, n);
    inicializar_vector_caracter(VS, n);

    leer_nodos(V, n);

    aplicar_dijkstra(V, S, VS, D, M, n);

    imprimir_grafo(M, V, n);

    // liberar memoria
    for (int i = 0; i < n; i++) delete[] M[i];
    delete[] M;
    delete[] V; delete[] S; delete[] VS; delete[] D; delete[] Vs;

    return 0;
}
