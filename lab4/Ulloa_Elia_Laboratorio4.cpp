#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <cstdlib> // system

using namespace std;

// -------------------------------
// Definición del nodo
// -------------------------------
struct Node {
    int info;       // valor del nodo
    Node* left;     // hijo izquierdo
    Node* right;    // hijo derecho
};

// -------------------------------
// Crear un nuevo nodo
// -------------------------------
Node* crearNodo(int dato) {
    Node* nuevo = new Node;
    nuevo->info = dato;
    nuevo->left = nullptr;
    nuevo->right = nullptr;
    return nuevo;
}

// -------------------------------
// Buscar un nodo en el árbol
// -------------------------------
bool buscarNodo(Node* raiz, int dato) {
    if (raiz == nullptr) return false;
    if (dato == raiz->info) return true;
    if (dato < raiz->info) return buscarNodo(raiz->left, dato);
    return buscarNodo(raiz->right, dato);
}

// -------------------------------
// Función interna para insertar
// Devuelve la nueva raíz del subárbol
// -------------------------------
Node* insertarNodoInterno(Node* raiz, int dato) {
    if (raiz == nullptr) return crearNodo(dato);
    if (dato < raiz->info) raiz->left = insertarNodoInterno(raiz->left, dato);
    else if (dato > raiz->info) raiz->right = insertarNodoInterno(raiz->right, dato);
    return raiz; // si es igual, no hace nada (duplicado)
}

// -------------------------------
// Insertar nodo (interfaz)
// Devuelve true si se insertó, false si estaba duplicado
// -------------------------------
bool insertarNodo(Node*& raiz, int dato) {
    if (buscarNodo(raiz, dato)) {
        cout << "El nodo ya se encuentra en el árbol: " << dato << endl;
        return false;
    }
    raiz = insertarNodoInterno(raiz, dato);
    return true;
}

// -------------------------------
// Encontrar el mínimo del subárbol
// -------------------------------
Node* encontrarMin(Node* raiz) {
    if (raiz == nullptr) return nullptr;
    while (raiz->left != nullptr) raiz = raiz->left;
    return raiz;
}

// -------------------------------
// Eliminar un nodo
// -------------------------------
Node* eliminarNodo(Node* raiz, int dato) {
    if (raiz == nullptr) return raiz;

    if (dato < raiz->info) raiz->left = eliminarNodo(raiz->left, dato);
    else if (dato > raiz->info) raiz->right = eliminarNodo(raiz->right, dato);
    else {
        // Nodo encontrado
        if (raiz->left == nullptr) {
            Node* temp = raiz->right; 
            delete raiz;
            return temp;
        }
        else if (raiz->right == nullptr) {
            Node* temp = raiz->left;
            delete raiz;
            return temp;
        }
        else {
            Node* temp = encontrarMin(raiz->right); // sucesor in-order
            raiz->info = temp->info;
            raiz->right = eliminarNodo(raiz->right, temp->info);
        }
    }
    return raiz;
}

// -------------------------------
// Eliminar valor (interfaz)
// Devuelve true si se eliminó, false si no existía
// -------------------------------
bool eliminarValor(Node*& raiz, int dato) {
    if (!buscarNodo(raiz, dato)) {
        cout << "El elemento " << dato << " no existe en el árbol." << endl;
        return false;
    }
    raiz = eliminarNodo(raiz, dato);
    return true;
}

// -------------------------------
// Modificar un nodo (antiguo -> nuevo)
// -------------------------------
bool modificarValor(Node*& raiz, int antiguo, int nuevo) {
    if (!buscarNodo(raiz, antiguo)) {
        cout << "No se puede modificar: " << antiguo << " no existe." << endl;
        return false;
    }
    if (buscarNodo(raiz, nuevo)) {
        cout << "No se puede modificar: " << nuevo << " ya existe." << endl;
        return false;
    }
    raiz = eliminarNodo(raiz, antiguo);
    raiz = insertarNodoInterno(raiz, nuevo);
    return true;
}

// -------------------------------
// Recorridos del árbol
// -------------------------------
void imprimirPreorden(Node* raiz) {
    if (!raiz) return;
    cout << raiz->info << " ";
    imprimirPreorden(raiz->left);
    imprimirPreorden(raiz->right);
}

void imprimirInorden(Node* raiz) {
    if (!raiz) return;
    imprimirInorden(raiz->left);
    cout << raiz->info << " ";
    imprimirInorden(raiz->right);
}

