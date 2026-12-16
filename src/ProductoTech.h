#ifndef PRODUCTOTECH_H
#define PRODUCTOTECH_H

#include <iostream>
#include <string>

using namespace std;

class ProductoTech {
protected:
    string codigo;
    string nombre;
    string marca;
    double precioBase;
    int stock;
    int stockMinimo;

public:
    ProductoTech(string cod, string nom, string mar, double precio, int stk, int stkMin)
        : codigo(cod), nombre(nom), marca(mar), precioBase(precio), stock(stk), stockMinimo(stkMin) {}

    virtual ~ProductoTech() {}

    string getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    string getMarca() const { return marca; }
    double getPrecioBase() const { return precioBase; }
    int getStock() const { return stock; }
    int getStockMinimo() const { return stockMinimo; }

    void setNombre(const string& nuevoNombre) {
        if (!nuevoNombre.empty()) nombre = nuevoNombre;
    }

    void setMarca(const string& nuevaMarca) {
        if (!nuevaMarca.empty()) marca = nuevaMarca;
    }

    void setPrecioBase(double nuevoPrecio) {
        if (nuevoPrecio >= 0) precioBase = nuevoPrecio;
    }

    void setStock(int nuevoStock) {
        if (nuevoStock >= 0) stock = nuevoStock;
    }

    void setStockMinimo(int nuevoMinimo) {
        if (nuevoMinimo >= 0) stockMinimo = nuevoMinimo;
    }

    bool tieneStockCritico() const { return stock <= stockMinimo; }

    virtual double calcularPrecioFinal() const = 0;
    virtual int obtenerGarantiaMeses() const = 0;
    virtual string getCategoria() const = 0;
    virtual string serializar() const = 0;
    virtual void mostrarDetalle(ostream& os) const = 0;

    bool operator==(const ProductoTech& otro) const {
        return this->codigo == otro.codigo;
    }

    bool operator<(const ProductoTech& otro) const {
        return this->calcularPrecioFinal() < otro.calcularPrecioFinal();
    }

    ProductoTech& operator+(int cantidadComprada) {
        if (cantidadComprada > 0) {
            this->stock += cantidadComprada;
        }
        return *this;
    }

    friend ostream& operator<<(ostream& os, const ProductoTech& p) {
        p.mostrarDetalle(os);
        return os;
    }
};

#endif