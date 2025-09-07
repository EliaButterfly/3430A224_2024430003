#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cstdlib>

using namespace std;

// ==================== Estructuras ====================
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

// ==================== Funciones de lista dinámica ====================
Nodo* crearNodo(const Paciente& paciente) {
    Nodo* n = new Nodo;
    n->data = paciente;
    n->next = nullptr;
    return n;
}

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

bool eliminarEnPosicion(Nodo*& head, int pos) {
    if (!head || pos < 0) return false;
    if (pos == 0) {
        Nodo* tmp = head;
        head = head->next;
        delete tmp;
        return true;
    }
    Nodo* cur = head;
    for (int i = 0; cur && i < pos - 1; ++i) cur = cur->next;
    if (!cur || !cur->next) return false;
    Nodo* borrar = cur->next;
    cur->next = borrar->next;
    delete borrar;
    return true;
}

void mostrarLista(const Nodo* head) {
    const Nodo* cur = head;
    int i = 1;
    while (cur) {
        cout << "Paciente " << i << ":\n";
        cout << "  Nombre: " << cur->data.nombre << "\n";
        cout << "  Edad: " << cur->data.edad << " años\n";
        cout << "  Peso: " << cur->data.peso << " kg\n";
        cout << "  Altura: " << cur->data.altura << " m\n";
        double imc = cur->data.peso / (cur->data.altura * cur->data.altura);
        cout << "  IMC: " << fixed << setprecision(2) << imc;
        if(imc >= 18.5 && imc <= 24.9)
            cout << " (Saludable)\n";
        else
            cout << " (Riesgo de enfermedades)\n";
        cout << "-------------------------\n";
        cur = cur->next;
        ++i;
    }
}

void liberarLista(Nodo*& head) {
    while (head) {
        Nodo* tmp = head;
        head = head->next;
        delete tmp;
    }
}

// ==================== Funciones de cálculo ====================
double promedioEdad(const Nodo* head) {
    const Nodo* cur = head;
    int suma = 0, count = 0;
    while(cur) {
        suma += cur->data.edad;
        ++count;
        cur = cur->next;
    }
    return count ? static_cast<double>(suma)/count : 0;
}

double promedioPeso(const Nodo* head) {
    const Nodo* cur = head;
    double suma = 0;
    int count = 0;
    while(cur) {
        suma += cur->data.peso;
        ++count;
        cur = cur->next;
    }
    return count ? suma/count : 0;
}

// ==================== Funciones de archivo CSV ====================
void guardarCSV(const string& filename, const Nodo* head) {
    ofstream file(filename);
    const Nodo* cur = head;
    while(cur) {
        file << cur->data.nombre << "," << cur->data.edad << "," 
             << cur->data.peso << "," << cur->data.altura << "\n";
        cur = cur->next;
    }
    file.close();
}

void cargarCSV(const string& filename, Nodo*& head) {
    ifstream file(filename);
    if(!file.is_open()) return;
    string line;
    while(getline(file, line)) {
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1+1);
        size_t pos3 = line.find(',', pos2+1);

        Paciente p;
        p.nombre = line.substr(0,pos1);
        p.edad = stoi(line.substr(pos1+1,pos2-pos1-1));
        p.peso = stof(line.substr(pos2+1,pos3-pos2-1));
        p.altura = stof(line.substr(pos3+1));

        insertarFinal(head, p);
    }
    file.close();
}

// ==================== Menú ====================
void menu() {
    Nodo* lista = nullptr;
    string archivo = "pacientes.csv";

    cargarCSV(archivo, lista);

    int opcion = 0;
    while(opcion != 6) {
        cout << "\n--- Menú ---\n";
        cout << "1. Agregar paciente\n";
        cout << "2. Eliminar paciente\n";
        cout << "3. Mostrar pacientes\n";
        cout << "4. Promedio de edad\n";
        cout << "5. Promedio de peso\n";
        cout << "6. Salir\n";
        cout << "Ingrese opción: ";
        cin >> opcion;
        cin.ignore();

        if(opcion == 1) {
            Paciente p;
            cout << "Nombre: "; getline(cin, p.nombre);
            cout << "Edad: "; cin >> p.edad;
            cout << "Peso: "; cin >> p.peso;
            cout << "Altura: "; cin >> p.altura; cin.ignore();
            insertarFinal(lista, p);
            guardarCSV(archivo, lista);
            cout << "Paciente agregado correctamente.\n";
        }
        else if(opcion == 2) {
            int pos;
            cout << "Ingrese posición del paciente a eliminar: ";
            cin >> pos; cin.ignore();
            if(eliminarEnPosicion(lista,pos-1))
                cout << "Paciente eliminado correctamente.\n";
            else
                cout << "Posición inválida.\n";
            guardarCSV(archivo, lista);
        }
        else if(opcion == 3) {
            mostrarLista(lista);
        }
        else if(opcion == 4) {
            cout << "Promedio de edad: " << promedioEdad(lista) << " años\n";
        }
        else if(opcion == 5) {
            cout << "Promedio de peso: " << promedioPeso(lista) << " kg\n";
        }
        else if(opcion == 6) {
            cout << "Saliendo...\n";
        }
        else {
            cout << "Opción inválida.\n";
        }
    }

    liberarLista(lista);
}

// ==================== Main ====================
int main() {
    menu();
    return 0;
}
