#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include "AccesorioOPeriferico.h"
#include "Boleta.h"
#include "LaptopOEquipo.h"
#include "ProductoTech.h"
#include "SmartphoneOTablet.h"
#include "TiendaTech.h"

using namespace std;

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            return valor;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada no valida. Intenta de nuevo." << '\n';
    }
}

double leerDouble(const string& mensaje) {
    double valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            return valor;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada no valida. Intenta de nuevo." << '\n';
    }
}

void esperarVolverMenu() {
    leerEntero("\nIngresa 0 para volver al menu: ");
}

int main() {
    TiendaTech tienda("../data/datos_iniciales.txt");
    int op;

    do {
        system("cls");
        cout << "=== TECHSTORE INVENTARIO ===" << '\n';
        cout << "1. Registrar producto" << '\n';
        cout << "2. Listar inventario" << '\n';
        cout << "3. Buscar producto por codigo" << '\n';
        cout << "4. Comprar stock (+)" << '\n';
        cout << "5. Vender producto" << '\n';
        cout << "6. Alertas de stock critico" << '\n';
        cout << "7. Ordenar por precio (<)" << '\n';
        cout << "8. Eliminar producto" << '\n';
        cout << "9. Generar reporte (.txt)" << '\n';
        cout << "0. Salir" << '\n';
        op = leerEntero("Opcion: ");

        if (op == 1) {
            system("cls");
            cout << "--- REGISTRAR PRODUCTO ---" << '\n';
            int tipo = leerEntero("Tipo (1 = Laptop/Equipo, 2 = Smartphone/Tablet, 3 = Accesorio/Periferico): ");

            string cod, nom, mar;
            cout << "Codigo: ";
            cin >> cod;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Nombre: ";
            getline(cin, nom);
            cout << "Marca: ";
            getline(cin, mar);

            double pre = leerDouble("Precio base: ");
            int stk = leerEntero("Stock inicial: ");
            int minStk = leerEntero("Stock minimo: ");

            if (tipo == 1) {
                int ram = leerEntero("RAM (GB): ");
                int disco = leerEntero("Almacenamiento (GB): ");
                if (tienda.agregarProducto(new LaptopOEquipo(cod, nom, mar, pre, stk, minStk, ram, disco))) {
                    cout << "Laptop/Equipo registrado." << '\n';
                }
            } else if (tipo == 2) {
                double pantalla = leerDouble("Tamano de pantalla (pulgadas): ");
                int cargadorInt = leerEntero("Incluye cargador (1 = Si, 0 = No): ");
                if (tienda.agregarProducto(new SmartphoneOTablet(cod, nom, mar, pre, stk, minStk, pantalla, cargadorInt == 1))) {
                    cout << "Smartphone/Tablet registrado." << '\n';
                }
            } else if (tipo == 3) {
                string conexion;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Tipo de conexion (USB-C, Bluetooth, etc.): ";
                getline(cin, conexion);
                int inalambricoInt = leerEntero("Es inalambrico (1 = Si, 0 = No): ");
                if (tienda.agregarProducto(new AccesorioOPeriferico(cod, nom, mar, pre, stk, minStk, conexion, inalambricoInt == 1))) {
                    cout << "Accesorio/Periferico registrado." << '\n';
                }
            } else {
                cout << "Tipo no valido." << '\n';
            }
            esperarVolverMenu();

        } else if (op == 2) {
            system("cls");
            cout << "--- INVENTARIO DE PRODUCTOS ---" << '\n';
            tienda.listarProductos();
            esperarVolverMenu();

        } else if (op == 3) {
            system("cls");
            string cod;
            cout << "--- BUSCAR PRODUCTO ---" << '\n';
            cout << "Codigo: ";
            cin >> cod;
            tienda.buscarPorCodigo(cod);
            esperarVolverMenu();

        } else if (op == 4) {
            system("cls");
            string cod;
            cout << "--- COMPRAR STOCK ---" << '\n';
            cout << "Codigo del producto: ";
            cin >> cod;
            int cant = leerEntero("Cantidad a comprar: ");
            tienda.comprarStock(cod, cant);
            esperarVolverMenu();

        } else if (op == 5) {
            system("cls");
            string cod;
            cout << "--- VENDER PRODUCTO ---" << '\n';
            cout << "Codigo del producto: ";
            cin >> cod;
            int cant = leerEntero("Cantidad a vender: ");

            string nombreProd = tienda.obtenerNombreProducto(cod);
            double precioUnit = tienda.obtenerPrecioFinalProducto(cod);

            tienda.venderProducto(cod, cant);

            if (!nombreProd.empty() && cant > 0 && precioUnit > 0.0) {
                Boleta boleta(cod + " - " + nombreProd, cant, precioUnit);
                cout << '\n';
                boleta.imprimir();
                boleta.guardarTxt();
            }
            esperarVolverMenu();

        } else if (op == 6) {
            system("cls");
            cout << "--- ALERTAS DE STOCK CRITICO ---" << '\n';
            tienda.mostrarAlertasCriticas();
            esperarVolverMenu();

        } else if (op == 7) {
            system("cls");
            cout << "--- ORDENAR POR PRECIO ---" << '\n';
            tienda.ordenarPorPrecio();
            tienda.listarProductos();
            esperarVolverMenu();

        } else if (op == 8) {
            system("cls");
            string cod;
            cout << "--- ELIMINAR PRODUCTO ---" << '\n';
            cout << "Codigo a eliminar: ";
            cin >> cod;
            tienda.eliminarProducto(cod);
            esperarVolverMenu();

        } else if (op == 9) {
            system("cls");
            cout << "--- GENERAR REPORTE ---" << '\n';
            tienda.generarReporte("../reportes/reporte_inventario.txt");
            esperarVolverMenu();

        } else if (op == 0) {
            system("cls");
            tienda.guardarEnArchivo();
            cout << "Saliendo..." << '\n';

        } else {
            system("cls");
            cout << "Opcion incorrecta." << '\n';
            esperarVolverMenu();
        }

    } while (op != 0);

    return 0;
}