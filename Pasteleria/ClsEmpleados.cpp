#include <iostream>
#include <cstring>
#include "ClsPersona.h"
#include "ClsEmpleado.h"
using namespace std;

void Empleados:: setOficio(const char *o){

    if (strlen(o) > 0 && strlen(o) < 25)
    {
        strcpy(oficio, o);
    }
}

const char *Empleados:: getOficio(){

    return oficio;
}

void Empleados:: Cargar(){

    Persona::Cargar();
    cin.ignore();
    cout << "Oficio: ";
    cin.getline(oficio, 25);
}

void Empleados:: Mostrar(){

    Persona::Mostrar();
    cout << "Oficio: " << oficio << endl;
}

