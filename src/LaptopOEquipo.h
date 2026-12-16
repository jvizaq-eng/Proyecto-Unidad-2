#ifndef LAPTOPOEQUIPO_H
#define LAPTOPOEQUIPO_H

#include "ProductoTech.h"
#include <iomanip>
#include <ostream>
#include <sstream>

using namespace std;

class LaptopOEquipo : public ProductoTech {
private:
    int ramGB;
    int almacenamientoGB;

public:
    LaptopOEquipo(string cod, string nom, string mar, double precio, int stk, int stkMin, int ram, int alm)
        : ProductoTech(cod, nom, mar, precio, stk, stkMin), ramGB(ram), almacenamientoGB(alm) {}

    int getRamGB() const { return ramGB; }
    int getAlmacenamientoGB() const { return almacenamientoGB; }

    // Recargo del 3% sobre el precio base para equipos/laptops
    double calcularPrecioFinal() const override {
        return precioBase * 1.03;
    }

    int obtenerGarantiaMeses() const override { return 12; }
    string getCategoria() const override { return "LAPTOP"; }

    string serializar() const override {
        stringstream ss;
        ss << "LAPTOP|" << codigo << "|" << nombre << "|" << marca << "|"
           << fixed << setprecision(2) << precioBase << "|"
           << stock << "|" << stockMinimo << "|" << ramGB << "|" << almacenamientoGB;
        return ss.str();
    }

    void mostrarDetalle(ostream& os) const override {
        os << "[" << codigo << "] " << nombre << " (" << marca << ") | Cat: Laptop/Equipo"
           << " | Specs: " << ramGB << "GB RAM / " << almacenamientoGB << "GB SSD"
           << " | Precio Final: S/ " << fixed << setprecision(2) << calcularPrecioFinal()
           << " | Garantia: " << obtenerGarantiaMeses() << " meses"
           << " | Stock: " << stock;
        if (tieneStockCritico()) {
            os << " [ALERTA STOCK CRITICO]";
        }
        os << '\n';
    }
};

#endif