void imprimirPostorden(Node* raiz) {
    if (!raiz) return;
    imprimirPostorden(raiz->left);
    imprimirPostorden(raiz->right);
    cout << raiz->info << " ";
}

// -------------------------------
// Visualización con Graphviz
// -------------------------------
void recorrer(Node* nodo, ofstream& fp) {
    if (nodo != nullptr) {
        if (nodo->left != nullptr) fp << nodo->info << "->" << nodo->left->info << ";" << endl;
        else {
            string cad = to_string(nodo->info) + "i";
            fp << cad << "[shape=point];" << endl;
            fp << nodo->info << "->" << cad << ";" << endl;
        }

        if (nodo->right != nullptr) fp << nodo->info << "->" << nodo->right->info << ";" << endl;
        else {
            string cad = to_string(nodo->info) + "d";
            fp << cad << "[shape=point];" << endl;
            fp << nodo->info << "->" << cad << ";" << endl;
        }

        recorrer(nodo->left, fp);
        recorrer(nodo->right, fp);
    }
}

void visualize(Node* raiz) {
    ofstream fp("arbol.txt");
    if (!fp.is_open()) {
        cerr << "Error al abrir arbol.txt" << endl;
        return;
    }

    fp << "digraph G {" << endl;
    fp << "node [style=filled fillcolor=yellow];" << endl;
    recorrer(raiz, fp);
    fp << "}" << endl;
    fp.close();

    system("dot -Tpng -o arbol.png arbol.txt");
    system("eog arbol.png");
}

// -------------------------------
// Liberar memoria
// -------------------------------
void liberarArbol(Node* nodo) {
    if (!nodo) return;
    liberarArbol(nodo->left);
    liberarArbol(nodo->right);
    delete nodo;
}

// -------------------------------
// Construcción interactiva
// -------------------------------
void crea_arbol(Node*& nodo) {
    if (!nodo) {
        int valor;
        cout << "Ingrese valor para el nodo: ";
        cin >> valor;
        nodo = crearNodo(valor);
    }

    char resp;
    cout << "¿Existe nodo por izquierda de " << nodo->info << "? (s/n): ";
    cin >> resp;
    if (resp == 's' || resp == 'S') {
        nodo->left = nullptr;
        crea_arbol(nodo->left);
    } else nodo->left = nullptr;

    cout << "¿Existe nodo por derecha de " << nodo->info << "? (s/n): ";
    cin >> resp;
    if (resp == 's' || resp == 'S') {
        nodo->right = nullptr;
        crea_arbol(nodo->right);
    } else nodo->right = nullptr;
}

// -------------------------------
// Main
// -------------------------------
int main() {
    Node* raiz = nullptr;

    // Valores de ejemplo
    int valores[] = {120, 87, 140, 43, 99, 130, 22, 65, 93, 135, 56};
    for (int v : valores) insertarNodo(raiz, v);

    while (true) {
        cout << "-------------------------------------\n";
        cout << "1. Eliminar un elemento\n";
        cout << "2. Modificar un elemento\n";
        cout << "3. Agregar un elemento\n";
        cout << "4. Imprimir PreOrden\n";
        cout << "5. Imprimir InOrden\n";
        cout << "6. Imprimir PostOrden\n";
        cout << "7. Generar imagen del arbol\n";
        cout << "8. Salir\n";
        cout << "-------------------------------------\n";

        int opcion;
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ingrese un número válido.\n";
            continue;
        }

        switch (opcion) {
            case 1: {
                int n; cout << "Elemento a eliminar: "; cin >> n;
                if (eliminarValor(raiz, n)) {
                    cout << "Árbol InOrden: "; imprimirInorden(raiz); cout << endl;
                }
                break;
            }
            case 2: {
                int a,n; cout << "Modificar elemento: "; cin >> a;
                cout << "Nuevo valor: "; cin >> n;
                if (modificarValor(raiz,a,n)) {
                    cout << "Árbol InOrden: "; imprimirInorden(raiz); cout << endl;
                }
                break;
            }
            case 3: {
                int v; cout << "Elemento a agregar: "; cin >> v;
                if (insertarNodo(raiz,v)) {
                    cout << "Árbol InOrden: "; imprimirInorden(raiz); cout << endl;
                }
                break;
            }
            case 4: imprimirPreorden(raiz); cout << endl; break;
            case 5: imprimirInorden(raiz); cout << endl; break;
            case 6: imprimirPostorden(raiz); cout << endl; break;
            case 7: visualize(raiz); break;
            case 8: liberarArbol(raiz); return 0;
            default: cout << "Opción inválida\n";
        }
    }

    return 0;
}
