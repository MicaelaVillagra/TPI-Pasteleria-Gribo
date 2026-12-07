#include <iostream>
#include <cstring>
#include "MenuEmpleados.h"

using namespace std;

MenuEmpleados::MenuEmpleados()
    : Menu(4)
{
    setItem(1, "Cargar empleados");
    setItem(2, "Listar empleados");
    setItem(3, "Dar de baja un empleado");
    setItem(4, "Modificar un empleado");
}

void MenuEmpleados::run()
{
    int opcion;

    do
    {
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch(opcion)
        {
        case 1:
        {
            Empleados obj;
            obj.Cargar();

            int nuevoID= _archivo.contarRegistro()+1;
            obj.setID(nuevoID);


            if(_archivo.grabarRegistro(obj))
            {
                cout<<"Empleado N "<<nuevoID<<" guardado."<<endl;
            }
            else
            {
                cout<<"No se pudo guardar el empleado."<<endl;
            }
            break;
        }
        case 2:
        {
            _archivo.listarReg();
            break;
        }
        case 3:
        {
            _archivo.bajaRegistro();
            break;
        }
        case 4:
        {
            int id;
            cout<<"Ingrese el ID del empleado a modificar: ";
            cin>>id;

            int pos= _archivo.buscarRegistro(id);
            if(pos < 0)
            {
                cout<<"No existe un empleado con ese ID."<<endl;
                break;

            }

            Empleados obj= _archivo.leerRegistro(pos);
            if(obj.getEstado() == false)
            {
                cout<<"Ese empleado esta dado de baja."<<endl;
                break;
            }

            cout<<"Datos actuales: "<<endl;
            obj.Mostrar();

            int campo;
            cout<<"Que desea modificar? (1-Domicilio 2-Telefono 3-Oficio): ";
            cin>>campo;

            if(campo == 1)
            {
                char nuevoDomicilio[25];
                cout<<"Nuevo domicilio (max 24 caracteres): ";
                cin.ignore();
                cin.getline(nuevoDomicilio, 25);
                while(cin.fail() || strlen(nuevoDomicilio) == 0)
                {
                    if(cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                    cout << "Domicilio invalido. Ingrese hasta 24 caracteres: ";
                    cin.getline(nuevoDomicilio, 25);
                }
                obj.setDomicilio(nuevoDomicilio);
            }
            else if(campo == 2)
            {
                int nuevoTelefono;
                cout<<"Nuevo telefono: ";
                cin>>nuevoTelefono;
                if(nuevoTelefono <= 0)
                {
                    cout<<"El telefono debe ser mayor a 0 (cero)."<< endl;

                    break;
                }
                obj.setTelefono(nuevoTelefono);
            }
            else if(campo == 3)
            {
                char nuevoOficio[25];
                cout<<"Nuevo oficio: ";
                cin.ignore();
                cin.getline(nuevoOficio, 25);
                while(cin.fail() || strlen(nuevoOficio) == 0)
                {
                    if(cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                    cout << "Oficio invalido. Ingrese hasta 24 caracteres: ";
                    cin.getline(nuevoOficio, 25);
                }
                obj.setOficio(nuevoOficio);
            }
            else
            {
                cout<<"Opcion incorrecta."<<endl;
                break;
            }

            if(_archivo.modificarRegistro(obj, pos))
            {
                cout<<"Empleado modificado."<<endl;
            }
            else
            {
                cout<<"No se pudo modificar el empleado."<<endl;
            }
            break;
        }
        }
        if(opcion != 0)
        {
            pausar();

        }
    }
    while(opcion != 0);
}
