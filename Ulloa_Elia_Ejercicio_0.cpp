#include <iostream>
using namespace std;

struct Paciente{
    char nombre[50]; 
    int edad;
    float peso;
    float altura;
};

int main(){

    Paciente nombre1= {"Tim Burton", 67, 80.2, 1.82};
    Paciente nombre2= {"J.R.R Tolkien",81, 97.1, 1.74};
    Paciente nombre3= {"Isaac Asimov",72, 88.3, 1.75};

    cout<<"\n Paciente 1:"
    cout<<nombre1.nombre<<endl;
    cout<<nombre1.edad<<endl;
    cout<<nombre1.peso<<endl;
    cout<<nombre1.altura<<endl;

    cout<<"\n Paciente 2:"
    cout<<nombre2.nombre<<endl;
    cout<<nombre2.edad<<endl;
    cout<<nombre2.peso<<endl;
    cout<<nombre2.altura<<endl;

    cout<<"\n Paciente 3:/n"
    cout<<nombre3.nombre<<endl;
    cout<<nombre3.peso<<endl;
    cout<<nombre3.edad<<endl;
    cout<<nombre3.altura<<endl;

    return 0;
}