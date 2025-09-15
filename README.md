README – Puerto Seco (Gestión de Contenedores)

1.-Funcionamiento:
Este programa simula un puerto seco donde se almacenan contenedores en pilas. Permite:
Ingresar contenedores manualmente, eligiendo la pila destino (segun las cantidades <n> y <m>)
o automáticamente, colocándolos en la primera pila disponible.
Retirar un contenedor que indique el usuario; los contenedores que estén encima se reubican en otras pilas libres.
Mostrar el estado actual de las pilas.
No se exceden la cantidad máxima de contenedores por pila (n) ni el número de pilas (m) que se ingrearon por el usuario en la terminal (./puertoSeco <n> <m>).

2.- Requisitos previos:
Editor de texto(yo uso VSCODE)
Compilador de C++(yo uso g++).

3.- Uso del programa:
 -Compilar:
g++ -Wall puertoSeco.cpp -o puertoSeco

 -Ejecutar:
./puertoSeco <n> <m>
dónde:
<n> → número máximo de contenedores por pila.
<m> → número de pilas del puerto.

 -Ejemplo:
./puertoSeco 3 4
Cada pila tendrá hasta 3 contenedores.
El puerto tendrá 4 pilas en total.

Además, al ejecutar el programa, se mostrará un menú:
Ingreso manual
Ingreso automático
Retirar contenedor
Mostrar estado
Salir

4- Consideraciones especiales:
Para retirar un contenedor, se mueven los que están encima a otras pilas libres. 
La memoria se maneja dinámicamente según los valores n y m ingresados.
No se permite ingresar más contenedores o pilas que excedan los máximos n y m. 
Se implementaron validaciones de tipo de dato pertinentes.