#ifndef SMARTPHONEOTABLET_H
#define SMARTPHONEOTABLET_H

#include "ProductoTech.h"
#include <iomanip>
#include <ostream>
#include <sstream>

using namespace std;

class SmartphoneOTablet : public ProductoTech {
private:
    double tamanoPantalla;
    bool incluyeCargador;

public:
    SmartphoneOTablet(string cod, string nom, string mar, double precio, int stk, int stkMin, double pantalla, bool cargador)
        : ProductoTech(cod, nom, mar, precio, stk, stkMin), tamanoPantalla(pantalla), incluyeCargador(cargador) {}

    double getTamanoPantalla() const { return tamanoPantalla; }
    bool getIncluyeCargador() const { return incluyeCargador; }

    void setTamanoPantalla(double nuevaPantalla) { tamanoPantalla = nuevaPantalla; }
    void setIncluyeCargador(bool cargador) { incluyeCargador = cargador; }

    double calcularPrecioFinal() const override {
        double base = incluyeCargador ? (precioBase + 45.0) : precioBase;
        return base * 1.04;
    }

    int obtenerGarantiaMeses() const override { return 12; }
    string getCategoria() const override { return "SMARTPHONE"; }

    string serializar() const override {
        stringstream ss;
        ss << "SMARTPHONE|" << codigo << "|" << nombre << "|" << marca << "|"
           << fixed << setprecision(2) << precioBase << "|" << stock << "|" << stockMinimo << "|"
           << fixed << setprecision(1) << tamanoPantalla << "|" << (incluyeCargador ? 1 : 0);
        return ss.str();
    }

    void mostrarDetalle(ostream& os) const override {
        os << "[" << codigo << "] " << nombre << " (" << marca << ") | Cat: Smartphone/Tablet"
           << " | Pantalla: " << fixed << setprecision(1) << tamanoPantalla << "\""
           << " | Cargador: " << (incluyeCargador ? "Incluido" : "No incluido")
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