#include <iostream>
#include "MenuProductos.h"

using namespace std;

MenuProductos::MenuProductos()
    : Menu(3)
{
    setItem(1, "Cargar producto");
    setItem(2, "Listar productos");
    setItem(3, "Dar de baja un producto");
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

            if(obj.getPrecio() == 0)
            {
                cout<<"El precio debe ser mayor a 0 (cero)." << endl;
                break;
            }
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
        }
        if (opcion != 0)
        {
            pausar();
        }
    }
    while (opcion != 0);
}
