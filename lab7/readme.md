
---

## **README para Prim (`lab/Prim/README.md`)**

```markdown
# Algoritmo de Prim (Árbol de Expansión Mínima)

## Descripción
Este laboratorio implementa el **Algoritmo de Prim**, el cual permite construir el **Árbol de Expansión Mínima (MST)** de un grafo ponderado y conexo.  
El objetivo del algoritmo es **unir todos los nodos con el menor costo total posible**, evitando ciclos.

El grafo se representa con una **matriz de adyacencia**, donde cada número indica el peso de la conexión entre vértices.

---

## Autoría
**Nombre:** Elia Ulloa Vásquez  
**Carrera / Asignatura:** Ingeniería Civil en Bioinformática — Estructura de Datos  
**Universidad:** Universidad de Talca  
**Fecha:** [Coloca la fecha de entrega o compilación]

---

## Funcionamiento
1. El usuario ingresa el número de nodos del grafo (`V`).  
2. Luego introduce los valores de la **matriz de adyacencia VxV**.  
3. El programa muestra la matriz ingresada.  
4. Se ejecuta el **Algoritmo de Prim**, que genera el árbol de expansión mínima mostrando sus aristas y costo total.

---

## Ejemplo de entrada
Ingrese el número de nodos: 4
Ingrese la matriz 4x4:
0 2 0 6
2 0 3 8
0 3 0 0
6 8 0 0

---

## Ejemplo de salida
Matriz ingresada:
0 2 0 6
2 0 3 8
0 3 0 0
6 8 0 0

Resultados del algoritmo de Prim:
0 - 1 (peso 2)
1 - 2 (peso 3)
0 - 3 (peso 6)
Costo total del árbol: 11


---

## Conceptos importantes
- **MST (Minimum Spanning Tree):** árbol que conecta todos los vértices con el menor costo total.  
- **llave[i]:** almacena el peso mínimo que conecta el nodo *i* al conjunto ya incluido en el MST.  
- **padre[i]:** guarda el nodo anterior en el árbol.  
- **mstSet:** conjunto de nodos ya incluidos en el árbol.

---

## Compilación y ejecución
Compilar y ejecutar desde la terminal:

```bash
g++ -Wall Ulloa_Elia_lab7 -o Ulloa_Elia_lab7
./prim
