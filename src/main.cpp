#include <iostream>
#include <string>
#include <cstdlib>
#include "Producto.h"
#include "ProductoTech.h"
#include "AccesorioOPeriferico.h"
#include "LaptopOEquipo.h"
#include "SmartphoneOTablet.h"
#include "TiendaTech.h"
using namespace std;

int buscar(Producto* lista, int total, string cod) {
    for (int i = 0; i < total; i++) {
        if (lista[i].getCodigo() == cod) {
            return i;
        }
    }
    return -1;
}

void crecerArreglo(Producto*& lista, int& total, int& capacidad) {
    int nuevaCap = capacidad + 2;
    Producto* nuevo = new Producto[nuevaCap];
    for (int i = 0; i < total; i++) {
        nuevo[i] = lista[i];
    }
    delete[] lista;
    lista = nuevo;
    capacidad = nuevaCap;
}

void crecerTech(ProductoTech**& lista, int& total, int& capacidad) {
    int nuevaCap = capacidad + 2;
    ProductoTech** nuevo = new ProductoTech*[nuevaCap];
    for (int i = 0; i < total; i++) {
        nuevo[i] = lista[i];
    }
    delete[] lista;
    lista = nuevo;
    capacidad = nuevaCap;
}

void esperarVolverMenu() {
    int volver;
    cout << "\nIngresa 0 para volver al menu: ";
    cin >> volver;
}

