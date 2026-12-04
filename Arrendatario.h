#ifndef ARRENDATARIO_H
#define ARRENDATARIO_H

#include <string>
#include "Residente.h"

using namespace std;

class Arrendatario : public Residente {
private:
    double canon;
    string fechaInicioContrato;

public:
    Arrendatario();
    Arrendatario(string cedula, string nombre, int edad, string telefono,
                 double canon, string fechaInicioContrato);
    ~Arrendatario();

    double getCanon();
    void setCanon(double canon);
    string getFechaInicioContrato();
    void setFechaInicioContrato(string fechaInicioContrato);

    double calcularPagoMensual() override;
    void mostrarInformacion() override;
};

#endif