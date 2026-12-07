#include "Residente.h"
#include "ZonaComun.h"

Residente::Residente() {
    cedula = "";
    nombre = "";
    edad = 0;
    telefono = "";
}

Residente::Residente(string cedula, string nombre, int edad, string telefono) {
    this->cedula = cedula;
    this->nombre = nombre;
    this->edad = edad;
    this->telefono = telefono;
}

Residente::~Residente() {}

string Residente::getCedula() {
    return cedula;
}

void Residente::setCedula(string cedula) {
    this->cedula = cedula;
}

string Residente::getNombre() {
    return nombre;
}

void Residente::setNombre(string nombre) {
    this->nombre = nombre;
}

int Residente::getEdad() {
    return edad;
}

void Residente::setEdad(int edad) {
    this->edad = edad;
}

string Residente::getTelefono() {
    return telefono;
}

void Residente::setTelefono(string telefono) {
    this->telefono = telefono;
}

vector<ZonaComun*> Residente::getZonasReservadas() {
    return zonasReservadas;
}

void Residente::setZonasReservadas(vector<ZonaComun*> zonasReservadas) {
    this->zonasReservadas = zonasReservadas;
}

void Residente::mostrarInformacion() {
    cout << "Cedula: " << cedula << " | Nombre: " << nombre
         << " | Edad: " << edad << " | Tel: " << telefono << endl;
}

void Residente::reservarZonaComun(ZonaComun* zona) {
    if (zona != nullptr) {
        zonasReservadas.push_back(zona);
        list<Residente*> lista = zona->getResidentes();
        lista.push_back(this);
        zona->setResidentes(lista);
    }
}

void Residente::reservarZonaComun(ZonaComun* zona, string observacion) {
    reservarZonaComun(zona);
    if (zona != nullptr) {
        cout << "[Reserva con nota] " << nombre << " reservo " << zona->getNombre()
        << " -> Nota: " << observacion << endl;
    }
}

vector<string> Residente::mostrarNombresZonasReservadas() {
    vector<string> nombres;
    for (size_t i = 0; i < zonasReservadas.size(); i++) {
        nombres.push_back(zonasReservadas[i]->getNombre());
    }
    return nombres;
}