int main() {
    int capacidad = 3;
    int total = 0;
    Producto* inventario = new Producto[capacidad];

    inventario[total++] = Producto("A01", "Teclado", 80.0, 10, 3);
    inventario[total++] = Producto("A02", "Mouse", 35.0, 2, 3);

    int capTech = 3;
    int totalTech = 0;
    ProductoTech** catalogoTech = new ProductoTech*[capTech];
    TiendaTech tienda("data/datos_iniciales.txt");

    int op;
    do {
        system("cls");
        cout << "=== TECHSTORE INVENTARIO ===" << endl;
        cout << "1. Agregar producto" << endl;
        cout << "2. Listar productos" << endl;
        cout << "3. Comprar stock" << endl;
        cout << "4. Vender producto" << endl;
        cout << "5. Alertas de stock critico" << endl;
        cout << "6. Agregar producto Tech (Accesorio / Laptop / Smartphone)" << endl;
        cout << "7. Listar productos Tech (detalle y precio final)" << endl;
        cout << "8. Sumar stock (+) o comparar (==) productos Tech" << endl;
        cout << "9. Gestion TiendaTech (Archivos, Ordenar, Eliminar y Reporte .txt)" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;

        if (op == 1) {
            system("cls");
            if (total == capacidad) {
                crecerArreglo(inventario, total, capacidad);
            }
            string cod, nom;
            double pre;
            int stk, minStk;
            cout << "--- AGREGAR PRODUCTO ---" << endl;
            cout << "Codigo: ";
            cin >> cod;
            cout << "Nombre: ";
            cin >> nom;
            cout << "Precio: ";
            cin >> pre;
            cout << "Stock inicial: ";
            cin >> stk;
            cout << "Stock minimo: ";
            cin >> minStk;
            inventario[total++] = Producto(cod, nom, pre, stk, minStk);
            cout << "Producto agregado." << endl;
            esperarVolverMenu();
        } else if (op == 2) {
            system("cls");
            cout << "--- LISTA DE PRODUCTOS ---" << endl;
            for (int i = 0; i < total; i++) {
                inventario[i].mostrar();
            }
            esperarVolverMenu();
        } else if (op == 3) {
            system("cls");
            string cod;
            int cant;
            cout << "--- COMPRAR STOCK ---" << endl;
            cout << "Codigo del producto a comprar: ";
            cin >> cod;
            int pos = buscar(inventario, total, cod);
            if (pos == -1) {
                cout << "No existe ese producto." << endl;
            } else {
                cout << "Cantidad a comprar: ";
                cin >> cant;
                inventario[pos].comprar(cant);
            }
            esperarVolverMenu();
        } else if (op == 4) {
            system("cls");
            string cod;
            int cant;
            cout << "--- VENDER PRODUCTO ---" << endl;
            cout << "Codigo del producto a vender: ";
            cin >> cod;
            int pos = buscar(inventario, total, cod);
            if (pos == -1) {
                cout << "No existe ese producto." << endl;
            } else {
                cout << "Cantidad a vender: ";
                cin >> cant;
                inventario[pos].vender(cant);
            }
            esperarVolverMenu();
        } else if (op == 5) {
            system("cls");
            cout << "--- ALERTAS DE STOCK CRITICO ---" << endl;
            bool hay = false;
            for (int i = 0; i < total; i++) {
                if (inventario[i].esCritico()) {
                    inventario[i].mostrar();
                    hay = true;
                }
            }
            if (!hay) {
                cout << "No hay productos en stock critico." << endl;
            }
            esperarVolverMenu();
        } else if (op == 6) {
            system("cls");
            if (totalTech == capTech) {
                crecerTech(catalogoTech, totalTech, capTech);
            }
            int tipo;
            cout << "--- AGREGAR PRODUCTO TECH ---" << endl;
            cout << "Tipo (1 = Accesorio/Periferico, 2 = Laptop/Equipo, 3 = Smartphone/Tablet): ";
            cin >> tipo;

            string cod, nom;
            double pre;
            int stk, minStk;
            cout << "Codigo: ";
            cin >> cod;
            cout << "Nombre: ";
            cin >> nom;
            cout << "Precio base: ";
            cin >> pre;
            cout << "Stock inicial: ";
            cin >> stk;
            cout << "Stock minimo: ";
            cin >> minStk;

            if (tipo == 1) {
                string mar, conexion;
                int inalambricoInt;
                cout << "Marca: ";
                cin >> mar;
                cout << "Conexion (USB, Bluetooth, etc.): ";
                cin >> conexion;
                cout << "Es inalambrico (1 = Si, 0 = No): ";
                cin >> inalambricoInt;
                catalogoTech[totalTech++] = new AccesorioOPeriferico(
                    cod, nom, mar, pre, stk, minStk, conexion, (inalambricoInt == 1)
                );
                tienda.agregarProducto(new AccesorioOPeriferico(
                    cod, nom, mar, pre, stk, minStk, conexion, (inalambricoInt == 1)
                ));
                cout << "Accesorio/Periferico agregado." << endl;
            } else if (tipo == 2) {
                string mar;
                int ram, disco;
                cout << "Marca: ";
                cin >> mar;
                cout << "RAM (GB): ";
                cin >> ram;
                cout << "Almacenamiento (GB): ";
                cin >> disco;
                catalogoTech[totalTech++] = new LaptopOEquipo(
                    cod, nom, mar, pre, stk, minStk, ram, disco
                );
                tienda.agregarProducto(new LaptopOEquipo(
                    cod, nom, mar, pre, stk, minStk, ram, disco
                ));
                cout << "Laptop/Equipo agregado." << endl;
            } else if (tipo == 3) {
                string mar;
                double pantalla;
                int cargadorInt;
                cout << "Marca: ";
                cin >> mar;
                cout << "Tamano de pantalla (pulgadas): ";
                cin >> pantalla;
                cout << "Incluye cargador (1 = Si, 0 = No): ";
                cin >> cargadorInt;
                catalogoTech[totalTech++] = new SmartphoneOTablet(
                    cod, nom, mar, pre, stk, minStk, pantalla, (cargadorInt == 1)
                );
                tienda.agregarProducto(new SmartphoneOTablet(
                    cod, nom, mar, pre, stk, minStk, pantalla, (cargadorInt == 1)
                ));
                cout << "Smartphone/Tablet agregado." << endl;
            } else {
                cout << "Tipo no valido." << endl;
            }
            esperarVolverMenu();
        } else if (op == 7) {
            system("cls");
            cout << "--- LISTA DE PRODUCTOS TECH ---" << endl;
            if (totalTech == 0) {
                cout << "No hay productos Tech registrados." << endl;
            }
            for (int i = 0; i < totalTech; i++) {
                cout << "[" << i << "] ";
                catalogoTech[i]->mostrarDetalle(cout);
                cout << "Categoria: " << catalogoTech[i]->getCategoria()
                     << " | Garantia: " << catalogoTech[i]->obtenerGarantiaMeses() << " meses"
                     << " | Precio final: " << catalogoTech[i]->calcularPrecioFinal() << endl;
                cout << "Serializado: " << catalogoTech[i]->serializar() << endl;
            }
            esperarVolverMenu();
        } else if (op == 8) {
            system("cls");
            cout << "--- OPERACIONES TECH (+ / ==) ---" << endl;
            if (totalTech == 0) {
                cout << "Agrega al menos un producto Tech primero." << endl;
            } else {
                int subOp;
                cout << "1. Sumar stock con operador (+)\n2. Comparar dos productos con (==)\nElige: ";
                cin >> subOp;
                if (subOp == 1) {
                    int idx, cant;
                    cout << "Indice del producto Tech (0 a " << totalTech - 1 << "): ";
                    cin >> idx;
                    cout << "Cantidad a sumar: ";
                    cin >> cant;
                    if (idx >= 0 && idx < totalTech) {
                        *catalogoTech[idx] + cant;
                        cout << "Nuevo estado: " << catalogoTech[idx]->serializar() << endl;
                    } else {
                        cout << "Indice invalido." << endl;
                    }
                } else if (subOp == 2 && totalTech >= 2) {
                    int i1, i2;
                    cout << "Primer indice (0 a " << totalTech - 1 << "): ";
                    cin >> i1;
                    cout << "Segundo indice (0 a " << totalTech - 1 << "): ";
                    cin >> i2;
                    if (i1 >= 0 && i1 < totalTech && i2 >= 0 && i2 < totalTech) {
                        cout << ((*catalogoTech[i1] == *catalogoTech[i2])
                                 ? "Son iguales segun operator==."
                                 : "Son distintos segun operator==.") << endl;
                    } else {
                        cout << "Indices invalidos." << endl;
                    }
                } else {
                    cout << "Opcion o cantidad de productos insuficiente." << endl;
                }
            }
            esperarVolverMenu();
        } else if (op == 9) {
            system("cls");
            int subTienda;
            cout << "--- GESTION TIENDATECH (PERSISTENCIA Y REPORTES) ---" << endl;
            cout << "1. Listar inventario cargado desde archivo" << endl;
            cout << "2. Buscar producto por codigo" << endl;
            cout << "3. Comprar stock en TiendaTech" << endl;
            cout << "4. Vender producto en TiendaTech" << endl;
            cout << "5. Mostrar alertas de stock critico" << endl;
            cout << "6. Ordenar inventario por precio (<)" << endl;
            cout << "7. Eliminar producto por codigo" << endl;
            cout << "8. Guardar en archivo (data/datos_iniciales.txt)" << endl;
            cout << "9. Generar reporte (.txt)" << endl;
            cout << "Elige: ";
            cin >> subTienda;

            if (subTienda == 1) {
                tienda.listarProductos();
            } else if (subTienda == 2) {
                string cod;
                cout << "Codigo: ";
                cin >> cod;
                tienda.buscarPorCodigo(cod);
            } else if (subTienda == 3) {
                string cod;
                int cant;
                cout << "Codigo: ";
                cin >> cod;
                cout << "Cantidad: ";
                cin >> cant;
                tienda.comprarStock(cod, cant);
            } else if (subTienda == 4) {
                string cod;
                int cant;
                cout << "Codigo: ";
                cin >> cod;
                cout << "Cantidad: ";
                cin >> cant;
                tienda.venderProducto(cod, cant);
            } else if (subTienda == 5) {
                tienda.mostrarAlertasCriticas();
            } else if (subTienda == 6) {
                tienda.ordenarPorPrecio();
                tienda.listarProductos();
            } else if (subTienda == 7) {
                string cod;
                cout << "Codigo a eliminar: ";
                cin >> cod;
                tienda.eliminarProducto(cod);
            } else if (subTienda == 8) {
                tienda.guardarEnArchivo();
                cout << "Inventario guardado en archivo." << endl;
            } else if (subTienda == 9) {
                tienda.generarReporte("reportes/reporte_inventario.txt");
            } else {
                cout << "Opcion no valida." << endl;
            }
            esperarVolverMenu();
        } else if (op == 0) {
            system("cls");
            tienda.guardarEnArchivo();
            cout << "Saliendo..." << endl;
        } else {
            system("cls");
            cout << "Opcion incorrecta." << endl;
            esperarVolverMenu();
        }
    } while (op != 0);

    for (int i = 0; i < totalTech; i++) {
        delete catalogoTech[i];
    }
    delete[] catalogoTech;
    delete[] inventario;
    return 0;
}
