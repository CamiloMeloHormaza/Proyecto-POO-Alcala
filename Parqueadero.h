#ifndef PARQUEADERO_H
#define PARQUEADERO_H

#include <string>
using namespace std;
class Propietario;//declaracion adelantada

class Parqueadero{
private:
int numero;
bool cubierto;
Propietario* propietario;
public:
Parqueadero(int numero, bool cubierto);
int getNumero();
void setNumero(int numero);
bool isCubierto();
void setCubierto(bool cubierto);
Propietario* getPropietario();
void setPropietario(Propietario* propietario);
string mostrarNombrePropietario();
int mostrarNumeroApartamentoPropietario();
};

#endif
