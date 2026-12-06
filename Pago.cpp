#include "Pago.h"

Pago::Pago() {
    fecha = "";
    valor = 0.0;
    mesQueCubre = "";
}

Pago::Pago(string fecha, double valor, string mesQueCubre) {
    this->fecha = fecha;
    this->valor = valor;
    this->mesQueCubre = mesQueCubre;
}

string Pago::getFecha() {
    return fecha;
}

void Pago::setFecha(string fecha) {
    this->fecha = fecha;
}

double Pago::getValor() {
    return valor;
}

void Pago::setValor(double valor) {
    this->valor = valor;
}

string Pago::getMesQueCubre() {
    return mesQueCubre;
}

void Pago::setMesQueCubre(string mesQueCubre) {
    this->mesQueCubre = mesQueCubre;
}