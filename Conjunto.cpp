#include "Conjunto.h"
#include <string>

Conjunto::Conjunto(string nombre_, string nit_) {
    nombre = nombre_;
    nit = nit_;
}

Conjunto::~Conjunto() {
    // Agregación: si el conjunto se disuelve, residentes y zonas comunes siguen existiendo
}

string Conjunto::getNombre() {
    return nombre;
}

string Conjunto::getNit() {
    return nit;
}

void Conjunto::setNombre(string nombre_) {
    nombre = nombre_;
}

void Conjunto::setNit(string nit_) {
    nit = nit_;
}

vector<Residente*> Conjunto::getResidentes() {
    return residentes;
}

void Conjunto::setResidentes(vector<Residente*> residentes_) {
    residentes = residentes_;
}

vector<ZonaComun*> Conjunto::getZonasComunes() {
    return zonasComunes;
}

void Conjunto::setZonasComunes(vector<ZonaComun*> zonasComunes_) {
    zonasComunes = zonasComunes_;
}

void Conjunto::agregarResidente(Residente* residente) {
    if (residente != nullptr) {
        residentes.push_back(residente);
    }
}

void Conjunto::agregarZonaComun(ZonaComun* zona) {
    if (zona != nullptr) {
        zonasComunes.push_back(zona);
    }
}

Residente* Conjunto::buscarResidentePorCedula(string cedula) {
    for (size_t i = 0; i < residentes.size(); i++) {
        if (residentes[i]->getCedula() == cedula) {
            return residentes[i];
        }
    }
    return nullptr;
}