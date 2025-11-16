# Laboratorio 8 - Métodos de Ordenamiento Interno

## Autor
**Nombre:** Elia Ulloa Vásquez  
**Asignatura:** Algoritmos y Estructuras de Datos  
**Carrera:** Ingeniería Civil en Bioinformática  
**Universidad:** Universidad de Talca - Facultad de Ingeniería  

## Descripción
Este laboratorio implementa cinco algoritmos de ordenamiento interno sobre un conjunto de elementos generados aleatoriamente:

- **Burbuja**
- **Inserción**
- **Selección**
- **Shellsort**
- **Quicksort** 

El programa mide el tiempo que tarda cada algoritmo en ordenar los mismos datos y puede mostrar los arreglos antes y después de ser ordenados.

Los usuarios pueden ejecutar el programa indicando:
1. La cantidad de elementos `N` (entero positivo).  
2. Un parámetro `s` o `n` para mostrar o no los arreglos.

Ejemplos:
- `./verificacion 6 s` → 6 elementos, muestra los vectores  
- `./verificacion 10000 n` → 10.000 elementos, no muestra los vectores

---

## Funciones principales

1. **burbuja(int A[], int N)**  
   Ordena un arreglo `A` de tamaño `N` mediante el método burbuja.

2. **insercion(int A[], int N)**  
   Ordena un arreglo `A` usando inserción.

3. **seleccion(int A[], int N)**  
   Ordena un arreglo `A` seleccionando el menor elemento restante y colocándolo en la posición correcta.

4. **shellsort(int A[], int N)**  
   Ordenamiento por Shell. Compara y reacomoda elementos a intervalos decrecientes.

5. **quicksort_iterative(int A[], int N)**  
   Versión recursiva confiable de Quicksort. Divide el arreglo en subarreglos usando un pivote y aplica Quicksort a cada subarreglo.

6. **Wrappers de tiempo**  
   Cada algoritmo tiene un wrapper `time_ms_<algoritmo>()` que devuelve el tiempo en milisegundos que tarda en ordenar el arreglo original.

---

## Ejemplo Compilación 

g++ -Wall Ulloa_Elia_lab8.cpp -o Ulloa_Elia_lab8
elia_butterfly@Brisbellia:~/Workspace/miweb/lab8$ ./Ulloa_Elia_lab8 6 s

---

## Ejemplo de ejecución

elia_butterfly@Brisbellia:~/Workspace/miweb/lab8$ ./verificacion 6 s
a[0]=8866 a[1]=5740 a[2]=5925 a[3]=300 a[4]=8264 a[5]=7125
-----------------------------------------
-----------------------------------------
Metodo |Tiempo
-----------------------------------------
Burbuja |0.001 milisegundos
Insercion |0.001 milisegundos
Seleccion |0.001 milisegundos
Shellsort |0.001 milisegundos
Quicksort |0.001 milisegundos
-----------------------------------------
>> START sorted_copy_by Burbuja
>> END sorted_copy_by Burbuja
Burbuja a[0]=300 a[1]=5740 a[2]=5925 a[3]=7125 a[4]=8264 a[5]=8866
>> START sorted_copy_by Insercion
>> END sorted_copy_by Insercion
Insercion a[0]=300 a[1]=5740 a[2]=5925 a[3]=7125 a[4]=8264 a[5]=8866
>> START sorted_copy_by Seleccion
>> END sorted_copy_by Seleccion
Seleccion a[0]=300 a[1]=5740 a[2]=5925 a[3]=7125 a[4]=8264 a[5]=8866
>> START sorted_copy_by Shellsort
>> END sorted_copy_by Shellsort
Shellsort a[0]=300 a[1]=5740 a[2]=5925 a[3]=7125 a[4]=8264 a[5]=8866
>> START sorted_copy_by Quicksort
>> END sorted_copy_by Quicksort
Quicksort a[0]=300 a[1]=5740 a[2]=5925 a[3]=7125 a[4]=8264 a[5]=8866




