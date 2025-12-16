# Laboratorio 9: Métodos de Búsqueda Hash

## Autor

**Nombre:** Elia Ulloa Vásquez
**Asignatura:** Algoritmos y Estructura de Datos  
**Carrera:** Ingeniería Civil en Bioinformática  
**Universidad:** Universidad de Talca – Facultad de Ingeniería

------
## Descripción

Este proyecto implementa la estructura de **Tablas Hash** (Transformación de Claves) y cuatro métodos fundamentales para la resolución de colisiones, siguiendo los requerimientos de la pauta del Laboratorio 9:

1.  **Prueba Lineal (L)**
2.  **Prueba Cuadrática (C)**
3.  **Doble Dirección Hash (D)**
4.  **Encadenamiento (E)**

El programa realiza la carga automática de 15 registros iniciales y luego ofrece un menú interactivo para ingresar nuevos elementos y realizar búsquedas, proporcionando trazabilidad completa (posición inicial, colisión y desplazamiento final) en cada operación.

-----
## Funciones Principales

### 1\. Funciones Hash

  - **`funcion_hash(int valor)`**: Función Hash principal. Utiliza el método de división $H(K) = K \pmod{20}$ para obtener la posición inicial.
  - **`segunda_funcion_hash(int key)`**: Función Hash secundaria, utilizada solo para el método **D** (Doble Hash). Utiliza $H'(K) = 7 - (K \pmod{7})$.


### 2\. Métodos

Método
**Lineal (L)**: "Sondeo Lineal. En caso de colisión en H(K), se examinan consecutivamente las siguientes posiciones: (H(K)+1)(modN),(H(K)+2)(modN), etc. Tiende a crear clusters primarios de datos."
**Cuadrática (C)**:"Sondeo Cuadrático. En caso de colisión, se examinan posiciones que se alejan cuadráticamente de la inicial: (H(K)+i2)(modN), donde i=1,2,3... Reduce los clusters primarios, pero puede crear clusters secundarios."
**Doble Hash (D)**:"Doble Dispersión. Utiliza una segunda función Hash, H′(K), para determinar el tamaño del paso. La secuencia de sondeo es (H(K)+i⋅H′(K))(modN). Es uno de los métodos más efectivos para evitar el agrupamiento."
**Encadenamiento (E)**:Listas Ligadas. Los elementos que colisionan en la misma dirección H(K) se almacenan en una lista ligada que cuelga de esa posición de la tabla. 


### 3\. Trazabilidad y Reporte 

Las funciones de inserción y búsqueda están diseñadas para cumplir con el requisito de trazabilidad:

  - **Reporte de Colisión:** Al ocurrir una colisión, se imprime la posición de la colisión, la posición inicial de la clave y el desplazamiento final.
  - **Impresión del Estado:** Se utiliza `imprimir_tabla(tabla[])` después de cada inserción para mostrar el estado actual de la tabla Hash.

-----

## Ejecución del Programa

### Compilación

```bash
g++ Ulloa_Elia_Lab9.cpp -o Ulloa_Elia_Lab9
```

### Ejemplo de flujo de trabajo:
    El programa requiere un argumento de línea de comandos para seleccionar el método de resolución de colisiones a utilizar: **L**, **C**, **D** o **E**. 
    ```
1.  **Ejecutar:** El programa realiza la carga inicial de las 15 claves (23, 42, 5, etc.) para el método seleccionado.
    ```bash
    ./Ulloa_Elia_Lab9
    ```
2.  **Menú:** Tras la carga inicial, se inicia el menú interactivo:
    ```
    1. Ingresar
    2. Buscar
    3. Salir
    ```
Se imprimen la colisión y el desplazamiento.

**Notas:**

  - Utiliza un arreglo de punteros a `Nodo` para el método E (Encadenamiento).
  - El `main` contiene la lista de claves iniciales y la lógica para la carga automática.


```cpp
    // Registros entregados por la pauta
    int claves_iniciales[] = {
        23, 42, 5, 66, 14, 43, 59, 81,
        37, 49, 28, 55, 94, 80, 64
    };
```