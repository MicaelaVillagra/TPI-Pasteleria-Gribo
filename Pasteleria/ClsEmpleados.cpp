#include <iostream>
#include <cstring>
#include "ClsPersona.h"
#include "ClsEmpleado.h"
using namespace std;

void Empleados:: setOficio(const char *o)
{

    if (strlen(o) > 0 && strlen(o) < 25)
    {
        strcpy(oficio, o);
    }
}

const char *Empleados:: getOficio()
{

    return oficio;
}

void Empleados:: Cargar()
{

    Persona::Cargar();
    cin.ignore();
    cout << "Oficio (max 24 caracteres): ";
    cin.getline(oficio, 25);
    while (cin.fail() || strlen(oficio) == 0)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Oficio invalido. Ingrese nuevamente, hasta a 24 caracteres: ";
        cin.getline(oficio, 25);
    }
}

    void Empleados:: Mostrar()
    {

        Persona::Mostrar();
        cout << "Oficio: " << oficio << endl;
    }

