# Sistema de Inventario y Ventas de Artículos de Tecnología (TechStore UNJBG)

Aplicación de consola desarrollada en C++ aplicando Programación Orientada a Objetos (clases abstractas, herencia, polimorfismo, composición, sobrecarga de operadores) y persistencia en archivos de texto para la gestión de inventario, ventas y alertas de stock crítico.

## Integrantes del Equipo
* **Integrante 1:** Miriam Aydde Illacutipa Choque – Usuario GitHub: miriamillacutipa
* **Integrante 2:** Brus Emerson Layme Quispe – Usuario GitHub: blaymeq-oss
* **Integrante 3:** Jennifer Elia Viza Quispe – Usuario GitHub: jvizaq-eng

## Enlace al Informe Colaborativo
* [Informe Final en Google Docs](https://docs.google.com/document/d/1-bq7_Ve5iwgWLuOji4Ox7Lia3thim2KVymYG5Bl2Cwk/edit?usp=sharing)

## Problema Abordado y Solución Implementada
Las tiendas de tecnología manejan categorías de productos con distintas reglas comerciales (seguros por equipos mayores, promociones por accesorios incluidos y garantías diferenciadas). El sistema permite registrar, consultar, actualizar, eliminar y vender artículos de tecnología descontando stock en tiempo real, alertando cuando un producto alcanza su stock mínimo y exportando reportes detallados en `.txt`.

## Requisitos de Compilación y Ejecución
* Compilador C++ compatible con estándar C++11 o superior (`g++` / MinGW).
* Sistema operativo Windows, Linux o macOS.

## Instrucciones para Compilar y Ejecutar
Desde la carpeta raíz del repositorio, ejecutar en terminal:
```bash
g++ src/main.cpp -o programa
./programa
```

## Principales Funcionalidades
1. **Registro de productos** por categoría (`Laptop/Equipo`, `Smartphone/Tablet`, `Periférico/Accesorio`) evitando códigos duplicados.
2. **Consulta y listado general** con cálculo polimórfico de precio final y meses de garantía.
3. **Alertas de stock crítico** cuando el stock actual es menor o igual al stock mínimo permitido.
4. **Registro de ventas y reposición de stock** con actualización automática en `data/datos_iniciales.txt`.
5. **Búsqueda por código y ordenamiento** por precio final o cantidad de stock.
6. **Generación de reporte de inventario** en `reportes/reporte_inventario.txt`.

## Casos de Prueba
* **Caso 1 (Duplicidad):** Intentar registrar un producto con código `TEC-01` existente -> El sistema lo rechaza mediante sobrecarga del operador `==`.
* **Caso 2 (Polimorfismo en precios):** Listar `TEC-01` (Laptop), `TEC-02` (Smartphone sin cargador) y `TEC-03` (Mouse inalámbrico) -> Cada uno aplica su propia fórmula de recargo/descuento.
* **Caso 3 (Stock crítico y persistencia):** Vender unidades de un producto hasta dejarlo por debajo de su mínimo, cerrar el programa y volver a abrirlo -> El stock actualizado persiste y muestra `[ALERTA STOCK CRITICO]`.
