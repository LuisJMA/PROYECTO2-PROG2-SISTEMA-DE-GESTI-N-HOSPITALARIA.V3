#include "Citas.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

Cita::Cita() : id(-1), idPaciente(-1), idDoctor(-1), atendida(false), 
               idConsulta(-1), eliminado(false) {
    strcpy(fecha, "");
    strcpy(hora, "");
    strcpy(motivo, "");
    strcpy(estado, "Pendiente");
    strcpy(observaciones, "");
    fechaCreacion = time(nullptr);
}

Cita::Cita(int id, int idPaciente, int idDoctor, const char* fecha, const char* hora)
    : id(id), idPaciente(idPaciente), idDoctor(idDoctor), atendida(false), 
      idConsulta(-1), eliminado(false) {
    
    setFecha(fecha);
    setHora(hora);
    strcpy(motivo, "");
    strcpy(estado, "Agendada");
    strcpy(observaciones, "");
    fechaCreacion = time(nullptr);
}

// Getters
int Cita::getId() const { return id; }
int Cita::getIdPaciente() const { return idPaciente; }
int Cita::getIdDoctor() const { return idDoctor; }
const char* Cita::getFecha() const { return fecha; }
const char* Cita::getHora() const { return hora; }
const char* Cita::getMotivo() const { return motivo; }
const char* Cita::getEstado() const { return estado; }
const char* Cita::getObservaciones() const { return observaciones; }
bool Cita::getAtendida() const { return atendida; }
int Cita::getIdConsulta() const { return idConsulta; }
time_t Cita::getFechaCreacion() const { return fechaCreacion; }
bool Cita::getEliminado() const { return eliminado; }

// Setters
void Cita::setIdPaciente(int id) {
    if (id > 0) this->idPaciente = id;
}

void Cita::setIdDoctor(int id) {
    if (id > 0) this->idDoctor = id;
}

void Cita::setFecha(const char* fecha) {
    if (Validaciones::validarFecha(fecha)) {
        strncpy(this->fecha, fecha, 10);
        this->fecha[10] = '\0';
    }
}

void Cita::setHora(const char* hora) {
    if (Validaciones::validarHora(hora)) {
        strncpy(this->hora, hora, 5);
        this->hora[5] = '\0';
    }
}

void Cita::setMotivo(const char* motivo) {
    strncpy(this->motivo, motivo, 149);
    this->motivo[149] = '\0';
}

void Cita::setEstado(const char* estado) {
    strncpy(this->estado, estado, 19);
    this->estado[19] = '\0';
}

void Cita::setObservaciones(const char* observaciones) {
    strncpy(this->observaciones, observaciones, 199);
    this->observaciones[199] = '\0';
}

void Cita::setAtendida(bool atendida) {
    this->atendida = atendida;
}

void Cita::setIdConsulta(int id) {
    this->idConsulta = id;
}

// Métodos
void Cita::marcarAtendida(int idConsulta) {
    strcpy(estado, "Atendida");
    atendida = true;
    this->idConsulta = idConsulta;
}

void Cita::cancelar() {
    strcpy(estado, "Cancelada");
    atendida = false;
}

void Cita::reagendar(const char* nuevaFecha, const char* nuevaHora) {
    if (Validaciones::validarFecha(nuevaFecha) && Validaciones::validarHora(nuevaHora)) {
        strcpy(fecha, nuevaFecha);
        strcpy(hora, nuevaHora);
        strcpy(estado, "Reagendada");
    }
}

void Cita::marcarEliminado() {
    eliminado = true;
}

void Cita::mostrarInfo() const {
    cout << "\n INFORMACION DE CITA" << endl;
    cout << "====================" << endl;
    cout << "ID: " << id << endl;
    cout << "Paciente ID: " << idPaciente << endl;
    cout << "Doctor ID: " << idDoctor << endl;
    cout << "Fecha: " << fecha << endl;
    cout << "Hora: " << hora << endl;
    cout << "Motivo: " << motivo << endl;
    cout << "Estado: " << estado << endl;
    cout << "Observaciones: " << observaciones << endl;
    cout << "Atendida: " << (atendida ? "Si" : "No") << endl;
    if (idConsulta != -1) {
        cout << "Consulta ID: " << idConsulta << endl;
    }
    
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localtime(&fechaCreacion));
    cout << "Fecha creacion: " << buffer << endl;
}

size_t Cita::obtenerTamano() {
    return sizeof(Cita);
}
