#include <iostream>
#include <cctype>   // toupper

using namespace std;

const int TAM = 20;

// ───────────────────────────────
// Nodo para Encadenamiento
// ───────────────────────────────
struct Nodo {
    int dato;
    Nodo* sig;
};

// ───────────────────────────────
// Funciones Hash
// ───────────────────────────────
int funcion_hash(int valor) {
    return valor % TAM;
}

// Segunda función hash para doble direccionamiento
int segunda_funcion_hash(int key) {
    return 7 - (key % 7);
}

// ───────────────────────────────
// Inicialización e impresión
// ───────────────────────────────
void inicializar_tabla(int tabla[]) {
    for (int i = 0; i < TAM; i++)
        tabla[i] = -1;
}

void imprimir_tabla(int tabla[]) {
    cout << "\nTabla Hash:\n";
    for (int i = 0; i < TAM; i++)
        cout << "[" << i << "] = " << tabla[i] << endl;
    cout << endl;
}

void inicializar_encadenamiento(Nodo* tabla[]) {
    for (int i = 0; i < TAM; i++)
        tabla[i] = nullptr;
}

// ───────────────────────────────
// Prueba Lineal
// ───────────────────────────────
void insercion_Lineal(int tabla[], int valor) {
    int pos = funcion_hash(valor);
    int original = pos;
    int desplazamientos = 0;

    while (tabla[pos] != -1) {
        desplazamientos++;
        pos = (pos + 1) % TAM;
        if (pos == original) {
            cout << "Tabla llena\n";
            return;
        }
    }

    if (desplazamientos > 0)
        cout << "Colisión en " << original
             << ", desplazamiento final: " << pos << endl;

    tabla[pos] = valor;
    imprimir_tabla(tabla);
}

void busqueda_Lineal(int tabla[], int valor) {
    int pos = funcion_hash(valor);
    int original = pos;
    int pasos = 0;

    while (tabla[pos] != -1) {
        if (tabla[pos] == valor) {
            if (pasos > 0)
                cout << "Colisión previa en búsqueda, desplazamiento final: "
                     << pos << endl;

            cout << "Elemento " << valor
                 << " encontrado en la posición " << pos
                 << " después de " << pasos << " desplazamientos.\n";
            return;
        }
        pos = (pos + 1) % TAM;
        pasos++;
        if (pos == original) break;
    }

    cout << "Elemento no encontrado\n";
}

// ───────────────────────────────
// Prueba Cuadrática
// ───────────────────────────────
void insercion_Cuadratica(int tabla[], int valor) {
    int original = funcion_hash(valor);
    int pos = original;
    int i = 1;

    while (tabla[pos] != -1) {
        pos = (original + i * i) % TAM;
        i++;
        if (i == TAM) {
            cout << "Tabla llena\n";
            return;
        }
    }

    if (i > 1)
        cout << "Colisión en " << original
             << ", desplazamiento final: " << pos << endl;

    tabla[pos] = valor;
    imprimir_tabla(tabla);
}

void busqueda_Cuadratica(int tabla[], int valor) {
    int original = funcion_hash(valor);

    for (int i = 0; i < TAM; i++) {
        int pos = (original + i * i) % TAM;

        if (tabla[pos] == valor) {
            if (i > 0)
                cout << "Colisión previa en búsqueda, desplazamiento final: "
                     << pos << endl;

            cout << "Elemento " << valor
                 << " encontrado en la posición " << pos
                 << " después de " << i << " intentos.\n";
            return;
        }

        if (tabla[pos] == -1) break;
    }

    cout << "Elemento no encontrado\n";
}

// ───────────────────────────────
// Doble Hash
// ───────────────────────────────
void insertar_Doble_Hash(int tabla[], int valor) {
    int original = funcion_hash(valor);
    int paso = segunda_funcion_hash(valor);
    int pos = original;
    int i = 0;

    while (tabla[pos] != -1) {
        i++;
        pos = (original + i * paso) % TAM;
        if (i == TAM) {
            cout << "Tabla llena\n";
            return;
        }
    }

    if (i > 0)
        cout << "Colisión en " << original
             << ", desplazamiento final: " << pos << endl;

    tabla[pos] = valor;
    imprimir_tabla(tabla);
}

