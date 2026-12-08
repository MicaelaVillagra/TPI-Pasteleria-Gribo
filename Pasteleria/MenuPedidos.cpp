#include <iostream>
#include "MenuPedidos.h"

using namespace std;

MenuPedidos::MenuPedidos(): Menu(3){

    setItem(1,"Cargar Cabecera y Detalle de pedidos");
    setItem(2,"Listar Cabecera y Detalle de pedidos");
    setItem(3,"Dar de baja una cabecera y detalle de pedido");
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

            cout<<" INCLUYA UN DETALLE A ESTA CABECERA "<<endl;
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
            obj2.setIDPedido(counter);
            bool existePedido;
            int cantCabeceras, contIDDetalle=0;
            int posProd, repetir=0;
            while (repetir!=2){
                contIDDetalle++;
                obj2.setIDDetalle(contIDDetalle);
                obj2.Cargar();
                existePedido=false;
                cantCabeceras=_archivoCabecera.contarRegistro();
                for(int i=0; i<cantCabeceras; i++){
                    cab=_archivoCabecera.leerRegistro(i);
                    if(cab.getEstado() == true && cab.getIDPedido() == obj2.getIDPedido()){
                        existePedido = true;
                    }
                }
                if(existePedido == false){
                    cout<<"No existe un pedido con ese ID"<<endl;
                    break;
                }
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
                     if(_archivoCabecera.grabarRegistro(obj)){
                        cout << "Cabecera guardada." << endl;
                     }
                       else{
                          cout << "No se pudo guardar la cabecera." << endl;
                           break;
                    }
                    cout<<"Detalle guardado. Nuevo stock: "<< prod.getStock()<<endl;
                }
                else{
                    cout<<"No se pudo guardar el detalle"<< endl;
                }
                cout<<"QUIERE INGRESAR UN PEDIDO MAS?"<<endl<<"1 = SI"<<endl<<"2 = NO"<<endl;
                cin>>repetir;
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
            int id, posCab;
            CabeceraPedido obj1;
            DetallePedido obj2;
            cout<<"INGRESE EL NUMERO DEL PEDIDO QUE QUIERE DAR DE BAJA: "<<endl;
            cin>>id;
            posCab=_archivoCabecera.buscarRegistro(id);
            obj1=_archivoCabecera.leerRegistro(posCab);
            obj1.setEstado(false);

///*********************************************************

            int cantReg = _archivoDetalle.contarRegistro();
            for (int i=0;i<cantReg;i++){
                obj2 = _archivoDetalle.leerRegistro(i);
                if (obj2.getIDPedido()==id){
                    obj2.setEstado(false);
                }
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

