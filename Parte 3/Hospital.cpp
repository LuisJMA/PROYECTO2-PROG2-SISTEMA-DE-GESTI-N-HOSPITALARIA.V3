#include "Hospital.h"
#include <iostream>

using namespace std;

Hospital::Hospital() {
    strcpy(nombre, "Hospital Central");
    strcpy(direccion, "Av. Principal #123");
    strcpy(telefono, "555-1234");
    siguienteIDPaciente = 1;
    siguienteIDDoctor = 1;
    siguienteIDCita = 1;
    siguienteIDConsulta = 1;
    totalPacientes = 0;
    totalDoctores = 0;
    totalCitas = 0;
    totalConsultas = 0;
}

Hospital::Hospital(const char* nombre, const char* direccion, const char* telefono) {
    setNombre(nombre);
    setDireccion(direccion);
    setTelefono(telefono);
    siguienteIDPaciente = 1;
    siguienteIDDoctor = 1;
    siguienteIDCita = 1;
    siguienteIDConsulta = 1;
    totalPacientes = 0;
    totalDoctores = 0;
    totalCitas = 0;
    totalConsultas = 0;
}

// Getters
const char* Hospital::getNombre() const { return nombre; }
const char* Hospital::getDireccion() const { return direccion; }
const char* Hospital::getTelefono() const { return telefono; }
int Hospital::getSiguienteIDPaciente() const { return siguienteIDPaciente; }
int Hospital::getSiguienteIDDoctor() const { return siguienteIDDoctor; }
int Hospital::getSiguienteIDCita() const { return siguienteIDCita; }
int Hospital::getSiguienteIDConsulta() const { return siguienteIDConsulta; }
int Hospital::getTotalPacientes() const { return totalPacientes; }
int Hospital::getTotalDoctores() const { return totalDoctores; }
int Hospital::getTotalCitas() const { return totalCitas; }
int Hospital::getTotalConsultas() const { return totalConsultas; }

// Setters
void Hospital::setNombre(const char* nombre) {
    strncpy(this->nombre, nombre, 99);
    this->nombre[99] = '\0';
}

void Hospital::setDireccion(const char* direccion) {
    strncpy(this->direccion, direccion, 149);
    this->direccion[149] = '\0';
}

void Hospital::setTelefono(const char* telefono) {
    strncpy(this->telefono, telefono, 14);
    this->telefono[14] = '\0';
}

// Generadores de ID
int Hospital::generarIDPaciente() { return siguienteIDPaciente++; }
int Hospital::generarIDDoctor() { return siguienteIDDoctor++; }
int Hospital::generarIDCita() { return siguienteIDCita++; }
int Hospital::generarIDConsulta() { return siguienteIDConsulta++; }

// Incrementadores
void Hospital::incrementarPacientes() { totalPacientes++; }
void Hospital::incrementarDoctores() { totalDoctores++; }
void Hospital::incrementarCitas() { totalCitas++; }
void Hospital::incrementarConsultas() { totalConsultas++; }

void Hospital::mostrarInfo() const {
    cout << "\n HOSPITAL: " << nombre << endl;
    cout << " Direccion: " << direccion << endl;
    cout << " Teléfono: " << telefono << endl;
}

void Hospital::mostrarEstadisticas() const {
    cout << "\n ESTADISTICAS DEL SISTEMA" << endl;
    cout << "==========================" << endl;
    cout << " Pacientes registrados: " << totalPacientes << endl;
    cout << " Doctores registrados: " << totalDoctores << endl;
    cout << " Citas agendadas: " << totalCitas << endl;
    cout << " Consultas realizadas: " << totalConsultas << endl;
}

size_t Hospital::obtenerTamano() {
    return sizeof(Hospital);
}
