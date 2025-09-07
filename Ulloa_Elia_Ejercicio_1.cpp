/*Escriba un programa en C++ que permita almacenar la informaci´on de los pacientes (estructura) en
un arreglo. Dentro de la funci´on main debe incorporar los ejemplos de “pacientes” utilizados anteriormente,
almacenarlos en el arreglo y entregar la informaci´on de cada uno de ellos por la salida est´andar.*/

#include <iostream>
using namespace std;

struct Paciente{
    char nombre[50]; 
    int edad;
    float peso;
    float altura;
};

int main(){

    Paciente pacientes[3]= {
        {"Tim Burton", 67, 80.2, 1.82},
        {"J.R.R Tolkien",81, 97.1, 1.74},
        {"Isaac Asimov",72, 88.3, 1.75},
    };

    for (int i = 0; i < 3; i++) {
            cout << "Paciente " << i + 1 << ":" << endl;
            cout << "  Nombre: " << pacientes[i].nombre << endl;
            cout << "  Edad:   " << pacientes[i].edad << " años" << endl;
            cout << "  Peso:   " << pacientes[i].peso << " kg" << endl;
            cout << "  Altura: " << pacientes[i].altura << " m" << endl;

        }

    return 0;
}