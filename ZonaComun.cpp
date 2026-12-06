#include "ZonaComun.h"
#include "Residente.h"
#include "Propietario.h"
#include <string>
#include <stdexcept>

using namespace std;

ZonaComun::ZonaComun() {
    nombre = "";
    aforoMaximo = 0;
    costoReserva = 0.0;
}

ZonaComun::ZonaComun(string nombre, int aforoMaximo, double costoReserva) {
    this->nombre = nombre;
    this->aforoMaximo = aforoMaximo;
    this->costoReserva = costoReserva;
}

string ZonaComun::getNombre() {
    return this->nombre;
}

void ZonaComun::setNombre(string nombre) {
    this->nombre = nombre;
}

int ZonaComun::getAforoMaximo() {
    return this->aforoMaximo;
}

void ZonaComun::setAforoMaximo(int aforoMaximo) {
    if (aforoMaximo <= 0) {
        throw invalid_argument("El aforo maximo debe ser mayor que cero.");
    }
    this->aforoMaximo = aforoMaximo;
}

double ZonaComun::getCostoReserva() {
    return this->costoReserva;
}

void ZonaComun::setCostoReserva(double costoReserva) {
    if (costoReserva <= 0.0) {
        throw invalid_argument("El costo de reserva debe ser mayor que cero.");
    }
    this->costoReserva = costoReserva;
}

list<Residente*> ZonaComun::getResidentes() {
    return residentes;
}

void ZonaComun::setResidentes(list<Residente*> residentes) {
    this->residentes = residentes;
}

double ZonaComun::calcularPromedioEdadResidentes() {
    if (residentes.empty()) {
        throw logic_error("No hay residentes para calcular el promedio de edad.");
    }
    double suma = 0.0;
    for (Residente* residente : residentes) {
        suma += residente->getEdad();
    }
    return suma / residentes.size();
}

int ZonaComun::contarPropietarios() {
    int suma = 0;
    for (Residente* residente : residentes) {
        if (dynamic_cast<Propietario*>(residente) != nullptr) {
            suma++;
        }
    }
    return suma;
}