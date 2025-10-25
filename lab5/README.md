Proyecto AVL para términos GO

Este proyecto implementa un árbol AVL en C++ para manejar términos Gene Ontology (GO) a partir de un archivo CSV. Permite insertar, buscar, modificar y eliminar nodos, además de generar un grafo visual con Graphviz.

Archivos
grafo.txt : Archivo generado automáticamente para Graphviz.
grafo.png : Imagen del árbol generada por Graphviz.
funciones_GO.csv : CSV de ejemplo con términos GO (se usan máximo 12 términos según la pauta).

Funcionalidades
Cargar CSV: Lee un archivo CSV con formato GO;Function;Score y lo inserta en el AVL.
Insertar nodo: Añade manualmente un término GO al árbol.
Buscar nodo: Consulta por código GO y muestra su función, score y FE.
Modificar nodo: Cambia la función y el score de un nodo existente.
Eliminar nodo: Borra un nodo por código GO.
Imprimir InOrden: Muestra los términos ordenados por GO.
Generar grafo: Crea un archivo .txt compatible con Graphviz y genera la imagen .png del árbol.

Cómo usar
Compilar:
g++ Ulloa_Elia_Labratorio5.cpp -o Ulloa_Elia_Labratorio5

Ejecutar (opcionalmente con CSV):

./Ulloa_Elia_Labratorio5 funciones_GO.csv

Si no se pasa CSV, se pueden insertar nodos manualmente desde el menú.

Notas
Se respetan las 12 inserciones máximas según la pauta del laboratorio.
El FE (factor de equilibrio) se calcula como altura(izq) - altura(der) y se actualiza automáticamente tras cada operación.
Se incluyen rotaciones LL, RR, LR, RL para mantener el balance AVL.
Se omiten líneas vacías, encabezados y duplicados al cargar CSV.