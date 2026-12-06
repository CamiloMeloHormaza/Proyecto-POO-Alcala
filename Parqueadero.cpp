#include "Parqueadero.h"
#include "Propietario.h"
#include <string>
#include <stdexcept>

using namespace std;

Parqueadero::Parqueadero(int numero, bool cubierto) {
    this->numero = numero;
    this->cubierto = cubierto;
    this->propietario = nullptr;
}

int Parqueadero::getNumero() {
    return numero;
}

void Parqueadero::setNumero(int numero) {
    if (numero <= 0) {
        throw invalid_argument("El numero del parqueadero debe ser mayor que cero.");
    }
    this->numero = numero;
}

bool Parqueadero::isCubierto() {
    return cubierto;
}

void Parqueadero::setCubierto(bool cubierto) {
    this->cubierto = cubierto;
}

Propietario* Parqueadero::getPropietario() {
    return propietario;
}

void Parqueadero::setPropietario(Propietario* propietario) {
    this->propietario = propietario;
}

string Parqueadero::mostrarNombrePropietario() {
    if (propietario != nullptr) {
        return propietario->getNombre();
    }
    return "No hay propietario asignado.";
}

int Parqueadero::mostrarNumeroApartamentoPropietario() {
    if (propietario != nullptr) {
        return propietario->getNumeroApartamento();
    }
    return 0;
}

