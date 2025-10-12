# Laboratorio 4 – Árboles Binarios (Ulloa, Elia)

Programa en **C++** que implementa un **árbol binario de búsqueda** usando **struct**, con operaciones de inserción, eliminación, modificación y recorridos, además de visualización con Graphviz.

## Características
- Inserta valores respetando la regla BST: menores a la izquierda, mayores a la derecha.  
- Elimina valores considerando tres casos: hoja, un hijo o dos hijos (usa sucesor in-order).  
- Modifica valores verificando duplicados.  
- Recorridos:
  - **Preorden**: nodo → izquierda → derecha  
  - **Inorden**: izquierda → nodo → derecha (produce secuencia ordenada)  
  - **Postorden**: izquierda → derecha → nodo  
- Visualización del árbol en PNG mediante **Graphviz**, incluyendo nodos “null” para hijos ausentes.  
- Libera toda la memoria ocupada por los nodos al salir.  

## Archivos generados
- `grafo.dot`: archivo .dot para Graphviz.  
- `grafo.png`: imagen del árbol generado.  

## Cómo compilar y ejecutar
```bash
g++ Ulloa_Elia_Laboratorio4.cpp -o arbol
./arbol
