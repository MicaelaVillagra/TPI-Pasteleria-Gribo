#include <iostream>
#include "MenuReabastecimiento.h"

using namespace std;

MenuReabastecimiento::MenuReabastecimiento()
    : Menu(4)
{
    setItem(1, "Registrar reabastecimiento");
    setItem(2, "Listar Reabastecimiento");
    setItem(3, "Dar de baja un reabastecimiento");
    setItem(4, "Modificar un reabastecimiento");
}

void MenuReabastecimiento::run()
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
            Reabastecimiento obj;
            obj.Cargar();

            int nuevoID = _archivo.contarRegistro() + 1;
            obj.setIDReabastecimiento(nuevoID);

            if (obj.getCantidad() == 0)
            {
                cout << "La cantidad debe ser mayor a 0 (cero)." << endl;
                break;
            }

            int posProd = _archivoProductos.buscarRegistro(obj.getIDProducto());
            if (posProd < 0)
            {
                cout << "No existe un producto con ese ID." << endl;
                break;
            }

            Productos prod = _archivoProductos.leerRegistro(posProd);
            if (prod.getEstado() == false)
            {
                cout << "Ese producto esta dado de baja." << endl;
                break;
            }

            if (_archivo.grabarRegistro(obj))
            {
                prod.setStock(prod.getStock() + obj.getCantidad());
                _archivoProductos.modificarRegistro(prod, posProd);
                cout << "Reabastecimiento N " << nuevoID << " registrado. Nuevo stock: " << prod.getStock() << endl;
            }
            else
            {
                cout << "No se pudo guardar el reabastecimiento." << endl;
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
                int id;
                cout << "Ingrese el ID del reabastecimiento a dar de baja: ";
                cin >> id;

                int pos = _archivo.buscarRegistro(id);
                if (pos < 0)
                {
                    cout << "No existe un reabastecimiento con ese ID." << endl;
                    break;
                }

                Reabastecimiento obj = _archivo.leerRegistro(pos);
                if (obj.getEstado() == false)
                {
                    cout << "Ese reabastecimiento ya esta dado de baja." << endl;
                    break;
                }

                int posProd = _archivoProductos.buscarRegistro(obj.getIDProducto());
                if (posProd < 0)
                {
                    cout << "No existe el producto de este reabastecimiento." << endl;
                    break;
                }

                Productos prod = _archivoProductos.leerRegistro(posProd);
                if (prod.getStock() - obj.getCantidad() < 0)
                {
                    cout << "No se puede dar de baja: el stock quedaria negativo. Stock actual: " << prod.getStock() << endl;
                    break;
                }

                obj.setEstado(false);
                if (_archivo.modificarRegistro(obj, pos))
                {
                    prod.setStock(prod.getStock() - obj.getCantidad());
                    _archivoProductos.modificarRegistro(prod, posProd);
                    cout << "Reabastecimiento dado de baja. Nuevo stock: " << prod.getStock() << endl;
                }
                else
                {
                    cout << "No se pudo dar de baja el reabastecimiento." << endl;
                }
                break;
            }
        case 4:
        {
            int id;
            cout<<"Ingrese el ID del reabastecimiento a modificar: ";
            cin>>id;

            int pos = _archivo.buscarRegistro(id);
            if(pos < 0)
            {
                cout<<"No existe un reabastecimiento con ese ID" <<endl;
                break;
            }
            Reabastecimiento obj = _archivo.leerRegistro(pos);
            if(obj.getEstado() == false)
            {
                cout<<"Ese reabastecimiento esta dado de baja."<<endl;
                break;
            }
            cout<<"Datos actuales: " <<endl;
            obj.Mostrar();

            int campo;
            cout<<"¿Que desea modificar? (1-Cantidad 2-Fecha): ";
            cin>> campo;

            if(campo == 1)
            {
                int nuevaCant;
                cout << "Nueva cantidad : ";
                cin>> nuevaCant;
                if(nuevaCant <=0)
                {
                    cout << "La cantidad debe ser mayor a 0 (cero)."<<endl;
                    break;
                }
                int posProd = _archivoProductos.buscarRegistro(obj.getIDProducto());
                if(posProd < 0)
                {
                    cout<<"No existe el producto de este reabastecimiento." <<endl;
                    break;
                }

                Productos prod = _archivoProductos.leerRegistro(posProd);
                int diferencia = nuevaCant - obj.getCantidad();
                if (prod.getStock() + diferencia < 0)
                {
                    cout << "No se puede: el stock quedaria negativo. Stock actual: " << prod.getStock() << endl;
                    break;
                }

                obj.setCantidad(nuevaCant);

                if(_archivo.modificarRegistro(obj, pos))
                {
                    prod.setStock(prod.getStock() + diferencia);
                    _archivoProductos.modificarRegistro(prod, posProd);
                    cout << "Reabastecimiento modificado. Nuevo stock: " << prod.getStock() << endl;
                }
                else
                {
                    cout << "No se pudo modificar el reabastecimiento." << endl;
                }
            }
            else if (campo == 2)
            {
                Fecha nuevaFecha;
                cout << "Nueva fechs : " <<endl;
                nuevaFecha.Cargar();
                obj.setFechaIngreso(nuevaFecha);

                if(_archivo.modificarRegistro(obj, pos))
                {
                    cout<<"Reabastecimiento modificado."<<endl;
                }
            }
            else
            {
                cout<<"Opcion Incorrecta." <<endl;
            }
            break;
        }
        }

        if (opcion != 0)
        {
            pausar();
        }
    }
    while(opcion != 0);
}
