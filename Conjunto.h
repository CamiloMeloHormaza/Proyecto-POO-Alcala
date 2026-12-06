#ifndef CONJUNTO_H
#define CONJUNTO_H
#include <vector>
#include <string>
#include "ZonaComun.h"
#include "Residente.h"
using namespace std;
class Residente;
class Conjunto{
private:
	string nombre;
	string nit;
	vector<Residente*> residentes;
	vector<ZonaComun*> zonasComunes;
public:
	Conjunto(string nombre_, string nit_);
	~Conjunto();
	string getNombre();
	void setNombre(string nombre_);
	string getNit();
	void setNit(string nit_);
	vector<Residente*> getResidentes();
	void setResidentes(vector<Residente*> residentes_);
	vector<ZonaComun*> getZonasComunes();
	void setZonasComunes(vector<ZonaComun*> zonasComunes_);
	void agregarResidente(Residente* residente);
	void agregarZonaComun(ZonaComun* zona);
	Residente* buscarResidentePorCedula(string cedula);
};

#endif

  