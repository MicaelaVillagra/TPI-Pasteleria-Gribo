#include <iostream>
#include "MenuPedidos.h"

using namespace std;

MenuPedidos::MenuPedidos(): Menu(4){

    setItem(1,"Cargar Cabecera y Detalle de pedidos");
    setItem(2,"Listar Cabecera y Detalle de pedidos");
    setItem(3,"Dar de baja una cabecera y detalle de pedido");
    setItem(4,"Modificar una cabecera y sus detalles");
}

void MenuPedidos::run(){

    int opcion;

    do{
        dibujarMenu();
        opcion = obtenerRespuesta();

        switch(opcion){

        case 1:
        {
            CabeceraPedido obj;
            int cantReg = _archivoCabecera.contarRegistro();
            obj.setIDPedido(cantReg+1);
            obj.Cargar();
            if(_archivoCabecera.buscarRegistro(obj.getIDPedido()) >= 0){
                cout << "Ya existe un pedido con ese ID." << endl;
            }


///         ***************
            int posEmp = _archivoEmpleados.buscarRegistro(obj.getIDEmpleado());
            if(posEmp < 0){
                cout<<"No existe un empleado con ese ID."<<endl;
                break;
            }
            Empleados emp = _archivoEmpleados.leerRegistro(posEmp);
            if(emp.getEstado() == false){
                cout<<"Ese empleado esta dado de baja."<<endl;
                break;
            }
            int posCli = _archivoClientes.buscarRegistro(obj.getIDCliente());
            if(posCli < 0){
                cout<<"No existe un cliente con ese ID."<<endl;
                break;
            }
            Clientes cli = _archivoClientes.leerRegistro(posCli);
            if(cli.getEstado() == false){
                cout<<"Ese cliente esta dado de baja."<<endl;
                break;
            }
            cout<<"INCLUYA UN DETALLE A ESTA CABECERA "<<endl;
            DetallePedido obj2, obj3;
            CabeceraPedido cab;
            int cantReg2 = _archivoDetalle.contarRegistro();
            int contIDPedido=0, counter=1;
            for (int j=0;j<cantReg2;j++){
                obj3=_archivoDetalle.leerRegistro(j);
                if (obj3.getIDPedido()>contIDPedido){
                    contIDPedido=obj3.getIDPedido();
                    counter++;
                }
            }
            obj2.setIDPedido(obj.getIDPedido());
            bool existePedido;
            int cantCabeceras, contIDDetalle=0;
            int posProd, repetir=0;
            int cantGuardados=0;
            while (repetir!=2){
                contIDDetalle++;
                obj2.setIDDetalle(contIDDetalle);
                obj2.Cargar();

                posProd=_archivoProductos.buscarRegistro(obj2.getIDProducto());
                if(posProd < 0){
                    cout<<"No existe un producto con ese ID"<< endl;
                    break;
                }
                Productos prod=_archivoProductos.leerRegistro(posProd);
                if(prod.getEstado() == false){
                    cout<<"Ese producto esta dado de baja"<< endl;
                    break;
                }
                if(obj2.getCantidad() <= 0){
                    cout<<"La cantidad debe ser mayor a 0 (cero)"<< endl;
                    break;
                }
                if(obj2.getCantidad() > prod.getStock()){
                    cout<<"Stock insuficiente. Stock disponible:"<< prod.getStock()<< endl;
                    break;
                }
                if(_archivoDetalle.grabarRegistro(obj2)){
                    prod.setStock(prod.getStock() - obj2.getCantidad());
                    _archivoProductos.modificarRegistro(prod, posProd);
                    cout<<"Detalle guardado. Nuevo stock: "<< prod.getStock()<<endl;
                        cantGuardados++;
                }
                else{
                    cout<<"No se pudo guardar el detalle"<< endl;
                    break;
                }
                cout<<"QUIERE INGRESAR UN PRODUCTO MAS?"<<endl<<"1 = SI"<<endl<<"2 = NO"<<endl;
                cin>>repetir;
            }
                if(cantGuardados==0){
                cout <<"El pedido no tiene productos. No se guardo."<<endl;
                break;
                }
            if(_archivoCabecera.grabarRegistro(obj)){
                cout << "Cabecera guardada." << endl;
            } else{
                cout << "No se pudo guardar la cabecera." << endl;
                break;
            }
            break;
        }

        case 2:
        {
            cout<<endl<<"*******CABECERA*******"<<endl;
            _archivoCabecera.listarReg();
            cout<<endl<<"*******DETALLE*******"<<endl;
            _archivoDetalle.listarReg();
            break;
        }
        case 3:
        {
            int id, posCab;
            CabeceraPedido obj1;
            DetallePedido obj2;
            cout<<"INGRESE EL NUMERO DEL PEDIDO QUE QUIERE DAR DE BAJA: "<<endl;
            cin>>id;
            posCab=_archivoCabecera.buscarRegistro(id);
             if (posCab < 0)
            {
                cout << "No existe un pedido con ese ID." << endl;
                break;
            }
            obj1=_archivoCabecera.leerRegistro(posCab);
            if (obj1.getEstado() == false)
            {
                cout << "Ese pedido ya esta dado de baja." << endl;
                break;
            }
            obj1.setEstado(false);
            if (_archivoCabecera.modificarRegistro(obj1, posCab)){
                     cout<<"CABECERA DADO DE BAJA."<<endl;
            } else {
                    cout<<"NO SE PUDO DAR DE BAJA A LA CABECERA."<<endl;
                    break;
            }

///*********************************************************

            int cantReg = _archivoDetalle.contarRegistro();
            for (int i=0;i<cantReg;i++){
                obj2 = _archivoDetalle.leerRegistro(i);
                if (obj2.getIDPedido()==id){
                    obj2.setEstado(false);
                    if (_archivoDetalle.modificarRegistro(obj2, i)){
                        cout<<"DETALLE DADO DE BAJA"<<endl;
                        int posProd= _archivoProductos.buscarRegistro(obj2.getIDProducto());
                        if (posProd >= 0){
                            Productos prod = _archivoProductos.leerRegistro(posProd);
                            prod.setStock(prod.getStock() + obj2.getCantidad());
                            _archivoProductos.modificarRegistro(prod, posProd);
                            cout<<"Stock devuelto al producto "<<obj2.getIDProducto()<<". Nuevo stock: "<<prod.getStock()<<endl;
                        }
                    } else {
                        cout<<"NO SE PUDO DAR DE BAJA AL DETALLE."<<endl;
                        break;
                    }
                }
            }
            break;
        }
/// ****************************************** MODIFICAR PEDIDO
        case 4:
        {
            int id;
            cout<<"Ingrese el ID del pedido a modificar: ";
            cin >> id;

            int posCab = _archivoCabecera.buscarRegistro(id);
            if (posCab < 0)
            {
                cout<<"No existe un pedido con ese ID."<< endl;
                break;
            }

            CabeceraPedido cab = _archivoCabecera.leerRegistro(posCab);
            if (cab.getEstado() == false)
            {
                cout<<"Ese pedido esta dado de baja."<<endl;
                break;
            }

            cout<<"Datos actuales:"<< endl;
            cab.Mostrar();

            int campo;
            cout<<"Que desea modificar?"<<endl;
            cout<<"1-Empleado 2-Cliente 3-Fecha 4-Metodo de pago 5-Estado del pedido 6-Cantidad de un producto: ";
            cin>>campo;

            if (campo == 1)
            {
                int nuevoEmp;
                cout<<"Nuevo ID de empleado: ";
                cin>>nuevoEmp;
                int posEmp= _archivoEmpleados.buscarRegistro(nuevoEmp);
                if (posEmp < 0){
                    cout<<"No existe un empleado con ese ID."<< endl;
                    break;
                }
                Empleados emp = _archivoEmpleados.leerRegistro(posEmp);
                if (emp.getEstado()==false){
                    cout<<"Ese empleado esta dado de baja."<< endl;
                    break;
                }
                cab.setIDEmpleado(nuevoEmp);
            }
            else if (campo == 2)
            {
                int nuevoCli;
                cout << "Nuevo ID de cliente: ";
                cin >> nuevoCli;
                int posCli = _archivoClientes.buscarRegistro(nuevoCli);
                if (posCli < 0)
                {
                    cout << "No existe un cliente con ese ID." << endl;
                    break;
                }
                Clientes cli = _archivoClientes.leerRegistro(posCli);
                if (cli.getEstado() == false)
                {
                    cout << "Ese cliente esta dado de baja." << endl;
                    break;
                }
                cab.setIDCliente(nuevoCli);
            }
            else if (campo == 3)
            {
                Fecha nuevaFecha;
                cout << "Nueva fecha:" << endl;
                nuevaFecha.Cargar();
                cab.setFechaEncargo(nuevaFecha);
            }
            else if (campo == 4)
            {
                char nuevoMetodo[20];
                cout << "Nuevo metodo de pago: ";
                cin >> nuevoMetodo;
                cab.setMetodoPago(nuevoMetodo);
            }
            else if (campo == 5)
            {
                int nuevoEstado;
                cout << "Nuevo estado (1-PENDIENTE 2-ENTREGADO 3-CANCELADO): ";
                cin >> nuevoEstado;
                if (nuevoEstado < 1 || nuevoEstado > 3)
                {
                    cout << "Estado invalido." << endl;
                    break;
                }
                cab.setEstadoPedido(nuevoEstado);
            }
            else if (campo == 6)
            {
                int idProd;
                cout << "ID del producto del pedido a modificar: ";
                cin >> idProd;

                int posDet = -1;
                int cantDet = _archivoDetalle.contarRegistro();
                for (int i = 0; i < cantDet; i++)
                {
                    DetallePedido aux = _archivoDetalle.leerRegistro(i);
                    if (aux.getIDPedido() == id && aux.getIDProducto() == idProd && aux.getEstado() == true)
                    {
                        posDet = i;
                    }
                }
                if (posDet < 0)
                {
                    cout << "Ese producto no esta en el pedido." << endl;
                    break;
                }

                DetallePedido det = _archivoDetalle.leerRegistro(posDet);
                int nuevaCant;
                cout << "Cantidad actual: " << det.getCantidad() << ". Nueva cantidad: ";
                cin >> nuevaCant;
                if (nuevaCant <= 0)
                {
                    cout << "La cantidad debe ser mayor a 0 (cero)." << endl;
                    break;
                }

                int posProd = _archivoProductos.buscarRegistro(idProd);
                if (posProd < 0)
                {
                    cout << "No existe el producto." << endl;
                    break;
                }
                Productos prod = _archivoProductos.leerRegistro(posProd);

                int diferencia = nuevaCant - det.getCantidad();
                if (diferencia > prod.getStock())
                {
                    cout << "Stock insuficiente. Stock disponible: " << prod.getStock() << endl;
                    break;
                }

                det.setCantidad(nuevaCant);
                if (_archivoDetalle.modificarRegistro(det, posDet))
                {
                    prod.setStock(prod.getStock() - diferencia);
                    _archivoProductos.modificarRegistro(prod, posProd);
                    cout << "Cantidad modificada. Nuevo stock: " << prod.getStock() << endl;
                }
                else
                {
                    cout << "No se pudo modificar el pedido." << endl;
                }
                break;
            }
            else
            {
                cout << "Opcion incorrecta." << endl;
                break;
            }

            if (_archivoCabecera.modificarRegistro(cab, posCab))
            {
                cout << "Pedido modificado." << endl;
            }
            else
            {
                cout << "No se pudo modificar el pedido." << endl;
            }
            break;
        }
        }
        if(opcion != 0){
            pausar();
        }
    }
    while(opcion != 0);
}
