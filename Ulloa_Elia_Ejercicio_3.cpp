#include <iostream>
using namespace std;

struct Paciente {
    string nombre; 
    int edad;
    float peso;
    float altura;
};

struct Nodo {
    Paciente data; 
    Nodo* next; 
};

// Crear nodo
Nodo* crearNodo(const Paciente& paciente) {
    Nodo* n = new Nodo;
    n->data = paciente;
    n->next = nullptr;
    return n;
}

// Insertar al final de la lista
void insertarFinal(Nodo*& head, const Paciente& paciente) {
    Nodo* n = crearNodo(paciente);
    if (!head) {
        head = n;
        return;
    }
    Nodo* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = n;
}

// Mostrar lista de pacientes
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

// Promedio de edad
double promedioEdad(const Nodo* head) {
    double suma = 0.0;
    int contador = 0;
    const Nodo* cur = head;

    while (cur) {
        suma += cur->data.edad;
        contador++;
        cur = cur->next;
    }
    return (contador > 0) ? (suma / contador) : 0.0;
}

// Promedio de peso
double promedioPeso(const Nodo* head) {
    double suma = 0.0;
    int contador = 0;
    const Nodo* cur = head;

    while (cur) {
        suma += cur->data.peso;
        contador++;
        cur = cur->next;
    }
    return (contador > 0) ? (suma / contador) : 0.0;
}

// Calcular y mostrar IMC de cada paciente
void calcularIMC(const Nodo* head) {
    const Nodo* cur = head;
    int i = 1;

    while (cur) {
        double imc = cur->data.peso / (cur->data.altura * cur->data.altura);
        cout << "Paciente " << i << " (" << cur->data.nombre << ") - IMC: " << imc << endl;
        
        // Mensaje según el IMC
        string mensaje = (imc < 18.5) ? " - Bajo peso: riesgo de salud" :
                        (imc < 25.0) ? " - Peso saludable" :
                        " - Sobrepeso/obesidad: riesgo de enfermedades";

        cout << mensaje << endl;
        cur = cur->next;
        i++;
    }
}

// Liberar memoria de la lista
void liberarLista(Nodo*& head) {
    while (head) {
        Nodo* tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main() {
    Nodo* lista = nullptr;

    // Insertar pacientes de ejemplo
    insertarFinal(lista, {"Tim Burton", 67, 80.2, 1.82});
    insertarFinal(lista, {"J.R.R Tolkien", 81, 97.1, 1.74});
    insertarFinal(lista, {"Isaac Asimov", 72, 88.3, 1.75});

    cout << "=== Lista de Pacientes ===\n";
    mostrarLista(lista);

    cout << "\n=== Estadísticas ===\n";
    cout << "Promedio de edad: " << promedioEdad(lista) << " años\n";
    cout << "Promedio de peso: " << promedioPeso(lista) << " kg\n";

    cout << "\n=== IMC de cada paciente ===\n";
    calcularIMC(lista);

    // Liberar memoria
    liberarLista(lista);

    return 0;
}