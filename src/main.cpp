#include <iostream>
#include <string>
#include <cstdlib>
#include "ProductoTech.h"
#include "LaptopOEquipo.h"
#include "SmartphoneOTablet.h"
#include "AccesorioOPeriferico.h"
#include "TiendaTech.h"

using namespace std;

void esperarVolverMenu() {
    int volver;
    cout << "\nIngresa 0 para volver al menu: ";
    cin >> volver;
}

int main() {
    TiendaTech tienda("data/datos_iniciales.txt");
    int op;

    do {
        system("cls");
        cout << "=== TECHSTORE INVENTARIO ===" << endl;
        cout << "1. Registrar producto" << endl;
        cout << "2. Listar inventario" << endl;
        cout << "3. Buscar producto por codigo" << endl;
        cout << "4. Comprar stock (+)" << endl;
        cout << "5. Vender producto" << endl;
        cout << "6. Alertas de stock critico" << endl;
        cout << "7. Ordenar por precio (<)" << endl;
        cout << "8. Eliminar producto" << endl;
        cout << "9. Generar reporte (.txt)" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> op;

        if (op == 1) {
            system("cls");
            int tipo;
            cout << "--- REGISTRAR PRODUCTO ---" << endl;
            cout << "Tipo (1 = Laptop/Equipo, 2 = Smartphone/Tablet, 3 = Accesorio/Periferico): ";
            cin >> tipo;

            string cod, nom, mar;
            double pre;
            int stk, minStk;

            cout << "Codigo: ";
            cin >> cod;
            cin.ignore();
            cout << "Nombre: ";
            getline(cin, nom);
            cout << "Marca: ";
            getline(cin, mar);
            cout << "Precio base: ";
            cin >> pre;
            cout << "Stock inicial: ";
            cin >> stk;
            cout << "Stock minimo: ";
            cin >> minStk;

            if (tipo == 1) {
                int ram, disco;
                cout << "RAM (GB): ";
                cin >> ram;
                cout << "Almacenamiento (GB): ";
                cin >> disco;
                if (tienda.agregarProducto(new LaptopOEquipo(cod, nom, mar, pre, stk, minStk, ram, disco))) {
                    cout << "Laptop/Equipo registrado." << endl;
                }
            } else if (tipo == 2) {
                double pantalla;
                int cargadorInt;
                cout << "Tamano de pantalla (pulgadas): ";
                cin >> pantalla;
                cout << "Incluye cargador (1 = Si, 0 = No): ";
                cin >> cargadorInt;
                if (tienda.agregarProducto(new SmartphoneOTablet(cod, nom, mar, pre, stk, minStk, pantalla, cargadorInt == 1))) {
                    cout << "Smartphone/Tablet registrado." << endl;
                }
            } else if (tipo == 3) {
                string conexion;
                int inalambricoInt;
                cin.ignore();
                cout << "Tipo de conexion (USB-C, Bluetooth, etc.): ";
                getline(cin, conexion);
                cout << "Es inalambrico (1 = Si, 0 = No): ";
                cin >> inalambricoInt;
                if (tienda.agregarProducto(new AccesorioOPeriferico(cod, nom, mar, pre, stk, minStk, conexion, inalambricoInt == 1))) {
                    cout << "Accesorio/Periferico registrado." << endl;
                }
            } else {
                cout << "Tipo no valido." << endl;
            }
            esperarVolverMenu();

        } else if (op == 2) {
            system("cls");
            cout << "--- INVENTARIO DE PRODUCTOS ---" << endl;
            tienda.listarProductos();
            esperarVolverMenu();

        } else if (op == 3) {
            system("cls");
            string cod;
            cout << "--- BUSCAR PRODUCTO ---" << endl;
            cout << "Codigo: ";
            cin >> cod;
            tienda.buscarPorCodigo(cod);
            esperarVolverMenu();

        } else if (op == 4) {
            system("cls");
            string cod;
            int cant;
            cout << "--- COMPRAR STOCK ---" << endl;
            cout << "Codigo del producto: ";
            cin >> cod;
            cout << "Cantidad a comprar: ";
            cin >> cant;
            tienda.comprarStock(cod, cant);
            esperarVolverMenu();

        } else if (op == 5) {
            system("cls");
            string cod;
            int cant;
            cout << "--- VENDER PRODUCTO ---" << endl;
            cout << "Codigo del producto: ";
            cin >> cod;
            cout << "Cantidad a vender: ";
            cin >> cant;
            tienda.venderProducto(cod, cant);
            esperarVolverMenu();

        } else if (op == 6) {
            system("cls");
            cout << "--- ALERTAS DE STOCK CRITICO ---" << endl;
            tienda.mostrarAlertasCriticas();
            esperarVolverMenu();

        } else if (op == 7) {
            system("cls");
            cout << "--- ORDENAR POR PRECIO ---" << endl;
            tienda.ordenarPorPrecio();
            tienda.listarProductos();
            esperarVolverMenu();

        } else if (op == 8) {
            system("cls");
            string cod;
            cout << "--- ELIMINAR PRODUCTO ---" << endl;
            cout << "Codigo a eliminar: ";
            cin >> cod;
            tienda.eliminarProducto(cod);
            esperarVolverMenu();

        } else if (op == 9) {
            system("cls");
            cout << "--- GENERAR REPORTE ---" << endl;
            tienda.generarReporte("reportes/reporte_inventario.txt");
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

    return 0;
}
