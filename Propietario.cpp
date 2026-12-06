#include "Propietario.h"
#include "Parqueadero.h"

Propietario::Propietario(string cedula, string nombre, int edad, string telefono,
                         int numeroApartamento, double areaM2)
    : Residente(cedula, nombre, edad, telefono) {
    this->numeroApartamento = numeroApartamento;
    this->areaM2 = areaM2;
    parqueadero = nullptr;
    representante = nullptr;
}

int Propietario::getNumeroApartamento() {
    return numeroApartamento;
}

void Propietario::setNumeroApartamento(int numeroApartamento) {
    this->numeroApartamento = numeroApartamento;
}

double Propietario::getAreaM2() {
    return areaM2;
}

void Propietario::setAreaM2(double areaM2) {
    this->areaM2 = areaM2;
}

Parqueadero* Propietario::getParqueadero() {
    return parqueadero;
}

void Propietario::setParqueadero(Parqueadero* parqueadero) {
    this->parqueadero = parqueadero;
    if (parqueadero != nullptr && parqueadero->getPropietario() != this) {
        parqueadero->setPropietario(this);
    }
}

vector<Pago> Propietario::getHistorialPagos() {
    return historialPagos;
}

void Propietario::setHistorialPagos(vector<Pago> historialPagos) {
    this->historialPagos = historialPagos;
}

Propietario* Propietario::getRepresentante() {
    return representante;
}

void Propietario::setRepresentante(Propietario* representante) {
    this->representante = representante;
}

vector<Propietario*> Propietario::getRepresentados() {
    return representados;
}

void Propietario::setRepresentados(vector<Propietario*> representados) {
    this->representados = representados;
}

double Propietario::calcularPagoMensual() {
    return areaM2 * 4000;
}

int Propietario::mostrarNumeroParqueadero() {
    if (parqueadero == nullptr) {
        return 0;
    }
    return parqueadero->getNumero();
}

bool Propietario::esParqueaderoCubierto() {
    if (parqueadero == nullptr) {
        return false;
    }
    return parqueadero->isCubierto();
}

void Propietario::registrarPago(Pago pago) {
    historialPagos.push_back(pago);
}

double Propietario::calcularTotalPagado() {
    double total = 0;
    for (Pago pago : historialPagos) {
        total += pago.getValor();
    }
    return total;
}

double Propietario::calcularDeuda(int mesesTranscurridos) {
    double deuda = (calcularPagoMensual() * mesesTranscurridos) - calcularTotalPagado();
    if (deuda < 0) {
        deuda = 0;
    }
    return deuda;
}

void Propietario::agregarRepresentado(Propietario* p) {
    if (p == nullptr) {
        return;
    }
    representados.push_back(p);
    p->setRepresentante(this);
}

vector<string> Propietario::mostrarNombresRepresentados() {
    vector<string> nombres;
    for (Propietario* representado : representados) {
        nombres.push_back(representado->getNombre());
    }
    return nombres;
}