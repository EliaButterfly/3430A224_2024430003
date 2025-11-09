#include <fstream>
#include <iostream>
#include <queue>
#include <cstdlib>
#include <climits>

using namespace std;

/* Convenciones:
   - matriz[i][j] == -1  -> no hay arista entre i y j
   - matriz[i][i] == 0   -> diagonal (nodo a sí mismo)

   Prim busca un MST, que es un arbol abarcador minimo (grafo no dirijido con los costos menores y sin ciclos)
*/


struct Grafo {
    int numVertices;
    int **matriz; // matriz de adyacencia dinámica

    // constructor: reserva la matriz y la inicializa con -1 en no-diagonal y 0 en diagonal
    Grafo(int n) : numVertices(n) {
        matriz = new int*[numVertices];
        for (int i = 0; i < numVertices; ++i) {
            matriz[i] = new int[numVertices];
        }
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (i == j) matriz[i][j] = 0;
                else matriz[i][j] = -1;
            }
        }
    }

    void liberarMemoria() {
        if (!matriz) return;
        for (int i = 0; i < numVertices; ++i) {
            delete[] matriz[i];
            matriz[i] = nullptr;
        }
        delete[] matriz;
        matriz = nullptr;
    }

    // ingresar peso; peso == -1 => no arista; peso >= 0 => arista
    void ingresarPeso(int i, int j, int peso) {
        if (i < 0 || i >= numVertices || j < 0 || j >= numVertices) return;
        if (peso < -1) {
            cout << "Peso inválido (debe ser -1 o >= 0). No se aplicó la modificación.\n";
            return;
        }
        matriz[i][j] = peso;
        matriz[j][i] = peso; // grafo no dirigido -> simetría
    }

    // imprimir matriz en formato legible (muestra -1 para "no arista")
    void mostrarMatriz() {
        cout << "\nMatriz de adyacencia actual:\n";
        cout << "   ";
        for (int i = 0; i < numVertices; i++) {
            cout << (char)('a' + i) << "  ";
        }
        cout << "\n";

        for (int i = 0; i < numVertices; i++) {
            cout << (char)('a' + i) << "  ";
            for (int j = 0; j < numVertices; j++) {
                if (matriz[i][j] == -1) cout << "-1 ";
                else cout << matriz[i][j] << "  ";
            }
            cout << "\n";
        }
    }

    // genera archivo .dot con el grafo original
    void generarGraphvizOriginal() {
        ofstream file("grafo_original.dot");
        file << "graph G {\n";
        file << "graph [rankdir=LR]\n";
        file << "node [style=filled fillcolor=springgreen];\n";

        for (int i = 0; i < numVertices; i++) {
            for (int j = i + 1; j < numVertices; j++) {
                if (matriz[i][j] != -1) {
                    file << (char)('a' + i) << " -- " << (char)('a' + j);
                    file << " [label=" << matriz[i][j] << "];\n";
                }
            }
        }
        file << "}\n";
        file.close();
    }

    // Prim usando punteros dinámicos
    void prim() {
        bool *visitado = new bool[numVertices];
        int *padre = new int[numVertices];
        int *clave = new int[numVertices];

        // inicializar arrays
        for (int i = 0; i < numVertices; ++i) {
            visitado[i] = false;
            padre[i] = -1;
            clave[i] = INT_MAX;
        }
        clave[0] = 0; // arrancamos en el nodo 0

        cout << "\nConjunto L durante la ejecución:\n";

        for (int iter = 0; iter < numVertices - 1; ++iter) {
            int minimo = INT_MAX;
            int u = -1;
            for (int v = 0; v < numVertices; ++v) {
                if (!visitado[v] && clave[v] < minimo) {
                    minimo = clave[v];
                    u = v;
                }
            }

            if (u == -1) {
                cout << "No se pudo elegir un vértice (componentes desconexas)\n";
                break;
            }

            visitado[u] = true;

            // imprimir L (conjunto de visitados)
            cout << "L = { ";
            for (int j = 0; j < numVertices; ++j) {
                if (visitado[j]) cout << (char)('a' + j) << " ";
            }
            cout << "}\n";

            // relajar aristas desde u
            for (int v = 0; v < numVertices; ++v) {
                if (matriz[u][v] != -1 && !visitado[v] && matriz[u][v] < clave[v]) {
                    padre[v] = u;
                    clave[v] = matriz[u][v];
                }
            }
        }

        // imprimir aristas del MST y costo total
        cout << "\nAristas del MST:\n";
        int costoTotal = 0;
        for (int i = 1; i < numVertices; ++i) {
            if (padre[i] != -1) {
                cout << (char)('a' + padre[i]) << " -- " << (char)('a' + i)
                     << " [peso=" << matriz[padre[i]][i] << "]\n";
                if (matriz[padre[i]][i] != -1) costoTotal += matriz[padre[i]][i];
            } else {
                cout << "Vertice " << (char)('a' + i) << " sin padre (no alcanzable)\n";
            }
        }
        cout << "Costo total MST: " << costoTotal << "\n";

        // generar archivo dot del resultado
        generarGraphvizResultado(padre);

        // liberar memoria
        delete[] visitado;
        delete[] padre;
        delete[] clave;
    }

    // genera archivo .dot con las aristas del MST a partir de padre[]
    void generarGraphvizResultado(const int *padre) {
        ofstream file("grafo_resultado.dot");
        file << "graph G {\n";
        file << "graph [rankdir=LR]\n";
        file << "node [style=filled fillcolor=springgreen];\n";

        for (int i = 1; i < numVertices; ++i) {
            if (padre[i] != -1 && matriz[padre[i]][i] != -1) {
                file << (char)('a' + padre[i]) << " -- " << (char)('a' + i);
                file << " [label=" << matriz[padre[i]][i] << "];\n";
            }
        }

        file << "}\n";
        file.close();
    }

    // comprobar si el grafo es conexo usando BFS (requisito para que exista MST)
    bool esConexo() {
        bool *vis = new bool[numVertices];
        for (int i = 0; i < numVertices; ++i) vis[i] = false;

        queue<int> q;
        int cont = 0;
        q.push(0);
        vis[0] = true;
        ++cont;

        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v = 0; v < numVertices; ++v) {
                if (matriz[u][v] != -1 && !vis[v]) {
                    vis[v] = true;
                    q.push(v);
                    ++cont;
                }
            }
        }

        delete[] vis;
        return (cont == numVertices);
    }

    // cargar la matriz completa desde stdin (fila por fila). Usa -1 para "sin arista"
    void leerMatrizCompleta() {
        cout << "Ingrese la matriz " << numVertices << "x" << numVertices << " (fila por fila).\n";
        cout << "Use -1 para indicar que no hay arista entre dos nodos.\n";
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                int w;
                cin >> w;
                if (i == j) {
                    matriz[i][j] = 0;
                } else {
                    if (w < -1) {
                        cout << "Entrada inválida (peso < -1). Se establece como -1 (sin arista).\n";
                        matriz[i][j] = -1;
                    } else {
                        matriz[i][j] = w;
                    }
                }
            }
        }
        // asegurar simetría: copia valores a la posición simétrica
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (i != j && matriz[i][j] != matriz[j][i]) {
                    matriz[j][i] = matriz[i][j];
                }
            }
        }
    }
};

