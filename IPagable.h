#ifndef IPAGABLE_H
#define IPAGABLE_H

class IPagable {
public:
    virtual double calcularPagoMensual() = 0; 
    virtual ~IPagable() {}
};

#endif