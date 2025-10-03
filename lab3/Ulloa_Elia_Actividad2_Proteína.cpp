#include <fstream>
#include <string>
#include <iostream>
using namespace std;

struct Nodo {
    string resn;      // Nombre del residuo (ej. MET, ASP)
    string resid;     // Número de residuo
    Nodo* siguiente;  // Puntero al siguiente nodo
};

Nodo* crearNodo(const string& resn, const string& resid) {
    Nodo* nuevo = new Nodo();
    nuevo->resn = resn;
    nuevo->resid = resid;
    nuevo->siguiente = nullptr;
    return nuevo;
}

void insertarFinal(Nodo*& cabeza, Nodo*& final, const string& resn, const string& resid) {
    Nodo* n = crearNodo(resn, resid);
    if (!cabeza) {
        cabeza = final = n;
    } else {
        final->siguiente = n;
        final = n;
    }
}

bool eliminarEnPosicion(Nodo*& cabeza, Nodo*& final, int posicion) {
    if (posicion < 1 || cabeza == nullptr) return false;

    if (posicion == 1) {
        Nodo* tmp = cabeza;
        cabeza = cabeza->siguiente;
        if (cabeza == nullptr) final = nullptr;
        delete tmp;
        return true;
    }

    Nodo* cur = cabeza;
    int idx = 1;
    while (cur != nullptr && idx < posicion - 1) {
        cur = cur->siguiente;
        ++idx;
    }
    if (cur == nullptr || cur->siguiente == nullptr) return false;

    Nodo* aBorrar = cur->siguiente;
    cur->siguiente = aBorrar->siguiente;
    if (aBorrar == final) final = cur;
    delete aBorrar;
    return true;
}

void mostrarLista(Nodo* cabeza) {
    if (!cabeza) {
        cout << "La lista de residuos está vacía.\n";
        return;
    }
    Nodo* cur = cabeza;
    int pos = 1;
    cout << "\nLista de residuos (posición: resn resid):\n";
    while (cur != nullptr) {
        cout << pos << ": " << cur->resn << " " << cur->resid << "\n";
        cur = cur->siguiente;
        ++pos;
    }
}

void liberarLista(Nodo*& cabeza, Nodo*& final) {
    while (cabeza != nullptr) {
        Nodo* tmp = cabeza;
        cabeza = cabeza->siguiente;
        delete tmp;
    }
    final = nullptr;
}

// ==================== Cargar archivo PDB preprocesado ====================
void cargarPDB(const string& filename, Nodo*& cabeza, Nodo*& final) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "No se pudo abrir el archivo: " << filename << "\n";
        return;
    }

// extraemos resn y resid segun sus posiciones 

    string line;                  // Variable para almacenar línea leída
    string lastResid = "";        // Guarda el último residuo insertado, para evitar duplicados

    while (getline(file, line)) { // Lee el archivo línea por línea
       
        if (line.empty()) continue;  // Si la línea está vacía, saltarla

        string resn = line.substr(0, 3); // Extrae los primeros 3 caracteres como (resn)
        string resid = line.substr(3);   // Extrae el resto de la línea (resid)

        // Insertar solo si el residuo es diferente al último insertado
        if (resid != lastResid) {
            insertarFinal(cabeza, final, resn, resid); // Agrega el nuevo residuo al final de la lista
            lastResid = resid;                          
        }
    }

    file.close(); 
}

// ==================== Exportar a Graphviz (.dot) ====================
void exportarDot(Nodo* cabeza, const string& filename) {
    ofstream outfile(filename);
    if (!outfile.is_open()) {
        cerr << "No se pudo crear el archivo " << filename << "\n";
        return;
    }

    outfile << "digraph G {\n";
    outfile << "rankdir=LR;\n";
    outfile << "node [style=filled, fillcolor=yellow];\n";

    Nodo* cur = cabeza;
    while (cur && cur->siguiente) {
        outfile << cur->resn << cur->resid << " -> "
                << cur->siguiente->resn << cur->siguiente->resid << ";\n";
        cur = cur->siguiente;
    }

    outfile << "}\n";
    outfile.close();
    cout << "+ Archivo Graphviz generado: " << filename << "\n";
}

// ==================== Generar PNG desde DOT ====================
void generarPNG(const string& dotFile, const string& pngFile) {
    string comando = "dot -Tpng " + dotFile + " -o " + pngFile;
    int resultado = system(comando.c_str());
    if (resultado == 0) {
        cout << "+ Imagen Graphviz generada: " << pngFile << "\n";
    } else {
        cout << "+ [ERROR]: Revise que Graphviz esté instalado y que el archivo .dot exista.\n";
    }
}

void menu(Nodo*& cabeza, Nodo*& final) {
    string opt;
    while (true) {
        cout << "\n--- Menú ---\n";
        cout << "a) Insertar un nuevo residuo al final\n";
        cout << "b) Modificar el resn de un residuo (por posición)\n";
        cout << "c) Eliminar un residuo en una posición específica\n";
        cout << "d) Mostrar la lista de residuos\n";
        cout << "e) Exportar la lista a archivo .dot (Graphviz)\n";
        cout << "f) Generar .png desde .dot (requiere 'dot' instalado)\n";
        cout << "g) Salir\n";
        cout << "Seleccione opción: ";
        getline(cin, opt);

        if (opt == "a") {
            string resn, resid;
            cout << "Nombre del residuo (resn): ";
            getline(cin, resn);
            cout << "Número del residuo (resid): ";
            getline(cin, resid);
            insertarFinal(cabeza, final, resn, resid);
        } else if (opt == "b") {
            int pos;
            string nuevoResn;
            cout << "Posición a modificar: ";
            cin >> pos;
            cin.ignore();
            cout << "Nuevo resn: ";
            getline(cin, nuevoResn);
            Nodo* cur = cabeza;
            int idx = 1;
            while (cur && idx < pos) { cur = cur->siguiente; ++idx; }
            if (cur) cur->resn = nuevoResn;
            else cout << "Posición inválida.\n";
        } else if (opt == "c") {
            int pos;
            cout << "Posición a eliminar: ";
            cin >> pos;
            cin.ignore();
            if (!eliminarEnPosicion(cabeza, final, pos))
                cout << "Posición inválida.\n";
        } else if (opt == "d") {
            mostrarLista(cabeza);
        } else if (opt == "e") {
            exportarDot(cabeza, "primary_structure.dot");
        } else if (opt == "f") {
            generarPNG("primary_structure.dot", "primary_structure.png");
        } else if (opt == "g") {
            cout << "Saliendo...\n";
            break;
        } else {
            cout << "Opción inválida.\n";
        }
    }
}

int main(int argc, char* argv[]) { // ejecutar con ruta del archivo
    Nodo* cabeza = nullptr;
    Nodo* final = nullptr;

    if (argc >= 2) {
        cargarPDB(argv[1], cabeza, final);
        cout << "Cargados residuos desde: " << argv[1] << "\n";
    } else {
        cerr << "Uso: " << argv[0] << " <archivo_PDB>\n";
        return 1;
    }

    menu(cabeza, final);

    liberarLista(cabeza, final);
    return 0;
}
