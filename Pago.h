#ifndef PAGO_H
#define PAGO_H

#include <string>

using namespace std;

class Pago {
private:
    string fecha;
    double valor;
    string mesQueCubre;

public:
    Pago();
    Pago(string fecha, double valor, string mesQueCubre);

    string getFecha();
    void setFecha(string fecha);
    double getValor();
    void setValor(double valor);
    string getMesQueCubre();
    void setMesQueCubre(string mesQueCubre);
};

#endif