#include <iostream>   
#include <fstream>    // manejo de archivos: ifstream, ofstream
#include <sstream>    // flujo de strings: stringstream (parseo de líneas)
#include <string>     // clase string y funciones asociadas
#include <algorithm>  // funciones útiles: max, transform, sort, etc.
#include <limits>     // numeric_limits, para limpiar buffer de cin
#include <cstdlib>    // system(), exit(), funciones generales de C
using namespace std;  


/* ------------------------------------------------------------
   Definición del nodo (estructura)
   Cada nodo contiene:
   - go: clave (orden lexicográfico)
   - funcion: texto para label
   - score: valor numérico
   - fe: factor de equilibrio (altura_izq - altura_der)
   - izq/der: punteros a hijos
   ------------------------------------------------------------ */
struct NODO {
    string go;
    string funcion;
    double score;
    int fe;
    NODO* izq;
    NODO* der;
};

/* ------------------------------------------------------------
   Utilidades pequeñas (reutilizadas en varias funciones)
   - trim: quita espacios/tab/CRLF inicio/fin.
   - idSanitize: prepara identificadores seguros para DOT.
   ------------------------------------------------------------ */
// quitar espacios al inicio y final; 
static string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
// Para IDs DOT: reemplaza caracteres problemáticos por '_'
static string idSanitize(const string& s) {
    string out = s;
    for (char &c : out) {
        if (!(isalnum((unsigned char)c) || c == '_' )) c = '_';
    }
    return out;
}

/* ------------------------------------------------------------
   Crear nodo
   - Reserva memoria y devuelve puntero inicializado.
   - Postcondición: nodo->izq y nodo->der == nullptr.
   ------------------------------------------------------------ */
NODO* CrearNodo(const string& go, const string& funcion, double score) {
    NODO* nuevo = new NODO;
    nuevo->go = go;
    nuevo->funcion = funcion;
    nuevo->score = score;
    nuevo->fe = 0;
    nuevo->izq = nuevo->der = nullptr;
    return nuevo;
}

/* ------------------------------------------------------------
   Altura del subárbol
   - Convención adoptada: altura de subárbol vacío = 0, hoja = 1.
   - Comentario: se usa para cálculo de FE
   ------------------------------------------------------------ */
int Altura(NODO* nodo) {
    if (nodo == nullptr) return 0;
    int hizq = Altura(nodo->izq);
    int hder = Altura(nodo->der);
    return 1 + max(hizq, hder);
}

/* ------------------------------------------------------------
   Calcular FE
   - FE = altura(izq) - altura(der)
   - Postcondición: devuelve entero (positivo si subárbol izquierdo más alto).
   ------------------------------------------------------------ */
int CalcularFE(NODO* nodo) {
    if (!nodo) return 0;
    return Altura(nodo->izq) - Altura(nodo->der);
}

/* ------------------------------------------------------------
   Rotaciones (actualizan FE localmente)
   - Implementadas: RotacionDerecha (LL), RotacionIzquierda (RR)
   - También compuestas: LR (Izq+Der) y RL (Der+Izq)
   ------------------------------------------------------------ */
NODO* RotacionDerecha(NODO* y) {
    NODO* x = y->izq;
    NODO* temp = x->der;
    x->der = y;
    y->izq = temp;
    y->fe = CalcularFE(y);
    x->fe = CalcularFE(x);
    return x;
}

NODO* RotacionIzquierda(NODO* x) {
    NODO* y = x->der;
    NODO* temp = y->izq;
    y->izq = x;
    x->der = temp;
    x->fe = CalcularFE(x);
    y->fe = CalcularFE(y);
    return y;
}

NODO* RotacionIzquierdaDerecha(NODO* nodo) {
    nodo->izq = RotacionIzquierda(nodo->izq);
    return RotacionDerecha(nodo);
}

NODO* RotacionDerechaIzquierda(NODO* nodo) {
    nodo->der = RotacionDerecha(nodo->der);
    return RotacionIzquierda(nodo);
}

