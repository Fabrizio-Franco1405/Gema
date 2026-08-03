#pragma once

#include "core/Mapa.hpp"
#include "core/GeneradorCodigo.hpp"

#include <string>
#include <vector>

enum class Herramienta { Pincel, Goma, Relleno };

class App
{
public:
    App(int filas = 5, int columnas = 5);

    Mapa& MapaActual();
    const Mapa& MapaActual() const;

    void EstablecerHerramienta(Herramienta h);
    Herramienta HerramientaActual() const;

    void Redimensionar(int filas, int columnas);
    void Limpiar();
    void Nuevo();
    void AplicarHerramienta(int f, int c);

    bool PuedeDeshacer() const;
    bool PuedeRehacer() const;
    void Deshacer();
    void Rehacer();

    void SolicitarSalir();
    bool SolicitaSalir() const;

    const std::string& Codigo();
    int CeldasPintadas() const;

private:
    void GuardarEstado();
    void MarcarCodigoSucio();
    void RegenerarCodigo();

    Mapa mapa;
    Herramienta herramienta = Herramienta::Pincel;
    std::string codigo;
    bool codigoSucio = true;
    bool solicitaSalir = false;
    std::vector<Mapa> deshacer;
    std::vector<Mapa> rehacer;
};
