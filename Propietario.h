#ifndef PROPIETARIO_H
#define PROPIETARIO_H

#include <string>
#include <vector>
#include "Residente.h"
#include "Pago.h"
using namespace std;

//forward declaration 
class Parqueadero;

class Propietario : public Residente {
private:
	int numeroApartamento;
	double areaM2;
	Parqueadero* parqueadero;           
	vector<Pago> historialPagos;        
	Propietario* representante;         
	vector<Propietario*> representados; 
	
public:
	Propietario(string cedula, string nombre, int edad, string telefono, 
				int numeroApartamento, double areaM2);
	
	int getNumeroApartamento();
	void setNumeroApartamento(int numeroApartamento);
	
	double getAreaM2();
	void setAreaM2(double areaM2);
	
	Parqueadero* getParqueadero();
	void setParqueadero(Parqueadero* parqueadero);
	
	vector<Pago> getHistorialPagos();
	void setHistorialPagos(vector<Pago> historialPagos);
	
	Propietario* getRepresentante();
	void setRepresentante(Propietario* representante);
	
	vector<Propietario*> getRepresentados();
	void setRepresentados(vector<Propietario*> representados);
	
	double calcularPagoMensual() override;
	int mostrarNumeroParqueadero();
	bool esParqueaderoCubierto();
	void registrarPago(Pago pago);
	double calcularTotalPagado();
	double calcularDeuda(int mesesTranscurridos);
	void agregarRepresentado(Propietario* p);
	vector<string> mostrarNombresRepresentados();
};

#endif