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
                    cout<<"Detalle guardado. Nuevo stock: "<< prod.getStock()<<endl;
                }
                else{
                    cout<<"No se pudo guardar el detalle"<< endl;
                    break;
                }
                cout<<"QUIERE INGRESAR UN PEDIDO MAS?"<<endl<<"1 = SI"<<endl<<"2 = NO"<<endl;
                cin>>repetir;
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
                    } else {
                        cout<<"NO SE PUDO DAR DE BAJA AL DETALLE."<<endl;
                        break;
                    }
                }
            }
            break;
        }
/// ****************************************** MODIFICAR REGISTRO
        case 4:
        {
            CabeceraPedido obj1;
            DetallePedido obj2, auxObj;
            Productos prod;
            int cantReg = _archivoDetalle.contarRegistro();
            int aux=0, aux2, aux3, aux4, auxDet, posProd, aux5=1, aux6;
            int auxID, prevID=0, counter=1;
            Fecha auxF;
            char auxC[20];
            cout<<"DE CABECERA, QUIERE MODIFICAR TODO UN REGISTRO, SOLO UNOS DATOS DE UNO, O SOLO EL DETALLE?"<<endl;
            cout<<"1: Todo el registro"<<endl<<"2: Solo unos datos"<<endl<<"3: Solo el detalle"<<endl;
            cin>>aux;
            if (aux==1){
                cout<<"CUAL ES LA ID DEL REGISTRO A MODIFICAR?"<<endl;
                cin>>aux2;
                if (aux2<0){
                    cout<<"ID ERRONEO."<<endl;
                    break;
                }
                cout<<"INGRESE A CONTINUACION LOS DATOS QUE QUIERE MODIFICAR: "<<endl;
                obj1.Cargar();

            } else if (aux==2){
                cout<<"CUAL ES LA ID DEL REGISTRO A MODIFICAR?"<<endl;
                cin>>aux2;
                if (aux2<0){
                    cout<<"ID ERRONEO."<<endl;
                    break;
                }
                cout<<"QUE DATO EN ESPECIFICO DESEA CAMBIAR?"<<endl;
                cout<<"1: ID del empleado"<<endl<<"2: ID del cliente"<<endl<<"3: Fecha de Encargo"<<endl<<"4: Metodo de Pago"<<endl;
                cin>>aux3;
                switch(aux3){
                case 1:
                    {
                        cout<<"NUEVA ID DE EMPLEADO A INGRESAR"<<endl;
                        cin>>auxID;
                        obj1.setIDEmpleado(auxID);
                    }
                case 2:
                    {
                        cout<<"NUEVA ID DE CLIENTE A INGRESAR"<<endl;
                        cin>>auxID;
                        obj1.setIDCliente(auxID);
                    }
                case 3:
                    {
                        cout<<"NUEVA FECHA A INGRESAR"<<endl;
                        auxF.Cargar();
                        obj1.setFechaEncargo(auxF);
                    }
                case 4:
                    {
                        cout<<"NUEVO METODO DE PAGO A INGRESAR"<<endl;
                        cin>>auxC;
                        obj1.setMetodoPago(auxC);
                    }
                }
///*********************************************** DETALLES

                cout<<"QUIERE, ADEMAS, CAMBIAR ALGO RELACIONADO AL DETALLE DE ESE PEDIDO?"<<endl;
                cout<<"1: Si, por favor."<<endl<<"2: No, gracias."<<endl;
                cin>>auxDet;
                if (auxDet==1){
                    cout<<"DE DETALLE, QUIERE MODIFICAR UN REGISTRO COMPLETO, O SOLO UNOS DATOS DE UN REGISTRO?"<<endl;
                    cout<<"1: Registro Completo"<<endl<<"2: Solo unos datos"<<endl;
                    cin>>aux;
                    if (aux==1){

///********************************************************* REGISTROS COMPLETOS

                        cout<<"ID DEL DETALLE A MODIFICAR? (0: MODIFICAR TODOS LOS DETALLES DE ESTE PEDIDO)"<<endl;
                        cin>>aux3;
                        if (aux3==0){
                        for (int i=0; i<cantReg;i++){
                            auxObj = _archivoDetalle.leerRegistro(i);
                            if (auxObj.getIDPedido()==aux2 && auxObj.getIDDetalle()>prevID){
                                prevID=auxObj.getIDDetalle();
                                counter++;
                            }
                        }
                            while (aux5 <= counter){
                                cout<<"ID DEL DETALLE: "<<aux5<<endl;
                                obj2.Cargar();
                                posProd=_archivoProductos.buscarRegistro(obj2.getIDProducto());
                                if(posProd < 0){
                                    cout<<"No existe un producto con ese ID"<< endl;
                                    break;
                                }
                                prod=_archivoProductos.leerRegistro(posProd);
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
                                for (int j=0;j<cantReg;j++){
                                    auxObj = _archivoDetalle.leerRegistro(j);
                                    if (auxObj.getIDDetalle()==aux5 && auxObj.getIDPedido()==aux2){
                                        if (_archivoDetalle.modificarRegistro(obj2, j)){
                                            prod.setStock(prod.getStock() - obj2.getCantidad());
                                            _archivoProductos.modificarRegistro(prod, posProd);
                                            cout<<"DETALLE MODIFICADO."<<endl;
                                        } else {
                                            cout<<"EL DETALLE EN POSICION "<<aux5<<" NO PUDO SER MODIFICADO"<<endl;
                                        }
                                    }
                                }
                                    aux5++;
                                }
                                if (_archivoCabecera.modificarRegistro(obj1, aux2) && aux5==counter){
                                    cout<<"CABECERA Y DETALLE(S) GUARDADOS."<<endl;
                                } else {
                                    cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                }


                        aux5=1;
                        } else {
                            obj2.Cargar();
                            posProd=_archivoProductos.buscarRegistro(obj2.getIDProducto());
                            if(posProd < 0){
                                cout<<"No existe un producto con ese ID"<< endl;
                                break;
                            }
                            prod=_archivoProductos.leerRegistro(posProd);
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
                            for (int i=0;i<cantReg;i++){
                                auxObj=_archivoDetalle.leerRegistro(i);
                                if (auxObj.getIDDetalle()==aux3 && auxObj.getIDPedido()==aux2){
                                    if (_archivoDetalle.modificarRegistro(obj2,i)){
                                        prod.setStock(prod.getStock() - obj2.getCantidad());
                                        _archivoProductos.modificarRegistro(prod, posProd);
                                        cout<<"DETALLE MODIFICADO."<<endl;
                                    } else {
                                        cout<<"EL DETALLE NO PUDO SER MODIFICADO"<<endl;
                                    }
                                }
                            }
                                if (_archivoCabecera.modificarRegistro(obj1, aux2)){
                                    cout<<"CABECERA Y DETALLE GUARDADOS."<<endl;
                                } else {
                                    cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                }
                            }
                        } else if (aux==2){

///************************************************************ DATOS INDIVIDUALES

                            cout<<"QUE DATO EN ESPECIFICO DESEA CAMBIAR?"<<endl;
                            cout<<"1: ID del producto"<<endl<<"2: Cantidad comprada"<<endl<<"3: Precio del producto"<<endl;
                            cin>>aux4;
                            switch(aux4){
                            case 1:
                                {
                                    cout<<"ID DEL DETALLE A MODIFICAR? (0: MODIFICAR TODOS LOS DETALLES DE ESTE PEDIDO)"<<endl;
                                    cin>>aux3;
                                    if (aux3==0){
                                    for (int i=0; i<cantReg;i++){
                                        auxObj = _archivoDetalle.leerRegistro(i);
                                        if (auxObj.getIDPedido()==aux2 && auxObj.getIDDetalle()>prevID){
                                            prevID=auxObj.getIDPedido();
                                            counter++;
                                        }
                                        }
                                        while (aux5 <= counter){
                                            cout<<"ID DEL DETALLE: "<<aux5<<endl;
                                            cout<<"INGRESE LA NUEVA ID DEL PRODUCTO: "<<endl;
                                            cin>>aux6;
                                            obj2.setIDProducto(aux6);
                                            posProd=_archivoProductos.buscarRegistro(obj2.getIDProducto());
                                            if(posProd < 0){
                                                cout<<"No existe un producto con ese ID"<< endl;
                                                break;
                                            }
                                            prod=_archivoProductos.leerRegistro(posProd);
                                            if(prod.getEstado() == false){
                                                cout<<"Ese producto esta dado de baja"<< endl;
                                                break;
                                            }

                                            if (prod.getStock()<0){
                                                cout<<"EL PRODUCTO SELECCIONADO NO TIENE SUFICIENTE STOCK PARA REALIZAR ESTE CAMBIO."<<endl;
                                                break;
                                            }
                                            for (int j=0;j<cantReg;j++){
                                                auxObj = _archivoDetalle.leerRegistro(j);
                                                if (auxObj.getIDDetalle()==aux5 && auxObj.getIDPedido()==aux2){
                                                    if (_archivoDetalle.modificarRegistro(obj2, j)){
                                                        prod.setStock(prod.getStock() - auxObj.getCantidad());
                                                        _archivoProductos.modificarRegistro(prod, posProd);
                                                        cout<<"DETALLE MODIFICADO."<<endl;
                                                    } else {
                                                        cout<<"EL DETALLE EN POSICION "<<aux5<<" NO PUDO SER MODIFICADO"<<endl;
                                                    }
                                                }
                                            }
                                            aux5++;
                                            }
                                            if (_archivoCabecera.modificarRegistro(obj1, aux2) && aux5==counter){
                                                cout<<"CABECERA Y DETALLE(S) GUARDADOS."<<endl;
                                            } else {
                                                cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                            }


                                    } else {
                                    cout<<"INGRESE LA NUEVA ID DEL PRODUCTO: "<<endl;
                                    cin>>aux6;
                                    obj2.setIDProducto(aux6);
                                        posProd=_archivoProductos.buscarRegistro(obj2.getIDProducto());
                                        if(posProd < 0){
                                            cout<<"No existe un producto con ese ID"<< endl;
                                            break;
                                        }
                                        prod=_archivoProductos.leerRegistro(posProd);
                                        if(prod.getEstado() == false){
                                            cout<<"Ese producto esta dado de baja"<< endl;
                                            break;
                                        }
                                        if (prod.getStock()<0){
                                            cout<<"EL PRODUCTO SELECCIONADO NO TIENE SUFICIENTE STOCK PARA REALIZAR ESTE CAMBIO."<<endl;
                                            break;
                                        }
                                        for (int i=0;i<cantReg;i++){
                                            auxObj=_archivoDetalle.leerRegistro(i);
                                            if (auxObj.getIDDetalle()==aux3 && auxObj.getIDPedido()==aux2){
                                                if (_archivoDetalle.modificarRegistro(obj2,i)){
                                                    prod.setStock(prod.getStock() - auxObj.getCantidad());
                                                    _archivoProductos.modificarRegistro(prod, posProd);
                                                    cout<<"DETALLE MODIFICADO."<<endl;
                                                } else {
                                                    cout<<"EL DETALLE NO PUDO SER MODIFICADO"<<endl;
                                                }
                                            }
                                        }
                                        if (_archivoCabecera.modificarRegistro(obj1, aux2)){
                                            cout<<"CABECERA Y DETALLE GUARDADOS."<<endl;
                                        } else {
                                            cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                        }
                                    }
                                }
///*********************************************************** CANTIDAD COMPRADA
                            case 2:
                                {
                                    cout<<"ID DEL DETALLE A MODIFICAR? (0: MODIFICAR TODOS LOS DETALLES DE ESTE PEDIDO)"<<endl;
                                    cin>>aux3;
                                    if (aux3==0){
                                    for (int i=0; i<cantReg;i++){
                                        auxObj = _archivoDetalle.leerRegistro(i);
                                        if (auxObj.getIDPedido()==aux2 && auxObj.getIDDetalle()>prevID){
                                            prevID=auxObj.getIDDetalle();
                                            counter++;
                                        }
                                        }
                                        while (aux5 <= counter){
                                            cout<<"INGRESE LA CANTIDAD COMPRADA: "<<endl;
                                            cin>>aux3;
                                            obj2.setCantidad(aux3);
                                            for (int i=0;i<cantReg;i++){
                                                auxObj=_archivoDetalle.leerRegistro(i);
                                                if (auxObj.getIDPedido()==aux2 && auxObj.getIDDetalle()==aux5){
                                                   posProd=_archivoProductos.buscarRegistro(auxObj.getIDProducto());
                                                   if(posProd < 0){
                                                        cout<<"No existe un producto con ese ID"<< endl;
                                                        break;
                                                    }
                                                    prod=_archivoProductos.leerRegistro(posProd);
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
                                                    if (prod.getStock()<0){
                                                        cout<<"EL PRODUCTO SELECCIONADO NO TIENE SUFICIENTE STOCK PARA REALIZAR ESTE CAMBIO."<<endl;
                                                        break;
                                                    }
                                                    if (_archivoDetalle.modificarRegistro(obj2,i)){
                                                        prod.setStock(prod.getStock() - obj2.getCantidad());
                                                        _archivoProductos.modificarRegistro(prod,posProd);
                                                        cout<<"DETALLE MODIFICADO."<<endl;
                                                    } else {
                                                        cout<<"EL DETALLE EN POSICION "<<aux5<<" NO PUDO SER MODIFICADO"<<endl;
                                                    }

                                                }

                                            }

                                            aux5++;
                                            }
                                            if (_archivoCabecera.modificarRegistro(obj1, aux2) && aux5==counter){
                                                cout<<"CABECERA Y DETALLE(S) GUARDADOS."<<endl;
                                            } else {
                                                cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                            }


                                    } else {

                                        for (int i=0;i<cantReg;i++){
                                            auxObj=_archivoDetalle.leerRegistro(i);
                                            if (auxObj.getIDDetalle()==aux3 && auxObj.getIDPedido()==aux2){
                                                posProd=_archivoProductos.buscarRegistro(auxObj.getIDProducto());
                                                if(posProd < 0){
                                                    cout<<"No existe un producto con ese ID"<< endl;
                                                    break;
                                                }
                                                prod=_archivoProductos.leerRegistro(posProd);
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
                                                if (prod.getStock()<0){
                                                    cout<<"EL PRODUCTO SELECCIONADO NO TIENE SUFICIENTE STOCK PARA REALIZAR ESTE CAMBIO."<<endl;
                                                    break;
                                                }
                                                if (_archivoDetalle.modificarRegistro(obj2,i)){
                                                    prod.setStock(prod.getStock() - auxObj.getCantidad());
                                                    _archivoProductos.modificarRegistro(prod, posProd);
                                                    cout<<"DETALLE MODIFICADO."<<endl;
                                                } else {
                                                    cout<<"EL DETALLE NO PUDO SER MODIFICADO"<<endl;
                                                    break;
                                                }
                                            }
                                        }
                                        if (_archivoCabecera.modificarRegistro(obj1, aux2)){
                                            cout<<"CABECERA Y DETALLE GUARDADOS."<<endl;
                                        } else {
                                            cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                            break;
                                        }
                                    }
                                }
///************************************************************ PRECIO DEL PRODUCTO
                            case 3:
                                {
                                    cout<<"ID DEL DETALLE A MODIFICAR? (0: MODIFICAR TODOS LOS DETALLES DE ESTE PEDIDO)"<<endl;
                                    cin>>aux3;
                                    if (aux3==0){
                                    for (int i=0; i<cantReg;i++){
                                        auxObj = _archivoDetalle.leerRegistro(i);
                                        if (auxObj.getIDPedido()==aux2 && auxObj.getIDDetalle()>prevID){
                                            prevID=auxObj.getIDDetalle();
                                            counter++;
                                        }
                                    }
                                    while (aux5 <= counter){
                                            cout<<"INGRESE EL PRECIO DEL PRODUCTO: "<<endl;
                                            cin>>aux6;
                                            obj2.setPrecio(aux6);
                                            for (int i=0;i<cantReg;i++){
                                                auxObj=_archivoDetalle.leerRegistro(i);
                                                if (auxObj.getIDPedido()==aux2 && auxObj.getIDDetalle()==aux5){
                                                    if (_archivoDetalle.modificarRegistro(obj2,i)){
                                                        cout<<"DETALLE MODIFICADO."<<endl;
                                                    } else {
                                                        cout<<"EL DETALLE EN POSICION "<<aux5<<" NO PUDO SER MODIFICADO"<<endl;
                                                    }

                                                }

                                            }

                                        aux5++;
                                    }
                                        if (_archivoCabecera.modificarRegistro(obj1, aux2)){
                                            cout<<"CABECERA Y DETALLE GUARDADOS."<<endl;
                                        } else {
                                            cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                            break;
                                        }
                                    } else {
                                        for (int i=0;i<cantReg;i++){
                                            auxObj=_archivoDetalle.leerRegistro(i);
                                            if (auxObj.getIDDetalle()==aux3 && auxObj.getIDPedido()==aux2){
                                                if (_archivoDetalle.modificarRegistro(obj2,i)){
                                                    cout<<"DETALLE MODIFICADO."<<endl;
                                                } else {
                                                    cout<<"EL DETALLE NO PUDO SER MODIFICADO"<<endl;
                                                    break;
                                                }
                                            }
                                        }
                                        if (_archivoCabecera.modificarRegistro(obj1, aux2)){
                                            cout<<"CABECERA Y DETALLE GUARDADOS."<<endl;
                                        } else {
                                            cout<<"NO SE PUDO GUARDAR LA CABECERA."<<endl;
                                            break;
                                        }
                                    }
                            }
                        }
                        }
                    }
                    else if (auxDet==2){
                    if(_archivoCabecera.modificarRegistro(obj1, aux2))                    {
                        cout<<"Cabecera modificada." <<endl;
                    }
                    else
                    {
                        cout<<"No se pudo modificar la Cabecera." <<endl;
                    }
                    break;
                }
            } else {
                if(_archivoCabecera.modificarRegistro(obj1, aux2))
                    {
                        cout<<"Cabecera modificada." <<endl;
                    }
                    else
                    {
                        cout<<"No se pudo modificar la Cabecera." <<endl;
                    }
                    break;
            }
        }
        }
        if(opcion != 0){
            pausar();
        }
    }
    while(opcion != 0);
}
