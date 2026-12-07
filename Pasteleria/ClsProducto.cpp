#include <iostream>
#include <cstring>
#include "ClsProducto.h"
using namespace std;


Productos::Productos()
{
    _idProducto = 0 ;
    strcpy(_nombre, "");
    _precio= 0;
    _stock = 0;
    _estado = true;
}

Productos::Productos(int id,const char *n, float p, int s, bool e )
{
    setIdProducto(id);
    setNombre(n);
    setPrecio(p);
    setStock(s);
    setEstado(e);
}

void Productos::setIdProducto(int id)
{
    if(id >0)
    {
        _idProducto = id;
    }
}

void Productos::setNombre(const char *n)
{
    if (strlen(n) > 0 && strlen(n) < 25)
    {
        strcpy(_nombre, n);
    }
}
void Productos::setPrecio(float p)
{
    if(p > 0)
    {
        _precio = p;
    }
}

void Productos::setStock(int s)
{
    if(s >= 0)
    {
        _stock = s;
    }
}

void Productos::setEstado(bool e)
{
    _estado = e;
}

int Productos::getIdProducto()
{
    return _idProducto;

}

const char *Productos::getNombre()
{
    return _nombre;
}

float Productos::getPrecio()
{
    return _precio;
}

int Productos::getStock()
{
    return _stock;
}

bool Productos::getEstado()
{
    return _estado;
}

void Productos::Cargar()
{
    int s;
    char n[25];
    float p;

    cout<<"Ingrese nombre (max 24 caracteres): ";
    cin.ignore();
    cin.getline(n,25);
    while(cin.fail() || strlen(n) == 0)
    {
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout<< "Nombre invalido. Ingrese hasta 24 caracteres: ";
        cin.getline(n,25);
    }
    setNombre(n);

    cout<<"Precio: ";
    cin>>p;
    while(cin.fail() || p <= 0)
    {
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout<<"Precio invalido. Ingrese un numero mayor a 0: ";
        cin>>p;
    }
    setPrecio(p);

    cout<<"Stock inicial: ";
    cin>>s;
    while(cin.fail() || s < 0)
    {
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cout<<"Stock invalido. Ingrese un numero entero, 0 o mayor: ";
        cin>>s;
    }
    setStock(s);

    setEstado(true);
}

void Productos::Mostrar()
{
    cout<<"ID Producto : "<< _idProducto <<endl;
    cout<<"Producto : " << _nombre<<endl;
    cout<<"Precio Producto : " <<  _precio <<endl;
    cout<<"Cantidad disponible : " << _stock << endl;;
}
