#ifndef BOLETA_H
#define BOLETA_H

#include <string>

using namespace std;

class Boleta {
private:
    string producto;
    int cantidad;
    double precioUnitario;

public:
    Boleta(string prod, int cant, double precio);
    double calcularTotal() const;
    void imprimir() const;
    void guardarTxt(const string& ruta = "../reportes/boleta.txt") const;
};

#endif