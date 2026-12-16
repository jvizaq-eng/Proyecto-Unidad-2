#ifndef ACCESORIOOPERIFERICO_H
#define ACCESORIOOPERIFERICO_H

#include "ProductoTech.h"
#include <iomanip>
#include <ostream>
#include <sstream>

using namespace std;

class AccesorioOPeriferico : public ProductoTech {
private:
    string tipoConexion;
    bool esInalambrico;

public:
    AccesorioOPeriferico(string cod, string nom, string mar, double precio, int stk, int stkMin, string conexion, bool inalambrico)
        : ProductoTech(cod, nom, mar, precio, stk, stkMin), tipoConexion(conexion), esInalambrico(inalambrico) {}

    string getTipoConexion() const { return tipoConexion; }
    bool getEsInalambrico() const { return esInalambrico; }

    void setTipoConexion(string nuevaConexion) { tipoConexion = nuevaConexion; }
    void setEsInalambrico(bool inalambrico) { esInalambrico = inalambrico; }

    // 5% de recargo si es inalambrico, 2% si es cableado
    double calcularPrecioFinal() const override {
        return esInalambrico ? precioBase * 1.05 : precioBase * 1.02;
    }

    int obtenerGarantiaMeses() const override { return 6; }
    string getCategoria() const override { return "ACCESORIO"; }

    string serializar() const override {
        stringstream ss;
        ss << "ACCESORIO|" << codigo << "|" << nombre << "|" << marca << "|"
           << fixed << setprecision(2) << precioBase << "|"
           << stock << "|" << stockMinimo << "|" << tipoConexion << "|" << (esInalambrico ? 1 : 0);
        return ss.str();
    }

    void mostrarDetalle(ostream& os) const override {
        os << "[" << codigo << "] " << nombre << " (" << marca << ") | Cat: Accesorio/Periferico"
           << " | Conexion: " << tipoConexion << (esInalambrico ? " (Inalambrico)" : " (Cableado)")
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