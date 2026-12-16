#ifndef TIENDATECH_H
#define TIENDATECH_H

#include <iostream>
#include <string>
#include <vector>
#include "ProductoTech.h"
#include "LaptopOEquipo.h"
#include "SmartphoneOTablet.h"
#include "AccesorioOPeriferico.h"

using namespace std;

class TiendaTech {
private:
    vector<ProductoTech*> inventario;
    string rutaArchivo;

    int buscarIndice(const string& codigo) const;

public:
    TiendaTech(const string& ruta = "../data/datos_iniciales.txt");
    ~TiendaTech();

	string obtenerNombreProducto(const string& codigo) const;
	double obtenerPrecioFinalProducto(const string& codigo) const;

    void cargarDesdeArchivo();
    void guardarEnArchivo() const;

    bool agregarProducto(ProductoTech* nuevo);
    void listarProductos() const;
    void buscarPorCodigo(const string& codigo) const;
    void comprarStock(const string& codigo, int cantidad);
    void venderProducto(const string& codigo, int cantidad);
    void mostrarAlertasCriticas() const;
    void ordenarPorPrecio();
    void eliminarProducto(const string& codigo);
    void generarReporte(const string& rutaReporte = "../reportes/reporte_inventario.txt") const;
};

#endif