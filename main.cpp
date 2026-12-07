#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
#include <limits> // Para limpiar el bufer de entrada en pausar()

#include "Conjunto.h"
#include "Arrendatario.h"
#include "ZonaComun.h"
#include "Pago.h"
#include "IPagable.h"
#include "Parqueadero.h"
#include "Propietario.h"
#include "Residente.h"

using namespace std;

// Funciones auxiliares de interfaz en consola
void titulo(string texto) {
    cout << "\n==========================================" << endl;
    cout << "  " << texto << endl;
    cout << "==========================================" << endl;
}

void pausar() {
    cout << "\n------------------------------------------" << endl;
    cout << "Presione ENTER para volver al menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int main() {
    // =========================================================================
    // 1. INSTANCIACION DE DATOS INICIALES (Datos quemados para agilizar demo)
    // =========================================================================
    Conjunto c1("Alcala", "10617");

    // Vector auxiliar para liberar memoria de parqueaderos al salir
    vector<Parqueadero*> parqueaderos;

    // AGREGACION: Conjunto almacena punteros a ZonaComun. Si c1 se destruye,
    // las zonas comunes siguen existiendo de forma independiente.
    ZonaComun* salon = new ZonaComun("Salon Social", 69, 80000);
    ZonaComun* piscina = new ZonaComun("Piscina", 67, 500000);
    ZonaComun* asados = new ZonaComun("Zona de Asados", 30, 120000);
    c1.agregarZonaComun(salon);
    c1.agregarZonaComun(piscina);
    c1.agregarZonaComun(asados);

    // HERENCIA Y CLASE ABSTRACTA: Residente no se instancia directamente;
    // creamos objetos de sus clases hijas (Propietario y Arrendatario).
    Propietario* pro1 = new Propietario("12345", "Camilo Melo", 21, "32938", 115, 94.5);
    Propietario* pro2 = new Propietario("54321", "Laura Avila", 18, "676767", 167, 67.8);
    Arrendatario* arr1 = new Arrendatario("52659", "Daniel Lopez", 19, "948343", 900000, "2026-06-07");

    // AGREGACION: Conjunto guarda punteros a Residente* (Polimorfismo de inclusion)
    c1.agregarResidente(pro1);
    c1.agregarResidente(pro2);
    c1.agregarResidente(arr1);

    // ASOCIACION 1 A 1 BIDIRECCIONAL: Parqueadero <-> Propietario
    // Al hacer setParqueadero, internamente se vincula tambien el propietario al parqueadero.
    Parqueadero* par1 = new Parqueadero(1, true);
    parqueaderos.push_back(par1);
    pro1->setParqueadero(par1);

    // ASOCIACION REFLEXIVA (1 a muchos): Representacion en asamblea
    // pro1 (representante) asume el poder de pro2 (representado).
    pro1->agregarRepresentado(pro2);

    // ASOCIACION MUCHOS A MUCHOS: Residente <-> ZonaComun
    // Al reservar, el registro se guarda en ambos lados de la relacion.
    pro1->reservarZonaComun(salon);
    arr1->reservarZonaComun(salon, "Cumpleanos"); // Uso de metodo sobrecargado
    pro2->reservarZonaComun(piscina);

    // COMPOSICION: Propietario contiene un vector<Pago> por valor (no punteros).
    // Si el propietario desaparece, su historial de pagos se destruye con el.
    double cuota = pro1->calcularPagoMensual();
    pro1->registrarPago(Pago("2026-07-08", cuota, "Julio"));
    pro1->registrarPago(Pago("2026-08-01", cuota, "Agosto"));

    // =========================================================================
    // 2. MENU INTERACTIVO DE SUSTENTACION
    // =========================================================================
    int opcion = 0;
    do {
        titulo("SISTEMA DE GESTION - CONJUNTO " + c1.getNombre() + " (NIT: " + c1.getNit() + ")");
        cout << "1. Gestion de Parqueaderos (Relacion 1 a 1)" << endl;
        cout << "2. Representacion en Asamblea (Relacion Reflexiva)" << endl;
        cout << "3. Reservas y Zonas Comunes (Relacion Muchos a Muchos)" << endl;
        cout << "4. Pagos y Deudas de Propietario (Composicion)" << endl;
        cout << "5. Demostracion de Polimorfismos (Secciones separadas)" << endl;
        cout << "6. Buscar Residente por Cedula" << endl;
        cout << "7. Registrar por teclado (Propietario / Arrendatario / Zona Comun)" << endl;
        cout << "8. Operaciones en vivo (Reservar zona o Registrar pago a residente)" << endl;
        cout << "9. Pruebas de Excepciones" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }

        switch (opcion) {
            case 1: {
                // DEMOSTRACION RELACION 1 A 1: Navegacion en ambos sentidos
                titulo("1. PARQUEADEROS (RELACION 1 A 1)");
                cout << "Desde Propietario (" << pro1->getNombre() << "):" << endl;
                cout << " - Numero parqueadero: " << pro1->mostrarNumeroParqueadero() << endl;
                cout << " - Es cubierto: " << (pro1->esParqueaderoCubierto() ? "Si" : "No") << endl;
                cout << " - " << pro2->getNombre() << " -> parqueadero No. " << pro2->mostrarNumeroParqueadero() << " (0 = no tiene)" << endl;

                cout << "\nDesde Parqueadero (No. " << par1->getNumero() << "):" << endl;
                cout << " - Dueno: " << par1->mostrarNombrePropietario() << endl;
                cout << " - Apartamento del dueno: " << par1->mostrarNumeroApartamentoPropietario() << endl;
                pausar();
                break;
            }
            case 2: {
                // DEMOSTRACION RELACION REFLEXIVA (Propietario <-> Propietario)
                titulo("2. REPRESENTACION EN ASAMBLEA");
                vector<string> nombres = pro1->mostrarNombresRepresentados();
                for (size_t i = 0; i < nombres.size(); i++) {
                    cout << " - " << pro1->getNombre() << " representa a: " << nombres[i] << endl;
                }
                if (pro2->getRepresentante() != nullptr) {
                    cout << " - El representante de " << pro2->getNombre() << " es: "
                         << pro2->getRepresentante()->getNombre() << endl;
                }
                pausar();
                break;
            }
            case 3: {
                // DEMOSTRACION MUCHOS A MUCHOS Y RECORRIDOS DE COLECCIONES
                titulo("3. RESERVAS Y ZONAS COMUNES (MUCHOS A MUCHOS)");
                vector<string> zonas = arr1->mostrarNombresZonasReservadas();
                cout << "Zonas reservadas por " << arr1->getNombre() << ":" << endl;
                for (size_t i = 0; i < zonas.size(); i++) {
                    cout << " - " << zonas[i] << endl;
                }

                // contarPropietarios() usa dynamic_cast<Propietario*> para filtrar tipos
                cout << "\nEstadisticas del Salon Social:" << endl;
                cout << " - Total residentes que reservaron: " << salon->getResidentes().size() << endl;
                cout << " - Cantidad de propietarios: " << salon->contarPropietarios() << endl;
                cout << " - Promedio de edad: " << salon->calcularPromedioEdadResidentes() << " anos" << endl;
                pausar();
                break;
            }
            case 4: {
                // DEMOSTRACION DE COMPOSICION (Propietario -> vector<Pago>)
                titulo("4. PAGOS Y DEUDA (COMPOSICION)");
                cout << "Propietario: " << pro1->getNombre() << " (Apto " << pro1->getNumeroApartamento() << ")" << endl;
                cout << " - Cuota mensual calculada (Area * 4000): $" << pro1->calcularPagoMensual() << endl;
                cout << " - Total pagado a la fecha: $" << pro1->calcularTotalPagado() << endl;
                cout << " - Deuda acumulada (a 4 meses): $" << pro1->calcularDeuda(4) << endl;
                pausar();
                break;
            }
            case 5: {
                // DEMOSTRACION DE LOS 4 TIPOS DE POLIMORFISMO + INTERFAZ (Rúbrica)
                titulo("5. TIPOS DE POLIMORFISMO");

                // [A] SOBRECARGA: Mismo nombre de metodo, distinta firma (parametros)
                cout << "\n[A] POLIMORFISMO DE SOBRECARGA (reservarZonaComun con 1 y 2 parametros):" << endl;
                pro2->reservarZonaComun(asados);
                pro1->reservarZonaComun(asados, "Reunion familiar");

                // [B] SOBREESCRITURA (override): Las clases hijas redefinen mostrarInformacion()
                cout << "\n[B] POLIMORFISMO DE SOBREESCRITURA (mostrarInformacion):" << endl;
                pro1->mostrarInformacion();
                arr1->mostrarInformacion();

                // [C] INCLUSION Y CLASE ABSTRACTA: Vector de clase base Residente*
                // ejecuta el metodo virtual puro calcularPagoMensual() de cada hijo
                cout << "\n[C] POLIMORFISMO DE INCLUSION Y CLASE ABSTRACTA (Vector de Residente*):" << endl;
                vector<Residente*> todos = c1.getResidentes();
                for (size_t i = 0; i < todos.size(); i++) {
                    cout << " - " << todos[i]->getNombre() << " paga: $" << todos[i]->calcularPagoMensual() << endl;
                }

                // [D] HERENCIA POR CONTRATO (INTERFAZ): Punteros de tipo IPagable*
                cout << "\n[D] HERENCIA POR CONTRATO / INTERFAZ (Puntero IPagable*):" << endl;
                IPagable* pagable1 = pro1;
                IPagable* pagable2 = arr1;
                cout << " - Cobro via interfaz IPagable (Propietario): $" << pagable1->calcularPagoMensual() << endl;
                cout << " - Cobro via interfaz IPagable (Arrendatario): $" << pagable2->calcularPagoMensual() << endl;
                pausar();
                break;
            }
            case 6: {
                // BUSQUEDA EN VECTOR DE OBJETOS CON VALIDACION NULLPTR
                titulo("6. BUSQUEDA POR CEDULA");
                string cedulaBuscar;
                cout << "Ingrese la cedula a buscar (ej. 52659 o 99999): ";
                cin >> cedulaBuscar;

                Residente* encontrado = c1.buscarResidentePorCedula(cedulaBuscar);
                if (encontrado != nullptr) {
                    cout << "\nResidente encontrado:" << endl;
                    encontrado->mostrarInformacion();
                    // Si es propietario, mostramos tambien su resumen de parqueadero y pagos
                    Propietario* propEncontrado = dynamic_cast<Propietario*>(encontrado);
                    if (propEncontrado != nullptr) {
                        cout << "   Parqueadero asignado: #" << propEncontrado->mostrarNumeroParqueadero()
                             << " | Total pagado: $" << propEncontrado->calcularTotalPagado() << endl;
                    }
                } else {
                    cout << "\nCedula '" << cedulaBuscar << "' no encontrada en el conjunto." << endl;
                }
                pausar();
                break;
            }
            case 7: {
                // REGISTRO POR TECLADO (Cumple Universo del Discurso: registrar propietarios,
                // arrendatarios y zonas comunes desde administracion)
                titulo("7. REGISTRAR ENTIDAD POR TECLADO");
                int tipo;
                cout << "Que desea registrar en el conjunto?" << endl;
                cout << "1. Nuevo Propietario (con opcion de parqueadero)" << endl;
                cout << "2. Nuevo Arrendatario" << endl;
                cout << "3. Nueva Zona Comun" << endl;
                cout << "Seleccione: ";
                cin >> tipo;

                if (tipo == 1 || tipo == 2) {
                    string ced, nom, tel;
                    int edad;
                    cout << "Cedula: "; cin >> ced;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Nombre completo: "; getline(cin, nom);
                    cout << "Edad: "; cin >> edad;
                    cout << "Telefono: "; cin >> tel;

                    if (tipo == 1) {
                        int apto;
                        double area;
                        char tieneParq;
                        cout << "Numero de apartamento: "; cin >> apto;
                        cout << "Area (m2): "; cin >> area;

                        Propietario* nuevoPro = new Propietario(ced, nom, edad, tel, apto, area);
                        c1.agregarResidente(nuevoPro);

                        cout << "Desea asignarle parqueadero ahora? (s/n): ";
                        cin >> tieneParq;
                        if (tieneParq == 's' || tieneParq == 'S') {
                            int numParq, cubiertoOpt;
                            cout << "Numero de parqueadero: "; cin >> numParq;
                            cout << "Es cubierto? (1 = Si, 0 = No): "; cin >> cubiertoOpt;
                            Parqueadero* nuevoParq = new Parqueadero(numParq, cubiertoOpt == 1);
                            parqueaderos.push_back(nuevoParq);
                            nuevoPro->setParqueadero(nuevoParq);
                            cout << " -> Parqueadero #" << nuevoParq->getNumero()
                                 << " asignado a " << nuevoParq->mostrarNombrePropietario() << endl;
                        }
                        cout << "\nPropietario registrado. Cuota mensual: $" << nuevoPro->calcularPagoMensual() << endl;
                    } else {
                        double canon;
                        string fecha;
                        cout << "Canon mensual: "; cin >> canon;
                        cout << "Fecha inicio contrato (YYYY-MM-DD): "; cin >> fecha;

                        Arrendatario* nuevoArr = new Arrendatario(ced, nom, edad, tel, canon, fecha);
                        c1.agregarResidente(nuevoArr);
                        cout << "\nArrendatario registrado. Pago mensual (+5%): $" << nuevoArr->calcularPagoMensual() << endl;
                    }
                } else if (tipo == 3) {
                    string nomZona;
                    int aforo;
                    double costo;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Nombre de la zona comun: "; getline(cin, nomZona);
                    cout << "Aforo maximo: "; cin >> aforo;
                    cout << "Costo de reserva: "; cin >> costo;

                    ZonaComun* nuevaZona = new ZonaComun(nomZona, aforo, costo);
                    c1.agregarZonaComun(nuevaZona);
                    cout << "\nZona comun '" << nuevaZona->getNombre() << "' agregada al conjunto." << endl;
                } else {
                    cout << "Opcion no valida." << endl;
                }
                pausar();
                break;
            }
            case 8: {
                // OPERACIONES EN VIVO SOBRE RESIDENTES EXISTENTES O RECIEN CREADOS
                titulo("8. OPERACIONES EN VIVO SOBRE RESIDENTE");
                string ced;
                cout << "Ingrese la cedula del residente: ";
                cin >> ced;

                Residente* res = c1.buscarResidentePorCedula(ced);
                if (res == nullptr) {
                    cout << "No existe un residente con esa cedula." << endl;
                    pausar();
                    break;
                }

                cout << "Residente seleccionado: " << res->getNombre() << endl;
                cout << "1. Reservar una Zona Comun" << endl;
                cout << "2. Registrar un Pago de Administracion (Solo Propietarios)" << endl;
                cout << "Seleccione: ";
                int acc;
                cin >> acc;

                if (acc == 1) {
                    vector<ZonaComun*> listaZonas = c1.getZonasComunes();
                    cout << "\nZonas disponibles:" << endl;
                    for (size_t i = 0; i < listaZonas.size(); i++) {
                        cout << (i + 1) << ". " << listaZonas[i]->getNombre()
                             << " (Costo: $" << listaZonas[i]->getCostoReserva() << ")" << endl;
                    }
                    cout << "Seleccione el numero de zona: ";
                    size_t idx;
                    cin >> idx;
                    if (idx >= 1 && idx <= listaZonas.size()) {
                        res->reservarZonaComun(listaZonas[idx - 1]);
                        cout << "Reserva realizada exitosamente para " << res->getNombre() << "." << endl;
                    } else {
                        cout << "Seleccion invalida." << endl;
                    }
                } else if (acc == 2) {
                    Propietario* prop = dynamic_cast<Propietario*>(res);
                    if (prop == nullptr) {
                        cout << "Este residente es Arrendatario; el historial de abonos aplica solo a Propietarios." << endl;
                    } else {
                        string fecha, mes;
                        double valor;
                        cout << "Cuota mensual sugerida: $" << prop->calcularPagoMensual() << endl;
                        cout << "Fecha del pago (YYYY-MM-DD): "; cin >> fecha;
                        cout << "Mes que cubre: "; cin >> mes;
                        cout << "Valor pagado: "; cin >> valor;

                        prop->registrarPago(Pago(fecha, valor, mes));
                        cout << "Pago registrado. Total abonado ahora: $" << prop->calcularTotalPagado() << endl;
                    }
                }
                pausar();
                break;
            }
            case 9: {
                // MANEJO DE EXCEPCIONES (try - catch con invalid_argument y logic_error)
                titulo("9. PRUEBAS DE EXCEPCIONES");
                try {
                    cout << "1) Intentando asignar aforo maximo = 0 en Salon Social..." << endl;
                    salon->setAforoMaximo(0); // Lanza invalid_argument
                } catch (const exception& e) {
                    cout << "   -> Excepcion capturada: " << e.what() << endl;
                }

                try {
                    cout << "2) Intentando asignar costo de reserva negativo (-5000)..." << endl;
                    salon->setCostoReserva(-5000); // Lanza invalid_argument
                } catch (const exception& e) {
                    cout << "   -> Excepcion capturada: " << e.what() << endl;
                }

                try {
                    cout << "3) Intentando calcular promedio de edad en zona sin residentes..." << endl;
                    ZonaComun* vacia = new ZonaComun("Gimnasio", 15, 20000);
                    c1.agregarZonaComun(vacia);
                    vacia->calcularPromedioEdadResidentes(); // Lanza logic_error
                } catch (const exception& e) {
                    cout << "   -> Excepcion capturada: " << e.what() << endl;
                }
                pausar();
                break;
            }
            case 0:
                cout << "\nSaliendo del sistema..." << endl;
                break;
            default:
                cout << "\nOpcion invalida. Intente de nuevo." << endl;
                pausar();
        }
    } while (opcion != 0);

    // Liberacion de memoria dinamica
    for (size_t i = 0; i < parqueaderos.size(); i++) {
        delete parqueaderos[i];
    }
    return 0;
}