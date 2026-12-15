#include "TiendaTech.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

TiendaTech::TiendaTech(const string& ruta) : rutaArchivo(ruta) {
    cargarDesdeArchivo();
}

TiendaTech::~TiendaTech() {
    for (ProductoTech* prod : inventario) {
        delete prod;
    }
    inventario.clear();
}

int TiendaTech::buscarIndice(const string& codigo) const {
    for (size_t i = 0; i < inventario.size(); i++) {
        if (inventario[i]->getCodigo() == codigo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void TiendaTech::cargarDesdeArchivo() {
    ifstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        archivo.open("../" + rutaArchivo);
    }
    if (!archivo.is_open()) return;
    for (ProductoTech* prod : inventario) {
        delete prod;
    }
    inventario.clear();

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        stringstream ss(linea);
        string categoria, cod, nom, mar, precioStr, stkStr, stkMinStr, extra1, extra2;
        getline(ss, categoria, '|');
        getline(ss, cod, '|');
        getline(ss, nom, '|');
        getline(ss, mar, '|');
        getline(ss, precioStr, '|');
        getline(ss, stkStr, '|');
        getline(ss, stkMinStr, '|');
        getline(ss, extra1, '|');
        getline(ss, extra2, '|');

        double precio = stod(precioStr);
        int stk = stoi(stkStr);
        int stkMin = stoi(stkMinStr);

        if (categoria == "LAPTOP") {
            inventario.push_back(new LaptopOEquipo(cod, nom, mar, precio, stk, stkMin, stoi(extra1), stoi(extra2)));
        } else if (categoria == "SMARTPHONE") {
            inventario.push_back(new SmartphoneOTablet(cod, nom, mar, precio, stk, stkMin, stod(extra1), stoi(extra2) == 1));
        } else if (categoria == "ACCESORIO") {
            inventario.push_back(new AccesorioOPeriferico(cod, nom, mar, precio, stk, stkMin, extra1, stoi(extra2) == 1));
        }
    }
    archivo.close();
}

void TiendaTech::guardarEnArchivo() const {
    ofstream archivo(rutaArchivo);
    if (!archivo.is_open()) {
        archivo.open("../" + rutaArchivo);
    }
    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir " << rutaArchivo << " para guardar." << endl;
        return;
    }

    for (const ProductoTech* prod : inventario) {
        archivo << prod->serializar() << "\n";
    }
    archivo.close();
}

bool TiendaTech::agregarProducto(ProductoTech* nuevo) {
    if (nuevo == nullptr) return false;
    if (buscarIndice(nuevo->getCodigo()) != -1) {
        cout << "Error: Ya existe un producto con el codigo " << nuevo->getCodigo() << "." << endl;
        delete nuevo;
        return false;
    }
    inventario.push_back(nuevo);
    guardarEnArchivo();
    return true;
}

void TiendaTech::listarProductos() const {
    if (inventario.empty()) {
        cout << "No hay productos registrados en el inventario." << endl;
        return;
    }
    for (const ProductoTech* prod : inventario) {
        prod->mostrarDetalle(cout);
    }
}

void TiendaTech::buscarPorCodigo(const string& codigo) const {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "No se encontro ningun producto con el codigo: " << codigo << endl;
        return;
    }
    inventario[idx]->mostrarDetalle(cout);
}

void TiendaTech::comprarStock(const string& codigo, int cantidad) {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    if (cantidad <= 0) {
        cout << "La cantidad debe ser mayor a 0." << endl;
        return;
    }
    *inventario[idx] + cantidad; 
    guardarEnArchivo();
    cout << "Stock actualizado. Nuevo stock: " << inventario[idx]->getStock() << endl;
}

void TiendaTech::venderProducto(const string& codigo, int cantidad) {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    if (cantidad <= 0) {
        cout << "La cantidad debe ser mayor a 0." << endl;
        return;
    }
    if (inventario[idx]->getStock() < cantidad) {
        cout << "Stock insuficiente. Disponible: " << inventario[idx]->getStock() << endl;
        return;
    }
    inventario[idx]->setStock(inventario[idx]->getStock() - cantidad);
    guardarEnArchivo();
    cout << "Venta realizada. Stock restante: " << inventario[idx]->getStock() << endl;
}

void TiendaTech::mostrarAlertasCriticas() const {
    bool hayCriticos = false;
    for (const ProductoTech* prod : inventario) {
        if (prod->tieneStockCritico()) {
            prod->mostrarDetalle(cout);
            hayCriticos = true;
        }
    }
    if (!hayCriticos) {
        cout << "No hay productos en stock critico." << endl;
    }
}

void TiendaTech::ordenarPorPrecio() {
    if (inventario.size() < 2) {
        cout << "No hay suficientes productos para ordenar." << endl;
        return;
    }
    sort(inventario.begin(), inventario.end(), [](const ProductoTech* a, const ProductoTech* b) {
        return *a < *b; 
    });
    guardarEnArchivo();
    cout << "Inventario ordenado por precio de menor a mayor." << endl;
}

void TiendaTech::eliminarProducto(const string& codigo) {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "No existe producto con ese codigo." << endl;
        return;
    }
    delete inventario[idx];
    inventario.erase(inventario.begin() + idx);
    guardarEnArchivo();
    cout << "Producto eliminado correctamente." << endl;
}

void TiendaTech::generarReporte(const string& rutaReporte) const {
    ofstream rep(rutaReporte);
    if (!rep.is_open()) {
        rep.open("../" + rutaReporte);
    }
    if (!rep.is_open()) {
        cout << "Error: No se pudo crear el archivo de reporte." << endl;
        return;
    }

    double valorTotalInventario = 0.0;
    int totalCriticos = 0;

    rep << "\n==========REPORTE DE INVENTARIO - TECHSTORE==========\n";
    for (const ProductoTech* prod : inventario) {
        prod->mostrarDetalle(rep);
        valorTotalInventario += prod->calcularPrecioFinal() * prod->getStock();
        if (prod->tieneStockCritico()) {
            totalCriticos++;
        }
    }
    rep << "Total de productos distintos: " << inventario.size() << "\n";
    rep << "Productos en stock critico: " << totalCriticos << "\n";
    rep << "Valor total valorizado: S/ " << fixed << setprecision(2) << valorTotalInventario << "\n";
    rep.close();
    cout << "Reporte generado correctamente en " << rutaReporte << endl;
}