/* ------------------------------------------------------------
   Restructura1 / Restructura2 (estilo profesor)
   - Se elige rotación según FE del hijo.
   - Restructura1: caso de desbalance por izquierda (FE > 1).
   - Restructura2: caso de desbalance por derecha (FE < -1).
   ------------------------------------------------------------ */
NODO* Restructura1(NODO* nodo) {
    if (!nodo || !nodo->izq) return nodo;
    int feIzq = CalcularFE(nodo->izq);
    if (feIzq >= 0) return RotacionDerecha(nodo);      // LL
    else return RotacionIzquierdaDerecha(nodo);         // LR
}

NODO* Restructura2(NODO* nodo) {
    if (!nodo || !nodo->der) return nodo;
    int feDer = CalcularFE(nodo->der);
    if (feDer <= 0) return RotacionIzquierda(nodo);    // RR
    else return RotacionDerechaIzquierda(nodo);         // RL
}

/* ------------------------------------------------------------
   Insertar (AVL)
   - InsertarInterno: inserción recursiva que devuelve nueva raíz del subárbol.
   - Evita duplicados comprobando igualdad de clave (go).
   ------------------------------------------------------------ */
NODO* InsertarInterno(NODO* nodo, const string& go, const string& funcion, double score, bool& inserted) {
    if (!nodo) {
        inserted = true;
        return CrearNodo(go, funcion, score);
    }
    if (go < nodo->go)
        nodo->izq = InsertarInterno(nodo->izq, go, funcion, score, inserted);
    else if (go > nodo->go)
        nodo->der = InsertarInterno(nodo->der, go, funcion, score, inserted);
    else {
        inserted = false; // duplicado
        return nodo;
    }

    nodo->fe = CalcularFE(nodo);
    if (nodo->fe > 1) nodo = Restructura1(nodo);
    else if (nodo->fe < -1) nodo = Restructura2(nodo);
    return nodo;
}

bool Inserta(NODO** raizRef, const string& go, const string& funcion, double score) {
    if (!raizRef) return false;
    bool inserted = false;
    *raizRef = InsertarInterno(*raizRef, go, funcion, score, inserted);
    if (!inserted) cout << "Inserta: el GO " << go << " ya existe.\n";
    return inserted;
}

/* ------------------------------------------------------------
   Buscar por clave GO
   - Devuelve puntero al nodo si existe, nullptr si no.
   ------------------------------------------------------------ */
NODO* Buscar(NODO* nodo, const string& go) {
    if (!nodo) return nullptr;
    if (go == nodo->go) return nodo;
    if (go < nodo->go) return Buscar(nodo->izq, go);
    return Buscar(nodo->der, go);
}

/* ------------------------------------------------------------
   Minimo
   - Devuelve el nodo con menor clave (sucesor in-order se usa en borrado).
   ------------------------------------------------------------ */
NODO* Minimo(NODO* nodo) {
    NODO* actual = nodo;
    while (actual && actual->izq) actual = actual->izq;
    return actual;
}

/* ------------------------------------------------------------
   - BorraInterno: realiza eliminación garantizando propiedades BST.
   - Borra: wrapper con comprobación previa de existencia.
   - nodo con un hijo: se copia contenido del hijo al nodo actual y se libera el hijo (evita reasignar punteros desde padre).
   ------------------------------------------------------------ */
NODO* BorraInterno(NODO* nodo, const string& go, bool& removed) {
    if (!nodo) return nodo;
    if (go < nodo->go) nodo->izq = BorraInterno(nodo->izq, go, removed);
    else if (go > nodo->go) nodo->der = BorraInterno(nodo->der, go, removed);
    else {
        removed = true;
        if (!nodo->izq || !nodo->der) {
            NODO* temp = nodo->izq ? nodo->izq : nodo->der;
            if (!temp) {
                delete nodo;
                return nullptr;
            } else {
                *nodo = *temp; // copiar contenido del hijo en nodo
                delete temp;
                return nodo;
            }
        } else {
            NODO* succ = Minimo(nodo->der);
            nodo->go = succ->go;
            nodo->funcion = succ->funcion;
            nodo->score = succ->score;
            nodo->der = BorraInterno(nodo->der, succ->go, removed);
        }
    }

    nodo->fe = CalcularFE(nodo);
    if (nodo->fe > 1) nodo = Restructura1(nodo);
    else if (nodo->fe < -1) nodo = Restructura2(nodo);
    return nodo;
}

