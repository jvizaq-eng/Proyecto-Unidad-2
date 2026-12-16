#include "Boleta.h"
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

Boleta::Boleta(string prod, int cant, double precio)
    : producto(prod), cantidad(cant), precioUnitario(precio) {}

double Boleta::calcularTotal() const {
    return cantidad * precioUnitario;
}

void Boleta::imprimir() const {
    cout << "=== BOLETA TECHSTORE ===" << '\n';
    cout << "Producto : " << producto << '\n';
    cout << "Cantidad : " << cantidad << '\n';
    cout << "Precio   : S/ " << fixed << setprecision(2) << precioUnitario << '\n';
    cout << "Total    : S/ " << fixed << setprecision(2) << calcularTotal() << '\n';
    cout << "========================" << '\n';
}

void Boleta::guardarTxt(const string& ruta) const {
    ofstream f(ruta.c_str());
    if (!f.is_open()) return;

    f << "=== BOLETA TECHSTORE ===" << '\n';
    f << "Producto : " << producto << '\n';
    f << "Cantidad : " << cantidad << '\n';
    f << "Precio   : S/ " << fixed << setprecision(2) << precioUnitario << '\n';
    f << "Total    : S/ " << fixed << setprecision(2) << calcularTotal() << '\n';
    f << "========================" << '\n';
    f.close();
}