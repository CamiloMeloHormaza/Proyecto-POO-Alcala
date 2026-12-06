#ifndef ZONACOMUN_H
#define ZONACOMUN_H

#include <string>
#include <list>

using namespace std;

class Residente;

class ZonaComun {
private:
    string nombre;
    int aforoMaximo;
    double costoReserva;
    list<Residente*> residentes;

public:
    ZonaComun();
    ZonaComun(string nombre, int aforoMaximo, double costoReserva);

    string getNombre();
    void setNombre(string nombre);
    int getAforoMaximo();
    void setAforoMaximo(int aforoMaximo);
    double getCostoReserva();
    void setCostoReserva(double costoReserva);
    list<Residente*> getResidentes();
    void setResidentes(list<Residente*> residentes);

    double calcularPromedioEdadResidentes();
    int contarPropietarios();
};

#endif