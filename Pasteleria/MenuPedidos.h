#ifndef MENUPEDIDOS_H_INCLUDED
#define MENUPEDIDOS_H_INCLUDED
#include "Menu.h"
#include "ArchivoCabeceraPedidos.h"
#include "ArchivoDetallePedidos.h"
#include "ArchivoProductos.h"
#include "ArchivoClientes.h"
#include "ArchivoEmpleados.h"

class MenuPedidos : public Menu
{
public:
    MenuPedidos();
    void run();
private:
    ArchivoCabeceraPedidos _archivoCabecera;
    ArchivoDetallePedidos _archivoDetalle;
    ArchivoProductos _archivoProductos;
    ArchivoClientes _archivoClientes;
    ArchivoEmpleados _archivoEmpleados;
};

#endif // MENUPEDIDOS_H_INCLUDED
