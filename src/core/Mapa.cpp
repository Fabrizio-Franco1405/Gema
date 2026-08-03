#include "Mapa.hpp"

#include <algorithm>

Mapa::Mapa(int filas, int columnas)
    : filas(filas)
    , columnas(columnas)
    , celdas(static_cast<std::size_t>(filas) * static_cast<std::size_t>(columnas), 0)
{
}

int Mapa::Filas() const
{
    return filas;
}

int Mapa::Columnas() const
{
    return columnas;
}

std::size_t Mapa::Indice(int f, int c) const
{
    return static_cast<std::size_t>(f) * static_cast<std::size_t>(columnas) + static_cast<std::size_t>(c);
}

int Mapa::Celda(int f, int c) const
{
    return celdas[Indice(f, c)];
}

void Mapa::Pintar(int f, int c, int valor)
{
    celdas[Indice(f, c)] = valor;
}

void Mapa::Rellenar(int f, int c, int valor)
{
    if (f < 0 || f >= filas || c < 0 || c >= columnas)
        return;
    const int original = celdas[Indice(f, c)];
    if (original == valor)
        return;

    std::vector<int> pendientes;
    pendientes.push_back(Indice(f, c));
    while (!pendientes.empty())
    {
        const std::size_t idx = pendientes.back();
        pendientes.pop_back();
        if (celdas[idx] != original)
            continue;
        celdas[idx] = valor;

        const int fila = static_cast<int>(idx / static_cast<std::size_t>(columnas));
        const int col = static_cast<int>(idx % static_cast<std::size_t>(columnas));
        if (fila > 0)
            pendientes.push_back(Indice(fila - 1, col));
        if (fila < filas - 1)
            pendientes.push_back(Indice(fila + 1, col));
        if (col > 0)
            pendientes.push_back(Indice(fila, col - 1));
        if (col < columnas - 1)
            pendientes.push_back(Indice(fila, col + 1));
    }
}

void Mapa::Redimensionar(int filasNuevas, int columnasNuevas)
{
    std::vector<int> nuevas(static_cast<std::size_t>(filasNuevas) * static_cast<std::size_t>(columnasNuevas), 0);
    const int minFilas = std::min(filas, filasNuevas);
    const int minColumnas = std::min(columnas, columnasNuevas);
    for (int f = 0; f < minFilas; ++f)
        for (int c = 0; c < minColumnas; ++c)
            nuevas[static_cast<std::size_t>(f) * static_cast<std::size_t>(columnasNuevas) + static_cast<std::size_t>(c)]
                = celdas[Indice(f, c)];
    filas = filasNuevas;
    columnas = columnasNuevas;
    celdas.swap(nuevas);
}

void Mapa::Limpiar()
{
    std::fill(celdas.begin(), celdas.end(), 0);
}

int Mapa::CeldasPintadas() const
{
    return static_cast<int>(std::count(celdas.begin(), celdas.end(), 1));
}
