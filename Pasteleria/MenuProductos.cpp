#include <iostream>
#include <cstring>
#include "MenuProductos.h"

using namespace std;

MenuProductos::MenuProductos()
    : Menu(4)
{
    setItem(1, "Cargar producto");
    setItem(2, "Listar productos");
    setItem(3, "Dar de Baja un producto");
    setItem(4, "Dar de Alta un producto");
    setItem(5, "Modificar un producto");
}

void MenuProductos::run()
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
            Productos obj;
            obj.Cargar();

            int nuevoID = _archivo.contarRegistro() + 1;
            obj.setIdProducto(nuevoID);

            if(_archivo.grabarRegistro(obj))
            {
                cout<< "Producto N " << nuevoID << " guardado." <<endl;
            }
            else
            {
                cout<< "No se pudo guardar el producto." << endl;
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
            Productos obj;
            int opc, pos;
            cout<<"SELECCIONE LA ID DE PRODUCTO A DAR DE ALTA: "<<endl;
            cin>>opc;
            pos=_archivo.buscarRegistro(opc);
            obj=_archivo.leerRegistro(pos);
            if (obj.getEstado()==true){
                cout<<"EL PRODUCTO YA ESTA ACTIVO"<<endl;
                break;
            }
            obj.setEstado(true);
            _archivo.modificarRegistro(obj, pos);
            cout<<"EL PRODUCTO FUE DADO DE ALTA."<<endl;
        }

        break;
        case 5:
        {
            int id;
            cout<< "Ingrese el ID del producto a modificar: ";
            cin>> id;

            int pos = _archivo.buscarRegistro(id);
            if(pos < 0)
            {
                cout << "No existe un producto con ese ID."<< endl;
                break;
            }

            Productos obj = _archivo.leerRegistro(pos);
            if (obj.getEstado() == false)
            {
                cout << "Ese producto esta dado de baja." << endl;
                break;
            }

            cout << "Datos actuales:" <<endl;
            obj.Mostrar();

            int campo;
            cout<<"¿Que desea modificar? (1-Nombre 2-Precio):";
            cin>>campo;

            if(campo == 1)
            {
                char nombre[25];
                cout<<"Nuevo nombre (max 24 caracteres): ";
                cin.ignore();
                cin.getline(nombre, 25);
                while (cin.fail() || strlen(nombre) == 0)
                {
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }
                    cout << "Nombre invalido. Ingrese hasta 24 caracteres: ";
                    cin.getline(nombre, 25);
                }
                obj.setNombre(nombre);
            }
            else if(campo == 2)
            {
                float precio;
                cout<<"Nuevo precio: ";
                cin>> precio;
                if(precio <=0)
                {
                    cout<<"El precio debe ser mayor a 0 (cero)."<<endl;
                    break;
                }
                obj.setPrecio(precio);
            }
            else
            {
                cout<<"Opcion incorrecta."<<endl;
                break;
            }
            if(_archivo.modificarRegistro(obj, pos))
            {
                cout<<"Producto modificado." <<endl;
            }
            else
            {
                cout<<"No se pudo modificar el producto." <<endl;
            }
            break;
        }
        }
        if (opcion != 0)
        {
            pausar();
        }
    }
    while (opcion != 0);
}
