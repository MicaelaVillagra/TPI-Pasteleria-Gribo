#include <iostream>
#include <cstring>
#include "MenuClientes.h"

using namespace std;

MenuClientes::MenuClientes()
    : Menu(4)
{
    setItem(1, "Cargar clientes");
    setItem(2, "Listar Clientes");
    setItem(3, "Dar de baja un cliente");
    setItem(4, "Modificar un cliente");
}

void MenuClientes::run()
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
            Clientes obj;
            obj.Cargar();

            int nuevoID = _archivo.contarRegistro()+1;
            obj.setID(nuevoID);

            if(_archivo.grabarRegistro(obj))
            {
                cout<<"Cliente N " << nuevoID <<" guardado."<<endl;
            }
            else
            {
                cout<<"No se pudo guardar el cliente."<<endl;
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
            cout<<"Ingrese el ID del cliente a modificar: ";
            cin>>id;

            int pos= _archivo.buscarRegistro(id);
            if(pos < 0)
            {
                cout<<"No existe un cliente con ese ID."<<endl;
                break;
            }

            Clientes obj= _archivo.leerRegistro(pos);
            if(obj.getEstado() == false)
            {
                cout<<"Ese cliente esta dado de baja."<< endl;
                break;
            }

            cout<<"Datos actuales:"<<endl;
            obj.Mostrar();

            int campo;
            cout<<"Que desea modificar? (1-Domicilio 2-Telefono): ";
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

                    cout << "Demasiado largo. Ingrese un domicilio de hasta 24 caracteres: ";
                    cin.getline(nuevoDomicilio, 25);
                }
                obj.setDomicilio(nuevoDomicilio);
            }
            else if(campo == 2)
            {
                int nuevoTelefono;
                cout<< "Nuevo telefono: ";
                cin>>nuevoTelefono;
                if(nuevoTelefono <= 0)
                {
                    cout<<"El telefono debe ser mayor a 0 (cero)."<<endl;
                    break;
                }
                obj.setTelefono(nuevoTelefono);
            }
            else
            {
                cout<<"Opcion incorrecta."<<endl;
                break;
            }

            if(_archivo.modificarRegistro(obj, pos))
            {
                cout<<"Cliente modificado."<<endl;
            }
            else
            {
                cout<<"No se pudo modificar el cliente."<<endl;
            }
            break;
        }
        }
        if (opcion != 0)
        {
            pausar();
        }
    }
    while(opcion !=0);
}


