#include <iostream>
#include <cstring>
#include "ClsPersona.h"

using namespace std;

void Persona::setID(int id)
{
    if (id > 0)
    {
        _ID = id;
    }
}

void Persona::setNombre(const char *nombre)
{
    if (strlen(nombre) > 0 && strlen(nombre) < 25)
    {
        strcpy(_nombreApellido, nombre);
    }
}

void Persona::setDomicilio(const char *domicilio)
{
    if(strlen(domicilio) > 0 && strlen(domicilio) < 25)
    {
        strcpy(_domicilio, domicilio);
    }
}

void Persona::setTelefono(int telefono)
{
    if (telefono > 0)
    {
        _telefono = telefono;
    }
}

void Persona::setEstado(bool estado)
{
    _estado = estado;
}

int Persona::getID()
{
    return _ID;
}

const char *Persona::getNombre()
{
    return _nombreApellido;
}

const char *Persona::getDomicilio()
{
    return _domicilio;
}

int Persona::getTelefono()
{
    return _telefono;
}

bool Persona::getEstado()
{
    return _estado;
}

void Persona::Cargar()
{
    cin.ignore();
    cout<<"Nombre y apellido (max 24 caracteres): ";
    cin.getline(_nombreApellido, 25);
    while(cin.fail() || strlen(_nombreApellido) == 0)
    {
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout <<" Nombre invalido. Ingrese nuevamente, hasta 24 caracteres: ";
        cin.getline(_nombreApellido,25);
    }

    cout<<"Domicilio (max 24 caracteres): ";
    cin.getline(_domicilio, 25);
    while (cin.fail() || strlen(_domicilio) == 0)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout << "Domicilio invalido. Ingrese nuevamente, hasta 24 caracteres: ";
        cin.getline(_domicilio, 25);
    }

    cout<<"Telefono: ";
    cin>>_telefono;
    while(cin.fail() || _telefono <= 0)
    {
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout<<"Telefono invalido. Ingrese solo numeros, mayor a 0: ";
        cin>>_telefono;
    }
        _estado = true;
}
void Persona::Mostrar()
{
    cout<<"ID: "<< _ID <<endl;
    cout<<"Nombre y apellido: "<< _nombreApellido <<endl;
    cout<<"Domicilio: "<< _domicilio <<endl;
    cout<<"Telefono: "<< _telefono <<endl;
}