void busqueda_doble_hash(int tabla[], int valor) {
    int original = funcion_hash(valor);
    int paso = segunda_funcion_hash(valor);

    for (int i = 0; i < TAM; i++) {
        int pos = (original + i * paso) % TAM;

        if (tabla[pos] == valor) {
            if (i > 0)
                cout << "Colisión previa en búsqueda, desplazamiento final: "
                     << pos << endl;

            cout << "Elemento " << valor
                 << " encontrado en la posición " << pos
                 << " después de " << i << " intentos.\n";
            return;
        }

        if (tabla[pos] == -1) break;
    }

    cout << "Elemento no encontrado\n";
}

// ───────────────────────────────
// Encadenamiento con nodos
// ───────────────────────────────
void insertar_Encadenado(Nodo* tabla[], int valor) {
    int pos = funcion_hash(valor);

    Nodo* nuevo = new Nodo{valor, nullptr};

    if (tabla[pos] == nullptr) {
        tabla[pos] = nuevo;
    
    } else {
        cout << "Colisión en la posición " << pos << " (insertando al inicio de la lista)\n";
        nuevo->sig = tabla[pos]; // El nuevo nodo apunta al nodo actual
        tabla[pos] = nuevo;      // El inicio de la tabla apunta al nuevo nodo
    }
    cout << "\nTabla Hash (Encadenamiento):\n";
    for (int i = 0; i < TAM; i++) {
        cout << "[" << i << "] -> ";
        Nodo* temp = tabla[i];
        while (temp != nullptr) {
            cout << temp->dato << " -> ";
            temp = temp->sig;
        }
        cout << "NULL\n";
    }
}

void busqueda_Encadenado(Nodo* tabla[], int valor) {
    int pos = funcion_hash(valor);
    Nodo* aux = tabla[pos];
    int pasos = 0;

    while (aux != nullptr) {
        if (aux->dato == valor) {
            if (pasos > 0)
                cout << "Colisión previa en búsqueda (encadenamiento)\n";

            cout << "Elemento " << valor
                 << " encontrado en la posición " << pos
                 << " después de " << pasos << " desplazamientos.\n";
            return;
        }
        aux = aux->sig;
        pasos++;
    }

    cout << "Elemento no encontrado\n";
}

// ───────────────────────────────
// MAIN
// ───────────────────────────────
int main(int argc, char** argv) {
    int hashTabla[TAM];
    Nodo* tablaEncadenada[TAM];

    inicializar_tabla(hashTabla);
    inicializar_encadenamiento(tablaEncadenada);

    // Validación de argumento de ejecución
    if (argc != 2) {
        cout << "Uso correcto: ./hash {L|C|D|E}\n";
        return 1;
    }

    char opcion = toupper(argv[1][0]);
    if (opcion != 'L' && opcion != 'C' && opcion != 'D' && opcion != 'E') {
        cout << "Método inválido. Use {L|C|D|E}\n";
        return 1;
    }

    // Registros entregados por la pauta
    int claves_iniciales[] = {
        23, 42, 5, 66, 14, 43, 59, 81,
        37, 49, 28, 55, 94, 80, 64
    };

    // Carga automática inicial
    for (int valor : claves_iniciales) {
        switch (opcion) {
            case 'L': insercion_Lineal(hashTabla, valor); break;
            case 'C': insercion_Cuadratica(hashTabla, valor); break;
            case 'D': insertar_Doble_Hash(hashTabla, valor); break;
            case 'E': insertar_Encadenado(tablaEncadenada, valor); break;
        }
    }

    // Menú interactivo
    while (true) {
        int op, valor;
        cout << "\n1. Ingresar\n2. Buscar\n3. Salir\n";
        cin >> op;

        if (op == 3) break;

        cout << "Ingrese valor: ";
        cin >> valor;

        switch (opcion) {
            case 'L': (op == 1) ? insercion_Lineal(hashTabla, valor)
                               : busqueda_Lineal(hashTabla, valor); break;
            case 'C': (op == 1) ? insercion_Cuadratica(hashTabla, valor)
                               : busqueda_Cuadratica(hashTabla, valor); break;
            case 'D': (op == 1) ? insertar_Doble_Hash(hashTabla, valor)
                               : busqueda_doble_hash(hashTabla, valor); break;
            case 'E': (op == 1) ? insertar_Encadenado(tablaEncadenada, valor)
                               : busqueda_Encadenado(tablaEncadenada, valor); break;
        }
    }

    return 0;
}
