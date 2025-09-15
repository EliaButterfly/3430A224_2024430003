#include <iostream>
using namespace std;

struct Pila {
    int MAX;          // Capacidad lógica (<= 100)
    int TOPE;         // 0 => vacía; 1..MAX => elementos
    int datos[100];   // Arreglo fijo de tamaño 100 (el usuario puede definir un MAX <= 100)
    bool BAND;        // Bandera de estado

    bool Pila_vacia(int TOPE, bool &BAND) {   
        if (TOPE == 0)
            BAND = true;
        else
            BAND = false;
        return BAND;
    }

    bool Pila_llena(int TOPE, int MAX, bool &BAND) {   
        if (TOPE == MAX)
            BAND = true;
        else
            BAND = false;
        return BAND;
    }

    void Push(bool &BAND, int &TOPE, int MAX, int datos[], int DATO) { 
        Pila_llena(TOPE, MAX, BAND);
        if (BAND == true) {
            cout << "Desbordamiento, pila llena\n";
        } else {
            TOPE = TOPE + 1;
            datos[TOPE] = DATO;
            cout << "Agregado: \"" << DATO << "\"\n";
        }
    }

    int Pop(int datos[], int &TOPE, bool &BAND) { 
        Pila_vacia(TOPE, BAND);
        if (BAND == true) {
            cout << "Subdesbordamiento, pila vacia\n";
            return 0;  // No hay nada que devolver
        } else {
            int DATO = datos[TOPE];
            TOPE = TOPE - 1;
            cout << "Retirado: \"" << DATO << "\"\n";
            return DATO;
        }
    }

    void Mostrar(int datos[], int TOPE) {
        if (TOPE == 0) {
            cout << "La pila está vacía.\n";
        } else {
            cout << "Contenido de la pila:\n";
            for (int i = TOPE; i >= 1; i--) {
                cout << "- " << datos[i] << "\n";
            }
        }
    }
};

int main() {
    Pila pila;
    pila.TOPE = 0;
    pila.BAND = false;
    int valor;
    int opcion;

    // Validar tamano_maximo 
    int tamano_maximo;
    while (true) {
        cout << "Ingrese tamano máximo de la Pila (1 a 100): ";
        cin >> tamano_maximo;

        if (cin.fail() || tamano_maximo <= 0 || tamano_maximo > 100) {
            cout << "Error: ingrese un número entero entre 1 y 100.\n";
            cin.clear();                  // limpia estado de error
            cin.ignore(10000, '\n');      // descarta basura del buffer
        } else {
            break; // dato válido → salir del loop
        }
    }

    do {
        cout << "\nMenu:\n";
        cout << "1. Agregar/Push\n";
        cout << "2. Eliminar/Pop\n";
        cout << "3. Ver Pila\n";
        cout << "4. Salir\n";

        while (true) {
            cout << "Seleccione una opcion: ";
            cin >> opcion;

            if (cin.fail()) {  
                cout << "Error: ingrese solo números enteros.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            } else {
                break;
            }
        }

        switch (opcion) {
            case 1:
                cout << "Ingrese valor: ";

                // Bucle para asegurarnos de que se ingrese un número entero
                while (true) {
                    cin >> valor;

                    if (cin.fail()) {
                        cout << "Error: solo ingrese numeros enteros: ";

                        // Limpia el estado de error
                        cin.clear();

                        // Descarta lo que quedó en el buffer hasta el ENTER
                        cin.ignore(10000, '\n');
                    } else {
                        // Entrada válida -> salimos del bucle
                        break;
                    }
                }

                pila.Push(pila.BAND, pila.TOPE, pila.MAX, pila.datos, valor);
                break;

            case 2:
                pila.Pop(pila.datos, pila.TOPE, pila.BAND);
                break;

            case 3:
                pila.Mostrar(pila.datos, pila.TOPE);
                break;

            case 4:
                cout << "Saliendo del programa.\n";
                break;

            default:
                cout << "Opcion no valida. Intente de nuevo.\n";
        }
    } while (opcion != 4);

    return 0;
}
