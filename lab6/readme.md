# Algoritmo de Dijkstra

## Descripción
Este laboratorio implementa el **Algoritmo de Dijkstra**, un método utilizado para encontrar el **camino más corto** desde un nodo inicial hacia todos los demás nodos de un grafo ponderado.

El grafo se representa mediante una **matriz de adyacencia**, donde cada número indica el peso o la distancia entre dos vértices.  
El programa solicita estos datos al usuario, muestra la matriz ingresada y luego calcula las distancias mínimas desde el nodo de inicio.

---

## Autoría
**Nombre:** Elia Ulloa Vásquez  
**Carrera / Asignatura:** Ingeniería Civil en Bioinformática — Estructura de Datos  
**Universidad:** Universidad de Talca  
**Fecha:** [8 de Noviembre]

---

## Funcionamiento
1. El usuario ingresa el número de nodos del grafo (`V`).  
2. Luego introduce los valores de la **matriz de adyacencia VxV**.  
3. Se pide el nodo de inicio.  
4. El programa ejecuta el **Algoritmo de Dijkstra** para mostrar la distancia mínima desde ese nodo hasta los demás.

---

## Ejemplo de entrada
Ingrese el número de nodos: 4
Ingrese la matriz 4x4:
0 2 0 6
2 0 3 8
0 3 0 0
6 8 0 0
Ingrese el nodo de inicio para Dijkstra: 0

---

## 📊 Ejemplo de salida
Matriz ingresada:
0 2 0 6
2 0 3 8
0 3 0 0
6 8 0 0

Resultados del algoritmo de Dijkstra:
Distancia mínima desde el nodo 0 hasta el nodo 0: 0
Distancia mínima desde el nodo 0 hasta el nodo 1: 2
Distancia mínima desde el nodo 0 hasta el nodo 2: 5
Distancia mínima desde el nodo 0 hasta el nodo 3: 6


---

## 🧠 Conceptos importantes
- **V:** cantidad de vértices o nodos.  
- **INF:** valor que representa una distancia infinita o inalcanzable.  
- **matriz[i][j]:** peso de la arista que une el vértice *i* con el vértice *j*.  
- **distancia:** arreglo donde se almacenan las distancias más cortas calculadas.

---

## 🧰 Compilación y ejecución
Para compilar y ejecutar desde la terminal:

```bash
g++ -Wall Ulloa_Elia_Lab6.cpp -o Ulloa_Elia_Lab6
./Ulloa_Elia_Lab6