int main(int argc, char **argv) {
    if (argc < 2) {
        cout << "Uso: " << argv[0] << " N\n";
        cout << "Donde N es el número de nodos (N > 2)\n";
        return 1;
    }

    int N = atoi(argv[1]);
    if (N <= 2) {
        cout << "El número de nodos debe ser mayor a 2" << endl;
        return 1;
    }

    Grafo g(N);
    int opcion;

    while (true) {
        cout << "\n    ======= MENÚ =========       \n";
        cout << "1. Ingresar peso entre dos nodos\n";
        cout << "2. Mostrar matriz actual\n";
        cout << "3. Ingresar matriz completa (fila por fila)\n";
        cout << "4. Ejecutar algoritmo de Prim\n";
        cout << "5. Salir\n";
        cout << "   Ingrese su opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1: {
                char nodo1, nodo2;
                int peso;
                cout << "Ingrese primer nodo (a-" << (char)('a' + N - 1) << "): ";
                cin >> nodo1;
                cout << "Ingrese segundo nodo (a-" << (char)('a' + N - 1) << "): ";
                cin >> nodo2;
                cout << "Ingrese peso de la conexión (-1 para no arista): ";
                cin >> peso;

                if (nodo1 < 'a' || nodo1 >= 'a' + N || nodo2 < 'a' || nodo2 >= 'a' + N) {
                    cout << "Nodos inválidos!\n";
                    break;
                }

                if (peso < -1) {
                    cout << "Peso inválido. Debe ser -1 o un entero >= 0.\n";
                    break;
                }

                g.ingresarPeso(nodo1 - 'a', nodo2 - 'a', peso);
                break;
            }
            case 2:
                g.mostrarMatriz();
                break;
            case 3:
                g.leerMatrizCompleta();
                cout << "Matriz cargada.\n";
                break;
            case 4: {
                if (!g.esConexo()) {
                    cout << "Error: El grafo debe ser conexo para ejecutar Prim (use leer matriz completa o ingrese aristas)\n";
                    break;
                }
                g.generarGraphvizOriginal();
                g.prim();

                // generar PNG si dot está instalado (silencia errores)
                system("dot -Tpng grafo_original.dot -o grafo_original.png 2>/dev/null");
                system("dot -Tpng grafo_resultado.dot -o grafo_resultado.png 2>/dev/null");
                // abrir imágenes si eog está disponible (no crítico)
                system("eog grafo_original.png & 2>/dev/null");
                system("eog grafo_resultado.png & 2>/dev/null");

                cout << "\nSe han generado las imágenes (si dot está instalado): grafo_original.png y grafo_resultado.png\n";
                break;
            }
            case 5:
                g.liberarMemoria();   // libera la memoria del grafo (porque NO usamos destructor)
                return 0;

            default:
                cout << "Opción inválida\n";
        }
    }

    return 0;
}
