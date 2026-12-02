#include <iostream>
#include "MenuPedidos.h"

using namespace std;

MenuPedidos::MenuPedidos(): Menu(6){

    setItem(1,"Cargar Cabecera y Detalle de pedidos");
    setItem(2,"Listar Cabecera y Detalle de pedidos");
    setItem(3,"Dar de baja una cabecera de pedido");
    setItem(4,"Dar de baja un detalle de pedido");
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
            obj.Cargar();
            int cantReg = _archivoCabecera.contarRegistro();
            obj.setIDPedido(cantReg);
            if(_archivoCabecera.buscarRegistro(obj.getIDPedido()) >= 0){
                cout << "Ya existe un pedido con ese ID." << endl;
            }
            else if(_archivoCabecera.grabarRegistro(obj)){
                cout << "Cabecera guardada." << endl;
            }
            else{
                cout << "No se pudo guardar la cabecera." << endl;
            }

///         ***************

            cout<<" INCLUYA UN DETALLE A ESTA CABECERA "<<endl;
            DetallePedido obj2;
            obj2.Cargar();
            int cantReg2 = _archivoDetalle.contarRegistro();
            obj2.setIDPedido(cantReg2);
            if(_archivoDetalle.buscarRegistro(obj2.getIDPedido()) >= 0){
                cout<<"Ya existe un detalle con ese ID"<<endl;
                break;
            }
            bool existePedido=false;
            int cantCabeceras=_archivoCabecera.contarRegistro();
            for(int i=0; i<cantCabeceras; i++){
                CabeceraPedido cab=_archivoCabecera.leerRegistro(i);
                if(cab.getEstado() == true && cab.getIDPedido() == obj2.getIDPedido()){
                    existePedido = true;
                }
            }
            if(existePedido == false){
                cout<<"No existe un pedido con ese ID"<<endl;
                break;
            }
            int posProd=_archivoProductos.buscarRegistro(obj2.getIDProducto());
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
            }
            else{
                cout<<"No se pudo guardar el detalle"<< endl;
            }
            break;
        }
        case 2:
        {
            cout<<"*******CABECERA*******"<<endl;
            _archivoCabecera.listarReg();
            cout<<endl<<"*******DETALLE*******"<<endl;
            _archivoDetalle.listarReg();
            break;
        }
        case 3:
        {
            _archivoCabecera.bajaRegistro();
            break;
        }
        case 4:
        {
            _archivoDetalle.bajaRegistro();
            break;
        }
        }
        if(opcion != 0){
            pausar();
        }
    }
    while(opcion != 0);
}
