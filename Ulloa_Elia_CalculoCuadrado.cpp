#include <iostream>

double square(double x) { //square es solo el nombre de la funcion, en programacion se usa como expresion matematica
    return x * x;
}

int main() {
    std::cout << "El cuadrado de 5 es: " << square(5) << "\n";
    return 0;
}
