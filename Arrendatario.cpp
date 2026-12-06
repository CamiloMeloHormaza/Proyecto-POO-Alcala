#include "Arrendatario.h"
#include <iostream>

Arrendatario::Arrendatario() : Residente() {
    canon = 0.0;
    fechaInicioContrato = "";
}

Arrendatario::Arrendatario(string cedula, string nombre, int edad, string telefono, double canon, string fechaInicioContrato)
    : Residente(cedula, nombre, edad, telefono) {
    this->canon = canon;
    this->fechaInicioContrato = fechaInicioContrato;
}

Arrendatario::~Arrendatario() {}

double Arrendatario::getCanon() {
    return canon;
}

void Arrendatario::setCanon(double canon) {
    this->canon = canon;
}

string Arrendatario::getFechaInicioContrato() {
    return fechaInicioContrato;
}

void Arrendatario::setFechaInicioContrato(string fechaInicioContrato) {
    this->fechaInicioContrato = fechaInicioContrato;
}

double Arrendatario::calcularPagoMensual() {
    return canon * 1.05; // Canon + 5% de servicios comunes
}

void Arrendatario::mostrarInformacion() {
    cout << "[ARRENDATARIO] ";
    Residente::mostrarInformacion();
    cout << "   Inicio contrato: " << fechaInicioContrato
    << " | Pago Mensual (+5%): $" << calcularPagoMensual() << endl;
}