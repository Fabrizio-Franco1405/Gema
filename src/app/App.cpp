#include "App.hpp"

App::App(int filas, int columnas)
    : mapa(filas, columnas)
{
}

Mapa& App::MapaActual()
{
    return mapa;
}

const Mapa& App::MapaActual() const
{
    return mapa;
}

void App::EstablecerHerramienta(Herramienta h)
{
    herramienta = h;
}

Herramienta App::HerramientaActual() const
{
    return herramienta;
}

void App::Redimensionar(int filas, int columnas)
{
    if (filas == mapa.Filas() && columnas == mapa.Columnas())
        return;
    GuardarEstado();
    mapa.Redimensionar(filas, columnas);
    MarcarCodigoSucio();
}

void App::Limpiar()
{
    if (mapa.CeldasPintadas() == 0)
        return;
    GuardarEstado();
    mapa.Limpiar();
    MarcarCodigoSucio();
}

void App::Nuevo()
{
    if (mapa.Filas() == 5 && mapa.Columnas() == 5 && mapa.CeldasPintadas() == 0)
        return;
    GuardarEstado();
    mapa.Redimensionar(5, 5);
    mapa.Limpiar();
    MarcarCodigoSucio();
}

void App::AplicarHerramienta(int f, int c)
{
    if (herramienta == Herramienta::Relleno)
    {
        if (mapa.Celda(f, c) != 0)
            return;
        GuardarEstado();
        mapa.Rellenar(f, c, 1);
        MarcarCodigoSucio();
        return;
    }

    const int destino = (herramienta == Herramienta::Pincel) ? 1 : 0;
    if (mapa.Celda(f, c) == destino)
        return;
    GuardarEstado();
    mapa.Pintar(f, c, destino);
    MarcarCodigoSucio();
}

bool App::PuedeDeshacer() const
{
    return !deshacer.empty();
}

bool App::PuedeRehacer() const
{
    return !rehacer.empty();
}

void App::Deshacer()
{
    if (deshacer.empty())
        return;
    rehacer.push_back(mapa);
    mapa = deshacer.back();
    deshacer.pop_back();
    MarcarCodigoSucio();
}

void App::Rehacer()
{
    if (rehacer.empty())
        return;
    deshacer.push_back(mapa);
    mapa = rehacer.back();
    rehacer.pop_back();
    MarcarCodigoSucio();
}

void App::SolicitarSalir()
{
    solicitaSalir = true;
}

bool App::SolicitaSalir() const
{
    return solicitaSalir;
}

void App::GuardarEstado()
{
    deshacer.push_back(mapa);
    if (deshacer.size() > 100)
        deshacer.erase(deshacer.begin());
    rehacer.clear();
}

const std::string& App::Codigo()
{
    if (codigoSucio)
        RegenerarCodigo();
    return codigo;
}

void App::RegenerarCodigo()
{
    codigo = GenerarCodigo(mapa);
    codigoSucio = false;
}

void App::MarcarCodigoSucio()
{
    codigoSucio = true;
}

int App::CeldasPintadas() const
{
    return mapa.CeldasPintadas();
}