bool Borra(NODO** raizRef, const string& go) {
    if (!raizRef) return false;
    if (!Buscar(*raizRef, go)) {
        cout << "Borra: el GO " << go << " no se encuentra en el árbol.\n";
        return false;
    }
    bool removed = false;
    *raizRef = BorraInterno(*raizRef, go, removed);
    return removed;
}

/* ------------------------------------------------------------
   Modificar (no cambia la clave)
   - Actualiza función y score en un nodo existente.
   ------------------------------------------------------------ */
bool Modificar(NODO* raiz, const string& go, const string& nuevaFunc, double nuevoScore) {
    NODO* nodo = Buscar(raiz, go);
    if (!nodo) {
        cout << "Modificar: el GO " << go << " no existe.\n";
        return false;
    }
    nodo->funcion = nuevaFunc;
    nodo->score = nuevoScore;
    return true;
}

/* ------------------------------------------------------------
   PreOrden para generar el grafo DOT
   - Cada nodo se declara con un label que incluye Function, Score y FE.
   - Se generan nodos "null" (shape=point) para hijos ausentes.
   - idSanitize asegura IDs válidos para DOT.
   ------------------------------------------------------------ */
void PreOrden(NODO* a, ofstream& fp) {
    if (a == nullptr) return;
    string id = idSanitize(a->go);
    string label = a->funcion + "\\n" + to_string(a->score) + "\\nFE=" + to_string(a->fe);
    fp << "\"" << id << "\" [label=\"" << label << "\"];\n";

    if (a->izq) {
        fp << "\"" << id << "\" -> \"" << idSanitize(a->izq->go) << "\";\n";
    } else {
        string nullId = id + "_i";
        fp << "\"" << nullId << "\" [shape=point];\n";
        fp << "\"" << id << "\" -> \"" << nullId << "\";\n";
    }

    if (a->der) {
        fp << "\"" << id << "\" -> \"" << idSanitize(a->der->go) << "\";\n";
    } else {
        string nullId = id + "_d";
        fp << "\"" << nullId << "\" [shape=point];\n";
        fp << "\"" << id << "\" -> \"" << nullId << "\";\n";
    }

    PreOrden(a->izq, fp);
    PreOrden(a->der, fp);
}

/* ------------------------------------------------------------
   Generar grafo completo y llamar a dot
   - Se escribe grafo.txt con el contenido DOT.
   - Posteriormente ejecuta "dot" para producir grafo.png.
   - Nota: dot debe estar instalado y en PATH en el entorno de ejecución.
   ------------------------------------------------------------ */
void GenerarGrafo(NODO* raiz) {
    if (!raiz) { cout << "GenerarGrafo: árbol vacío.\n"; return; }
    ofstream fp("grafo.txt");
    if (!fp.is_open()) { cerr << "No se pudo crear grafo.txt\n"; return; }
    fp << "digraph G {\n";
    fp << "node [style=filled fillcolor=lightyellow shape=box];\n";
    fp << "nullroot [shape=point];\n";
    fp << "nullroot -> \"" << idSanitize(raiz->go) << "\";\n";
    PreOrden(raiz, fp);
    fp << "}\n";
    fp.close();

    int ret = system("dot -Tpng -ografo.png grafo.txt");
    if (ret != 0) {
        cerr << "Error ejecutando dot. Verifique que Graphviz esté instalado.\n";
        return;
    }
}

/* ------------------------------------------------------------
   Liberar memoria (Podar)
   - Se realiza postorden y se deja la raíz apuntando a nullptr.
   - Uso obligatorio antes de terminar para evitar fugas.
   ------------------------------------------------------------ */
