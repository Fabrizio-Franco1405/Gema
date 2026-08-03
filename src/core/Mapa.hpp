#pragma once

#include <cstddef>
#include <vector>

class Mapa
{
public:
    Mapa(int filas, int columnas);

    int Filas() const;
    int Columnas() const;

    int Celda(int f, int c) const;
    void Pintar(int f, int c, int valor);
    void Rellenar(int f, int c, int valor);
    void Redimensionar(int filas, int columnas);
    void Limpiar();
    int CeldasPintadas() const;

private:
    std::size_t Indice(int f, int c) const;

    int filas;
    int columnas;
    std::vector<int> celdas;
};
