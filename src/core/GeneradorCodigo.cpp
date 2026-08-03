#include "GeneradorCodigo.hpp"

std::string GenerarCodigo(const Mapa& mapa)
{
    std::string codigo = "const int mapa["
        + std::to_string(mapa.Filas()) + "][" + std::to_string(mapa.Columnas()) + "] = {\n";
    for (int f = 0; f < mapa.Filas(); ++f)
    {
        codigo += "    {";
        for (int c = 0; c < mapa.Columnas(); ++c)
        {
            codigo += std::to_string(mapa.Celda(f, c));
            if (c < mapa.Columnas() - 1)
                codigo += ", ";
        }
        codigo += (f < mapa.Filas() - 1) ? "},\n" : "}\n";
    }
    codigo += "};";
    return codigo;
}