void Podar(NODO** raizRef) {
    if (!raizRef) return;
    if (!(*raizRef)) return;
    Podar(&((*raizRef)->izq));
    Podar(&((*raizRef)->der));
    delete *raizRef;
    *raizRef = nullptr;
}

/* ------------------------------------------------------------
   Generar CSV minimal desde archivo fuente
   ------------------------------------------------------------ */
int generarCSVMinimal(const string& srcPath, const string& dstPath, int maxInsert = 12) {
    if (maxInsert <= 0) return 0;
    ifstream fin(srcPath.c_str());
    if (!fin.is_open()) { cerr << "No se pudo abrir archivo origen: " << srcPath << "\n"; return -1; }
    ofstream fout(dstPath.c_str());
    if (!fout.is_open()) { cerr << "No se pudo crear archivo destino: " << dstPath << "\n"; fin.close(); return -1; }

    string line;
    bool firstLine = true;
    char sep = ';';
    const int MAXS = 200;
    string seen[MAXS];
    int seenCount = 0;
    int written = 0;

    // revisar lineas vacías 
    while (getline(fin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (firstLine) {
            firstLine = false;
            if (line.size() >= 3 &&
                (unsigned char)line[0] == 0xEF &&
                (unsigned char)line[1] == 0xBB &&
                (unsigned char)line[2] == 0xBF) {
                line = line.substr(3); // eliminar BOM UTF-8 si existe (secuencia de bytes en archivo de texto)
            }
            if (line.find(';') != string::npos) sep = ';';
            else if (line.find(',') != string::npos) sep = ',';
            else if (line.find('\t') != string::npos) sep = '\t';
            else sep = ';';

            // detectar encabezado y escribirlo en la salida si corresponde
            size_t p1 = line.find(sep);
            string token0 = (p1 == string::npos) ? trim(line) : trim(line.substr(0, p1));
            string token0low = token0;
            transform(token0low.begin(), token0low.end(), token0low.begin(), ::tolower);
            if (token0low == "go" || token0low == "function" || token0low == "score") {
                fout << token0;
                size_t cur = p1;
                while (cur != string::npos && cur + 1 < line.size()) {
                    size_t next = line.find(sep, cur + 1);
                    string t = (next == string::npos) ? trim(line.substr(cur + 1)) : trim(line.substr(cur + 1, next - (cur + 1)));
                    if (t.size() >= 2 && t.front() == '"' && t.back() == '"') t = t.substr(1, t.size() - 2);
                    fout << sep << t;
                    cur = next;
                }
                fout << "\n";
                continue;
            }
            // si no es encabezado, tratará esta línea más abajo como dato
        }

        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;

        size_t p1 = line.find(sep);
        if (p1 == string::npos) continue;
        size_t p2 = line.find(sep, p1 + 1);
        if (p2 == string::npos) continue;

        string go = trim(line.substr(0, p1));
        string funcion = trim(line.substr(p1 + 1, p2 - (p1 + 1)));
        string scoreStr = trim(line.substr(p2 + 1));

        if (go.size() >= 2 && go.front() == '"' && go.back() == '"') go = go.substr(1, go.size() - 2);
        if (funcion.size() >= 2 && funcion.front() == '"' && funcion.back() == '"') funcion = funcion.substr(1, funcion.size() - 2);
        if (scoreStr.size() >= 2 && scoreStr.front() == '"' && scoreStr.back() == '"') scoreStr = scoreStr.substr(1, scoreStr.size() - 2);

        if (go.empty() || funcion.empty()) continue;

        bool already = false;
        for (int i = 0; i < seenCount; ++i) {
            if (seen[i] == go) { already = true; break; }
        }
        if (already) continue;

        fout << go << sep << funcion << sep << scoreStr << "\n";
        if (seenCount < MAXS) seen[seenCount++] = go;
        ++written;
        if (written >= maxInsert) break;
    }

    fin.close();
    fout.close();
    return written;
}

/* ------------------------------------------------------------
   Cargar CSV simple (para términos GO)
   - Soporta separador ';', ',' o tab.
   - Omite encabezado si detectado.
   - Evita duplicados consultando el árbol (Buscar).
   - Limita la carga a maxInsert (por pauta, 12).
   ------------------------------------------------------------ */
void cargarCSV(const string& filename, NODO** raizRef, int maxInsert = 12) {
    if (!raizRef) return;
    ifstream file(filename);
    if (!file.is_open()) { cerr << "No se pudo abrir el archivo: " << filename << "\n"; return; }

    cout << "Leyendo CSV: " << filename << "\n";
    string line;
    int lineaNum = 0;
    int insertados = 0;
    bool firstLine = true;

    while (getline(file, line)) {
        ++lineaNum;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;

        if (firstLine) {
            firstLine = false;
            if (line.size() >= 3 &&
                (unsigned char)line[0] == 0xEF &&
                (unsigned char)line[1] == 0xBB &&
                (unsigned char)line[2] == 0xBF) {
                line = line.substr(3); // eliminar BOM
            }
        }

        char sep = ';';
        if (line.find(sep) == string::npos) {
            if (line.find(',') != string::npos) sep = ',';
            else if (line.find('\t') != string::npos) sep = '\t';
            else { cerr << "Linea " << lineaNum << " ignorada: separador no encontrado.\n"; continue; }
        }

        size_t p1 = line.find(sep);
        size_t p2 = (p1 == string::npos) ? string::npos : line.find(sep, p1 + 1);
        if (p1 == string::npos || p2 == string::npos) { cerr << "Linea " << lineaNum << " ignorada: formato incorrecto (faltan campos).\n"; continue; }

        string go = trim(line.substr(0, p1));
        string funcion = trim(line.substr(p1 + 1, p2 - (p1 + 1)));
        string scoreStr = trim(line.substr(p2 + 1));

        if (go.size() >= 2 && go.front() == '"' && go.back() == '"') go = go.substr(1, go.size() - 2);
        if (funcion.size() >= 2 && funcion.front() == '"' && funcion.back() == '"') funcion = funcion.substr(1, funcion.size() - 2);
        if (scoreStr.size() >= 2 && scoreStr.front() == '"' && scoreStr.back() == '"') scoreStr = scoreStr.substr(1, scoreStr.size() - 2);

        string goLower = go;
        transform(goLower.begin(), goLower.end(), goLower.begin(), ::tolower);
        if (goLower == "go" || goLower == "function" || goLower == "score") continue;

        if (go.empty() || funcion.empty()) { cerr << "Linea " << lineaNum << " ignorada: GO o Function vacío.\n"; continue; }

        for (char &c : scoreStr) if (c == ',') c = '.';

        double score = 0.0;
        try { score = stod(scoreStr); } catch (...) { cerr << "Linea " << lineaNum << " aviso: score no numérico ('" << scoreStr << "'). Se usará 0.0\n"; score = 0.0; }

        if (Buscar(*raizRef, go) != nullptr) { cout << "Linea " << lineaNum << " -> duplicado (ya existe): " << go << "\n"; continue; }

        bool ok = Inserta(raizRef, go, funcion, score);
        if (ok) { ++insertados; cout << "Linea " << lineaNum << " insertado: " << go << "\n"; } 
        else { cout << "Linea " << lineaNum << " -> no insertado: " << go << "\n"; }

        if (maxInsert > 0 && insertados >= maxInsert) { cout << "Limite de inserción alcanzado (" << maxInsert << ").\n"; break; }
    }

    file.close();
    cout << "Cargado desde CSV (" << filename << "): " << insertados << " términos insertados.\n";
}

/* ------------------------------------------------------------
   Imprimir InOrden
   - Útil para verificar orden y contenidos del árbol.
   - Se imprime clave | función | score | FE calculado.
   ------------------------------------------------------------ */
void ImprimirInOrden(NODO* nodo) {
    if (!nodo) return;
    ImprimirInOrden(nodo->izq);
    cout << nodo->go << " | " << nodo->funcion << " | " << nodo->score << " | FE=" << CalcularFE(nodo) << "\n";
    ImprimirInOrden(nodo->der);
}

/* ------------------------------------------------------------
   Menú principal
   - Flujo: si se pasa argumento (archivo origen) se genera minimal y se carga.
   - Luego se inicia menú interactivo con validaciones básicas.
   ------------------------------------------------------------ */
int main(int argc, char** argv) {
    NODO* ArbolInt = nullptr;

    // Si se pasa un CSV origen, generar el minimal y cargarlo
    if (argc > 1) {
        string A = argv[1];
        string B = "Funciones_GO_minimal.csv";
        int n = generarCSVMinimal(A, B, 12);
        if (n > 0) {
            cout << "Se generó " << n << " entradas en " << B << "\n";
            cargarCSV(A, &ArbolInt, 12);
        } else {
            cout << "No se generó CSV minimal o archivo vacío. Intentando cargar origen directamente.\n";
            cargarCSV(B, &ArbolInt, 12);
        }
    } else {
        cout << "No se proporcionó archivo CSV. Se puede insertar manualmente.\n";
    }

    while (true) {
        cout << "\n==== MENU AVL (GO) ====\n";
        cout << "1. Insertar termino GO\n";
        cout << "2. Buscar termino GO\n";
        cout << "3. Modificar termino GO\n";
        cout << "4. Eliminar termino GO\n";
        cout << "5. Imprimir InOrden\n";
        cout << "6. Generar grafo (Graphviz)\n";
        cout << "7. Salir\n";
        cout << "Opcion: ";

        int opcion;
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ingrese un número válido.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (opcion == 7) {
            Podar(&ArbolInt);
            cout << "Memoria liberada. Saliendo...\n";
            break;
        }

        switch (opcion) {
            case 1: {
                string go, funcion, scoreStr;
                double score;
                cout << "GO code (ej. GO:0090398): ";
                getline(cin, go);
                go = trim(go);
                if (go.empty()) { cout << "GO code inválido.\n"; break; }
                cout << "Function: ";
                getline(cin, funcion);
                funcion = trim(funcion);
                if (funcion.empty()) { cout << "Function inválida.\n"; break; }
                cout << "Score (numero): ";
                if (!(cin >> score)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Score inválido.\n";
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                Inserta(&ArbolInt, go, funcion, score);
                break;
            }
            case 2: {
                string go;
                cout << "Ingrese GO code a buscar: ";
                getline(cin, go);
                go = trim(go);
                if (go.empty()) { cout << "GO code inválido.\n"; break; }
                NODO* res = Buscar(ArbolInt, go);
                if (res) {
                    cout << "Encontrado: " << res->go << " | " << res->funcion << " | score=" << res->score
                         << " | FE=" << CalcularFE(res) << "\n";
                } else {
                    cout << "No se encontró " << go << "\n";
                }
                break;
            }
            case 3: {
                string go, nuevaFunc;
                double nuevoScore;
                cout << "Ingrese GO code a modificar: ";
                getline(cin, go);
                go = trim(go);
                if (go.empty()) { cout << "GO code inválido.\n"; break; }
                cout << "Nuevo Function: ";
                getline(cin, nuevaFunc);
                nuevaFunc = trim(nuevaFunc);
                if (nuevaFunc.empty()) { cout << "Function inválida.\n"; break; }
                cout << "Nuevo Score: ";
                if (!(cin >> nuevoScore)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Score inválido.\n";
                    break;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                Modificar(ArbolInt, go, nuevaFunc, nuevoScore);
                break;
            }
            case 4: {
                string go;
                cout << "Ingrese GO code a eliminar: ";
                getline(cin, go);
                go = trim(go);
                if (go.empty()) { cout << "GO code inválido.\n"; break; }
                if (Borra(&ArbolInt, go)) cout << go << " eliminado.\n";
                break;
            }
            case 5:
                cout << "Árbol InOrden (GO | Function | Score | FE):\n";
                ImprimirInOrden(ArbolInt);
                break;
            case 6:
                GenerarGrafo(ArbolInt);
                break;
            default:
                cout << "Opción inválida.\n";
        }
    }

    return 0;
}
