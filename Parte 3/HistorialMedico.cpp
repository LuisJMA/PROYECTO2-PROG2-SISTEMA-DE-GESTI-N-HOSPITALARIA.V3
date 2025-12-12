#include "HistorialMedico.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

HistorialMedico::HistorialMedico() : id(-1), idPaciente(-1), idDoctor(-1), 
                                     costo(0.0f), siguienteId(-1), eliminado(false) {
    strcpy(fecha, "");
    strcpy(hora, "");
    strcpy(diagnostico, "");
    strcpy(tratamiento, "");
    strcpy(medicamentos, "");
    fechaRegistro = time(nullptr);
}

HistorialMedico::HistorialMedico(int id, int idPaciente, int idDoctor, 
                                 const char* fecha, const char* hora)
    : id(id), idPaciente(idPaciente), idDoctor(idDoctor), 
      costo(0.0f), siguienteId(-1), eliminado(false) {
    
    setFecha(fecha);
    setHora(hora);
    strcpy(diagnostico, "");
    strcpy(tratamiento, "");
    strcpy(medicamentos, "");
    fechaRegistro = time(nullptr);
}

// Getters
int HistorialMedico::getId() const { return id; }
int HistorialMedico::getIdPaciente() const { return idPaciente; }
int HistorialMedico::getIdDoctor() const { return idDoctor; }
const char* HistorialMedico::getFecha() const { return fecha; }
const char* HistorialMedico::getHora() const { return hora; }
const char* HistorialMedico::getDiagnostico() const { return diagnostico; }
const char* HistorialMedico::getTratamiento() const { return tratamiento; }
const char* HistorialMedico::getMedicamentos() const { return medicamentos; }
float HistorialMedico::getCosto() const { return costo; }
int HistorialMedico::getSiguienteId() const { return siguienteId; }
time_t HistorialMedico::getFechaRegistro() const { return fechaRegistro; }
bool HistorialMedico::getEliminado() const { return eliminado; }

// Setters
void HistorialMedico::setIdPaciente(int id) {
    if (id > 0) this->idPaciente = id;
}

void HistorialMedico::setIdDoctor(int id) {
    if (id > 0) this->idDoctor = id;
}

void HistorialMedico::setFecha(const char* fecha) {
    if (Validaciones::validarFecha(fecha)) {
        strncpy(this->fecha, fecha, 10);
        this->fecha[10] = '\0';
    }
}

void HistorialMedico::setHora(const char* hora) {
    if (Validaciones::validarHora(hora)) {
        strncpy(this->hora, hora, 5);
        this->hora[5] = '\0';
    }
}

void HistorialMedico::setDiagnostico(const char* diagnostico) {
    strncpy(this->diagnostico, diagnostico, 199);
    this->diagnostico[199] = '\0';
}

void HistorialMedico::setTratamiento(const char* tratamiento) {
    strncpy(this->tratamiento, tratamiento, 199);
    this->tratamiento[199] = '\0';
}

void HistorialMedico::setMedicamentos(const char* medicamentos) {
    strncpy(this->medicamentos, medicamentos, 149);
    this->medicamentos[149] = '\0';
}

void HistorialMedico::setCosto(float costo) {
    if (costo >= 0.0f) this->costo = costo;
}

void HistorialMedico::setSiguienteId(int id) {
    this->siguienteId = id;
}

// Métodos
void HistorialMedico::marcarEliminado() {
    eliminado = true;
}

void HistorialMedico::mostrarInfo() const {
    cout << "\n CONSULTA MEDICA" << endl;
    cout << "=================" << endl;
    cout << "ID: " << id << endl;
    cout << "Paciente ID: " << idPaciente << endl;
    cout << "Doctor ID: " << idDoctor << endl;
    cout << "Fecha: " << fecha << " | Hora: " << hora << endl;
    cout << "Diagnostico: " << diagnostico << endl;
    cout << "Tratamiento: " << tratamiento << endl;
    cout << "Medicamentos: " << medicamentos << endl;
    cout << "Costo: $" << fixed << setprecision(2) << costo << endl;
    
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localtime(&fechaRegistro));
    cout << "Fecha registro: " << buffer << endl;
}

size_t HistorialMedico::obtenerTamano() {
    return sizeof(HistorialMedico);
}
