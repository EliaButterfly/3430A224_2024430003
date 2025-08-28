#include <iostream>
#include <string>
using namespace std;

void par(int numero){

    if (numero % 2 == 0){
        
        cout<<"El numero: " << numero << " es par \n" <<endl;
    }else{
        cout<<"El numero: " << numero << " es impar \n"<<endl;
    }

    return;    
}


void longitud(string cadena) {
    int i;
    i = cadena.length(); 
    cout << "La longitud de la cadena es " << i << endl;

    return;
}


int main(){

    // es par
    int numero;

    cout<<"Ingrese un número: "<<endl;
    cin >> numero; // leer y almacenar
    cout <<"Numero ingresado:"<< numero << "\n" <<endl; // imprimir 
    cin.ignore();

    // usuario
    par(numero);

    // del 1 al 10
    for (int i = 1; i <= 10; i++) {
        par(i);
    }

        // string

    string cadena;
    cout << "\nIngrese una cadena de texto: " <<endl;
    getline(cin, cadena);
    longitud(cadena);


    string texto = "HolaMundo";
    cout << "\nTexto: " << texto<< endl;
    longitud(texto);
    return 0;

}