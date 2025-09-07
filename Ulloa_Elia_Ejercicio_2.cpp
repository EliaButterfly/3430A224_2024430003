#include <iostream>
#include<iostream>
using namespace std;

struct Paciente{
    string nombre; 
    int edad;
    float peso;
    float altura;
};

struct Nodo {
    Paciente data; // Instancia de Paciente
    Nodo* next; // Puntero de tipo Nodo
};

Nodo* crearNodo(const Paciente& paciente) {
    Nodo* n = new Nodo;
    n->data = paciente;
    n->next = nullptr;
    return n;
};

void insertarFinal(Nodo*& head, const Paciente& paciente) {
    Nodo* n = crearNodo(paciente);
    if (!head) { // lista vacía
        head = n;
        return;
    }
    Nodo* cur = head; // recorrer hasta el último
    while (cur->next) cur = cur->next;
    cur->next = n; // enlazar al final
}

// Mostrar la lista de pacientes
void mostrarLista(const Nodo* head) {
    const Nodo* cur = head;
    int i = 1;
    while (cur) {
        cout << "Paciente " << i << ":\n";
        cout << "  Nombre: " << cur->data.nombre << "\n";
        cout << "  Edad: " << cur->data.edad << " años\n";
        cout << "  Peso: " << cur->data.peso << " kg\n";
        cout << "  Altura: " << cur->data.altura << " m\n";
        cout << "-------------------------\n";
        cur = cur->next;
        ++i;
    }
}

// Eliminar un paciente por posición
bool eliminarEnPosicion(Nodo*& head, int pos) {
    if (!head || pos < 0) return false;

    // Caso especial: eliminar cabeza
    if (pos == 0) {
        Nodo* tmp = head;
        head = head->next;
        delete tmp;
        return true;
    }

    // Buscar el nodo anterior a la posición objetivo
    Nodo* cur = head;
    for (int i = 0; cur && i < pos - 1; ++i) {
        cur = cur->next;
    }

    // Posición inválida o no existe siguiente
    if (!cur || !cur->next) return false;

    // Reenlazar y borrar
    Nodo* borrar = cur->next;
    cur->next = borrar->next;
    delete borrar;
    return true;
}

void liberarLista(Nodo*& head) {
    while (head) {
        Nodo* tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main(){
    Nodo* lista = nullptr; // cabeza de la lista

    // Agregar pacientes en la lista
    insertarFinal(lista, {"Tim Burton", 67, 80.2, 1.82});
    insertarFinal(lista, {"J.R.R Tolkien", 81, 97.1, 1.74});
    insertarFinal(lista, {"Isaac Asimov", 72, 88.3, 1.75});

    cout << "=== Lista original ===\n";
    mostrarLista(lista);

    // Eliminar paciente en la posición 1 (segundo paciente)
    if (eliminarEnPosicion(lista, 1)) {
        cout << "\nPaciente en posición 2 eliminado.\n";
    } else {
        cout << "\nNo se pudo eliminar el paciente en la posición 2.\n";
    }

    cout << "\n=== Lista después de eliminar ===\n";
    mostrarLista(lista);

    // Liberar memoria
    liberarLista(lista);

    return 0;
}