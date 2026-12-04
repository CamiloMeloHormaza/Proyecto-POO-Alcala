#ifndef RESIDENTE_H
#define RESIDENTE_H

#include <iostream>
#include <string>
#include <vector>
#include "IPagable.h"

using namespace std;

class ZonaComun; // Declaración adelantada

class Residente : public IPagable {
protected:
    string cedula;
    string nombre;
    int edad;
    string telefono;
    vector<ZonaComun*> zonasReservadas;

public:
    Residente();
    Residente(string cedula, string nombre, int edad, string telefono);
    virtual ~Residente();

    string getCedula();
    void setCedula(string cedula);
    string getNombre();
    void setNombre(string nombre);
    int getEdad();
    void setEdad(int edad);
    string getTelefono();
    void setTelefono(string telefono);
    vector<ZonaComun*> getZonasReservadas();
    void setZonasReservadas(vector<ZonaComun*> zonasReservadas);

    virtual void mostrarInformacion(); // Para sobreescritura y polimorfismo
    void reservarZonaComun(ZonaComun* zona);
    
    // Sobrecarga de método (Polimorfismo de sobrecarga)
    void reservarZonaComun(ZonaComun* zona, string observacion);
    vector<string> mostrarNombresZonasReservadas();

    virtual double calcularPagoMensual() = 0; // Clase abstracta
};

#endif