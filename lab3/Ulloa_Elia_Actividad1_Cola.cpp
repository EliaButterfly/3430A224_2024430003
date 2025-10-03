#include <iostream>
#include <string>
using namespace std;

struct Nodo {
    string nombre;
    string carrera;
    float promedio;
    Nodo* siguiente;
};

bool Cola_vacia(Nodo* frente){
    return (frente == nullptr);
}

bool Cola_llena() {
    return false;
}

//encolar estudiante
void Insertar_Cola(Nodo*& frente, Nodo*& final, string nombre, string carrera, float promedio) {
    Nodo* nuevo = new Nodo();
    // accedemos a los atributos de nuevo (del tipo nodo)
    nuevo->nombre = nombre;
    nuevo->carrera = carrera;
    nuevo->promedio = promedio;
//nuevo->siguiente = pila; lo cambiamos por = nullptr porque sera el ultimo nodo
    nuevo->siguiente = nullptr;

    // si la cola esta vacia, frente y final apuntan al nuevo nodo
    if (Cola_vacia(frente)) {
        frente = nuevo;
        final = nuevo;
    } else {
        // enlazamos el nuevo nodo al final y actualizamos final
        final->siguiente = nuevo;
        final = nuevo;
    }

    cout << "Estudiante " << nombre << " agregado a la cola.\n";
}

// eliminar estudiante del frente
bool Eliminar_Cola(Nodo*& frente, Nodo*& final, string& nombre, string& carrera, float& promedio){
    //Si la cola esta vacia, no hay nada que eliminar
    if (Cola_vacia(frente)) return false;

    Nodo* aux = frente;
    nombre = aux->nombre;
    carrera = aux->carrera;
    promedio = aux->promedio;

    frente = frente->siguiente;

    // si la cola quedó vacía, actualizar final
    if (Cola_vacia(frente)) {
        final = nullptr;
    }

    delete aux;
    return true;
}

void mostrar(Nodo* frente) {
    // Uso de la función Cola_vacia para verificar antes de recorrer
    if (Cola_vacia(frente)) {
        cout << "La cola está vacía.\n";
        return;
    }

    cout << "\nContenido actual de la cola:\n";
    int pos = 1;
    Nodo* actual = frente;
    while (actual != nullptr) {
        cout << pos << ". " << actual->nombre << " | "
             << actual->carrera << " | Promedio: "
             << actual->promedio << endl;
        actual = actual->siguiente;
        pos++;
    }
}

int main() {
    // Nodo* pila = nullptr; lo cambiamos por frente y final, ambos nullptr para una cola vacia
    Nodo* frente = nullptr;  // apunta al primer nodo en la cola
    Nodo* final = nullptr;   // apunta al ultimo nodo en la cola

    int opcion;
    string nombre, carrera;
    float promedio;

    do {
        cout << "\n=== MENU COLA DE ESTUDIANTES ===\n";
        cout << "1. Insertar Cola (Agregar estudiante)\n";
        cout << "2. Eliminar Cola  (Eliminar del frente)\n";
        cout << "3. Mostrar cola\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opción: ";
        cin >> opcion;
        cin.ignore();

        if (cin.fail()) {  // validar solo numeros
            cout << "Error: ingrese solo números enteros.\n";
            cin.clear();
            cin.ignore(10000,'\n');
            continue;
        }

        switch (opcion) {
            case 1:
                cout << "Nombre: ";
                getline(cin, nombre);
                cout << "Carrera: ";
                getline(cin, carrera);
                cout << "Promedio: ";
                cin >> promedio;
                cin.ignore();
                Insertar_Cola(frente, final, nombre, carrera, promedio);
                break;
            case 2:
                if (Eliminar_Cola(frente, final, nombre, carrera, promedio)) {
                    cout << "Se eliminó del frente: "
                         << nombre << " | " << carrera
                         << " | Promedio: " << promedio << endl;
                } else {
                    cout << "La cola está vacía.\n";
                }
                break;
            case 3:
                mostrar(frente);
                break;
            case 4:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opción inválida.\n";
        }
    } while (opcion != 4);

    // Antes de salir: liberar cualquier nodo restante en la cola para evitar fugas de memoria
    while (!Cola_vacia(frente)) {
        Eliminar_Cola(frente, final, nombre, carrera, promedio);
    }

    return 0;
}
