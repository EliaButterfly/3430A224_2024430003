#include <iostream>
#include <cstdlib>  // atoi
using namespace std;

struct Pila {
    int MAX;           // capacidad maxima de la pila (dinamica)
    int TOPE;          // indice del ultimo contenedor
    int* datos;        // arreglo dinamico para almacenar IDs de contenedores
                       // uso de puntero para respetar MAX dinamico

    Pila() {
        MAX = 0; // al inicio 0, luego es el valor 'n' ingresado por el usuario en la terminal (contenedor)
        TOPE = 0; // al inicio pila vacia
        datos = nullptr; // inicializamos puntero, luego se asignara memoria dinamica para almacenar los contenedores
    }

    bool Pila_vacia() {
        return (TOPE == 0);
    }

    bool Pila_llena() {
        return (TOPE == MAX);
    }

    void Push(int DATO) {
        if (Pila_llena()) {
            cout << "Desbordamiento: pila llena\n";
            return;
        }
        TOPE++;
        datos[TOPE] = DATO; // agrega contenedor en el tope
        cout << "Agregado contenedor " << DATO << " a la pila\n";
    }

    int Pop() {
        if (Pila_vacia()) {
            cout << "Subdesbordamiento: pila vacía\n";
            return -1;
        }
        int DATO = datos[TOPE];
        TOPE--;
        return DATO;
    }

    void Mostrar() {
        if (Pila_vacia()) {
            cout << "(vacia)";
            return;
        }
        for (int i = 1; i <= TOPE; i++) {
            cout << datos[i] << " ";
        }
    }
};

struct Puerto {
    int num_pilas;
    Pila* pilas;  // arreglo dinamico de pilas segun 'm', ingresado por el usuario en la terminal

    Puerto(int n, int m) { // valores del usuario en ./puertoSeco n m
        num_pilas = m;
        pilas = new Pila[m];  // crear m pilas dinámicamente
        for (int i = 0; i < m; i++) {
            pilas[i].MAX = n;            // asignar capacidad máxima n a cada pila
            pilas[i].TOPE = 0;           // al inicio vacías
            pilas[i].datos = new int[n+1]; // arreglo dinámico para contenedores (1..n)
        }
    }

    void mostrar_estado() {
        cout << "Estado actual del puerto:\n";
        for (int i = 0; i < num_pilas; i++) { // recorrer pilas
            cout << "Pila " << i << ": "; 
            pilas[i].Mostrar();
            cout << "\n";
        }
    }

    void ingreso_manual(int id) {
        int pila_destino;
        while (true) {
            cout << "Ingrese número de pila destino (0 a " << num_pilas-1 << "): ";
            cin >> pila_destino;
            if (cin.fail() || pila_destino < 0 || pila_destino >= num_pilas) {
                cout << "Error: solo números válidos.\n";
                cin.clear();
                cin.ignore(10000,'\n');
            } else if (pilas[pila_destino].Pila_llena()) {
                cout << "Error: pila llena, elija otra.\n";
            } else {
                break;
            }
        }
        pilas[pila_destino].Push(id);
        cout << "Ingreso manual: contenedor " << id << " agregado a la pila " << pila_destino << "\n";
    }

    void ingreso_automatico(int id) {
        for (int i = 0; i < num_pilas; i++) {
            if (!pilas[i].Pila_llena()) {
                pilas[i].Push(id);
                cout << "Ingreso automático: contenedor " << id << " agregado a la pila " << i << "\n";
                return;
            }
        }
        cout << "Error: todas las pilas están llenas.\n";
    }

    void retirar_contenedor(int id) {
        int pila_origen = -1, posicion = -1;
        for (int i = 0; i < num_pilas; i++) {
            for (int j = 1; j <= pilas[i].TOPE; j++) {
                if (pilas[i].datos[j] == id) {
                    pila_origen = i;
                    posicion = j;
                    break;
                }
            }
            if (pila_origen != -1) break;
        }

        if (pila_origen == -1) {
            cout << "Contenedor " << id << " no encontrado.\n";
            return;
        }

        //los contenedores encima se mueven a otras pilas libres
        while (pilas[pila_origen].TOPE > posicion-1) {
            int movido = pilas[pila_origen].Pop();
            if (movido != id) {
                bool movido_ok = false;
                for (int k = 0; k < num_pilas; k++) {
                    if (k != pila_origen && !pilas[k].Pila_llena()) {
                        pilas[k].Push(movido);
                        cout << "Moviendo contenedor " << movido << " a pila " << k << "\n";
                        movido_ok = true;
                        break;
                    }
                }
                if (!movido_ok) {
                    cout << "Error: no hay espacio en otras pilas para mover contenedor " << movido << "\n";
                    pilas[pila_origen].Push(movido);
                    return;
                }
            }
        }

        cout << "Contenedor " << id << " retirado exitosamente de la pila " << pila_origen << "\n";
    }

    ~Puerto() {
        for (int i = 0; i < num_pilas; i++) {
            delete[] pilas[i].datos; // liberar memoria de cada pila
        }
        delete[] pilas; // liberar arreglo de pilas
    }
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Uso correcto: ./puertoSeco <n> <m>\n";
        return 1;
    }

    int n = atoi(argv[1]); // máximo de contenedores por pila
    int m = atoi(argv[2]); // cantidad de pilas
    if (n <= 0 || n > 100 || m <= 0 || m > 100) {
        cout << "Error: n y m deben estar entre 1 y 100.\n";
        return 1;
    }

    Puerto puerto(n,m); // inicialización dinámica según argumentos
    int opcion, id;

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Ingreso manual\n";
        cout << "2. Ingreso automatico\n";
        cout << "3. Retirar contenedor\n";
        cout << "4. Mostrar estado\n";
        cout << "5. Salir\n";
        cout << "Seleccione opcion: ";
        cin >> opcion;

        if (cin.fail()) {  // validar solo números
            cout << "Error: ingrese solo números enteros.\n";
            cin.clear();
            cin.ignore(10000,'\n');
            continue;
        }

        switch(opcion) {
            case 1:
                cout << "Ingrese ID del contenedor: ";
                cin >> id;
                if (cin.fail()) {
                    cout << "Error: solo números enteros.\n";
                    cin.clear();
                    cin.ignore(10000,'\n');
                    break;
                }
                puerto.ingreso_manual(id);
                break;
            case 2:
                cout << "Ingrese ID del contenedor: ";
                cin >> id;
                if (cin.fail()) {
                    cout << "Error: solo números enteros.\n";
                    cin.clear();
                    cin.ignore(10000,'\n');
                    break;
                }
                puerto.ingreso_automatico(id);
                break;
            case 3:
                cout << "Ingrese ID del contenedor a retirar: ";
                cin >> id;
                if (cin.fail()) {
                    cout << "Error: solo números enteros.\n";
                    cin.clear();
                    cin.ignore(10000,'\n');
                    break;
                }
                puerto.retirar_contenedor(id);
                break;
            case 4:
                puerto.mostrar_estado();
                break;
            case 5:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }

    } while(opcion != 5);

    return 0;
}

