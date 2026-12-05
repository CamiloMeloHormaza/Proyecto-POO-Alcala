#include "ZonaComun.h"
#include "Residente.h"
#include <string>
using namespace std;
ZonaComun::ZonaComun(){
    nombre="";
    aforoMaximo=0;
    costoReserva=0.0;
}

ZonaComun::ZonaComun(string nombre, int aforoMaximo, double costoReserva){
    this->nombre=nombre;
    this->aforoMaximo=aforoMaximo;
    this->costoReserva=costoReserva;
}

string ZonaComun::getNombre(){
    return this->nombre;
}

void ZonaComun::setNombre(string nombre){
    this->nombre=nombre;
}

int ZonaComun::getAforoMaximo(){
    return this->aforoMaximo;
}

void ZonaComun::setAforoMaximo(int aforoMaximo){
    this->aforoMaximo=aforoMaximo;
}

double ZonaComun::getCostoReserva(){
    return this->costoReserva;
}

void ZonaComun::setCostoReserva(double costoReserva){
    this->costoReserva=costoReserva;
}
list<Residente*> ZonaComun::getResidentes(){return residentes;}
void ZonaComun::setResidentes(list<Residente*> residentes){this->residentes=residentes;}
double ZonaComun::calcularPromedioEdadResidentes(){
    if (residentes.empty()){
        return 0.0;
    } else {
        double suma=0.0;
        for (Residente* residente : residentes){
            suma+=residente->getEdad();
        };
        return suma/residentes.size();
    }
}
int ZonaComun::contarResidentes(){
int suma=0;
for(Residente* residente : residentes){
    if (residente!=nullptr)
    suma++;
}
return suma;
}
