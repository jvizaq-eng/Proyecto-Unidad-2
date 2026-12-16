#include "TiendaTech.h"
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

TiendaTech::TiendaTech(const string& ruta) : rutaArchivo(ruta) {
    cargarDesdeArchivo();
}

TiendaTech::~TiendaTech() {
    for (ProductoTech* p : inventario) {
        delete p;
    }
    inventario.clear();
}

int TiendaTech::buscarIndice(const string& codigo) const {
    for (size_t i = 0; i < inventario.size(); ++i) {
        if (inventario[i] != nullptr && inventario[i]->getCodigo() == codigo) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void TiendaTech::cargarDesdeArchivo() {
    ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) {
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        stringstream ss(linea);
        string tipo;
        if (!getline(ss, tipo, '|')) continue;

        string cod, nom, mar, sPrecio, sStock, sMin, extra1, extra2;
        if (!getline(ss, cod, '|') ||
            !getline(ss, nom, '|') ||
            !getline(ss, mar, '|') ||
            !getline(ss, sPrecio, '|') ||
            !getline(ss, sStock, '|') ||
            !getline(ss, sMin, '|') ||
            !getline(ss, extra1, '|') ||
            !getline(ss, extra2, '|')) {
            continue;
        }

        double precio = atof(sPrecio.c_str());
        int stock = atoi(sStock.c_str());
        int stockMin = atoi(sMin.c_str());

        if (buscarIndice(cod) != -1) continue;

        if (tipo == "LAPTOP") {
            int ram = atoi(extra1.c_str());
            int alm = atoi(extra2.c_str());
            inventario.push_back(new LaptopOEquipo(cod, nom, mar, precio, stock, stockMin, ram, alm));
        } else if (tipo == "SMARTPHONE") {
            double pantalla = atof(extra1.c_str());
            bool cargador = (atoi(extra2.c_str()) != 0);
            inventario.push_back(new SmartphoneOTablet(cod, nom, mar, precio, stock, stockMin, pantalla, cargador));
        } else if (tipo == "ACCESORIO") {
            bool inalambrico = (atoi(extra2.c_str()) != 0);
            inventario.push_back(new AccesorioOPeriferico(cod, nom, mar, precio, stock, stockMin, extra1, inalambrico));
        }
    }

    archivo.close();
}

void TiendaTech::guardarEnArchivo() const {
    ofstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo para guardar: " << rutaArchivo << '\n';
        return;
    }

    for (size_t i = 0; i < inventario.size(); ++i) {
        if (inventario[i] != nullptr) {
            archivo << inventario[i]->serializar() << '\n';
        }
    }

    archivo.close();
}

bool TiendaTech::agregarProducto(ProductoTech* nuevo) {
    if (nuevo == nullptr) {
        cout << "Producto invalido." << '\n';
        return false;
    }
    if (buscarIndice(nuevo->getCodigo()) != -1) {
        cout << "Ya existe un producto con el codigo: " << nuevo->getCodigo() << '\n';
        delete nuevo;
        return false;
    }
    inventario.push_back(nuevo);
    return true;
}

void TiendaTech::listarProductos() const {
    if (inventario.empty()) {
        cout << "No hay productos registrados en el inventario." << '\n';
        return;
    }
    for (size_t i = 0; i < inventario.size(); ++i) {
        if (inventario[i] != nullptr) {
            cout << (i + 1) << ". " << *inventario[i];
        }
    }
}

void TiendaTech::buscarPorCodigo(const string& codigo) const {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "No se encontro ningun producto con el codigo '" << codigo << "'." << '\n';
        return;
    }
    cout << *inventario[idx];
}

void TiendaTech::comprarStock(const string& codigo, int cantidad) {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "Producto no encontrado." << '\n';
        return;
    }
    if (cantidad <= 0) {
        cout << "Cantidad invalida." << '\n';
        return;
    }
    *inventario[idx] + cantidad;
    cout << "Stock actualizado. Nuevo stock: " << inventario[idx]->getStock() << '\n';
}

void TiendaTech::venderProducto(const string& codigo, int cantidad) {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "Producto no encontrado." << '\n';
        return;
    }
    if (cantidad <= 0) {
        cout << "Cantidad invalida." << '\n';
        return;
    }
    int actual = inventario[idx]->getStock();
    if (cantidad > actual) {
        cout << "Stock insuficiente. Disponible: " << actual << '\n';
        return;
    }
    inventario[idx]->setStock(actual - cantidad);
    cout << "Venta realizada. Stock restante: " << inventario[idx]->getStock() << '\n';
}

void TiendaTech::mostrarAlertasCriticas() const {
    bool hayCriticos = false;
    for (size_t i = 0; i < inventario.size(); ++i) {
        if (inventario[i] != nullptr && inventario[i]->tieneStockCritico()) {
            cout << *inventario[i];
            hayCriticos = true;
        }
    }
    if (!hayCriticos) {
        cout << "No hay productos en stock critico." << '\n';
    }
}

void TiendaTech::ordenarPorPrecio() {
    sort(inventario.begin(), inventario.end(), [](const ProductoTech* a, const ProductoTech* b) {
        return *a < *b;
    });
    cout << "Inventario ordenado de menor a mayor precio final." << '\n';
}

void TiendaTech::eliminarProducto(const string& codigo) {
    int idx = buscarIndice(codigo);
    if (idx == -1) {
        cout << "Producto no encontrado." << '\n';
        return;
    }
    delete inventario[idx];
    inventario.erase(inventario.begin() + idx);
    cout << "Producto eliminado correctamente." << '\n';
}

void TiendaTech::generarReporte(const string& rutaReporte) const {
    ofstream rep(rutaReporte.c_str());
    if (!rep.is_open()) {
        cout << "No se pudo crear el reporte en: " << rutaReporte << '\n';
        cout << "Asegurate de que exista la carpeta 'reportes' en la raiz del proyecto." << '\n';
        return;
    }

    rep << "=== REPORTE DE INVENTARIO TECHSTORE ===\n";
    rep << "Total de productos: " << inventario.size() << "\n\n";
    for (size_t i = 0; i < inventario.size(); ++i) {
        if (inventario[i] != nullptr) {
            rep << *inventario[i];
        }
    }
    rep.close();
    cout << "Reporte generado en: " << rutaReporte << '\n';
}
string TiendaTech::obtenerNombreProducto(const string& codigo) const {
    int idx = buscarIndice(codigo);
    if (idx == -1 || inventario[idx] == nullptr) {
        return "";
    }
    return inventario[idx]->getNombre();
}

double TiendaTech::obtenerPrecioFinalProducto(const string& codigo) const {
    int idx = buscarIndice(codigo);
    if (idx == -1 || inventario[idx] == nullptr) {
        return 0.0;
    }
    return inventario[idx]->calcularPrecioFinal();
}