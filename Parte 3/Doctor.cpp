#include "Doctor.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

Doctor::Doctor() : id(-1), aniosExperiencia(0), costoConsulta(0.0f), 
                   disponible(true), cantidadPacientes(0), cantidadCitas(0), 
                   eliminado(false) {
    strcpy(nombre, "");
    strcpy(apellido, "");
    strcpy(cedulaProfesional, "");
    strcpy(especialidad, "");
    strcpy(horario, "");
    strcpy(telefono, "");
    strcpy(email, "");
    fechaRegistro = time(nullptr);
}

Doctor::Doctor(int id, const char* nombre, const char* apellido, 
               const char* cedulaProfesional, const char* especialidad)
    : id(id), aniosExperiencia(0), costoConsulta(0.0f), 
      disponible(true), cantidadPacientes(0), cantidadCitas(0), 
      eliminado(false) {
    
    setNombre(nombre);
    setApellido(apellido);
    setCedulaProfesional(cedulaProfesional);
    setEspecialidad(especialidad);
    
    strcpy(horario, "");
    strcpy(telefono, "");
    strcpy(email, "");
    fechaRegistro = time(nullptr);
}

// Getters
int Doctor::getId() const { return id; }
const char* Doctor::getNombre() const { return nombre; }
const char* Doctor::getApellido() const { return apellido; }
const char* Doctor::getCedulaProfesional() const { return cedulaProfesional; }
const char* Doctor::getEspecialidad() const { return especialidad; }
int Doctor::getAniosExperiencia() const { return aniosExperiencia; }
float Doctor::getCostoConsulta() const { return costoConsulta; }
const char* Doctor::getHorario() const { return horario; }
const char* Doctor::getTelefono() const { return telefono; }
const char* Doctor::getEmail() const { return email; }
bool Doctor::getDisponible() const { return disponible; }
int Doctor::getCantidadPacientes() const { return cantidadPacientes; }
int Doctor::getCantidadCitas() const { return cantidadCitas; }
time_t Doctor::getFechaRegistro() const { return fechaRegistro; }
bool Doctor::getEliminado() const { return eliminado; }

// Setters
void Doctor::setNombre(const char* nombre) {
    if (Validaciones::validarTexto(nombre, 1, 49)) {
        strncpy(this->nombre, nombre, 49);
        this->nombre[49] = '\0';
    }
}

void Doctor::setApellido(const char* apellido) {
    if (Validaciones::validarTexto(apellido, 1, 49)) {
        strncpy(this->apellido, apellido, 49);
        this->apellido[49] = '\0';
    }
}

void Doctor::setCedulaProfesional(const char* cedula) {
    if (Validaciones::validarCedula(cedula)) {
        strncpy(this->cedulaProfesional, cedula, 19);
        this->cedulaProfesional[19] = '\0';
    }
}

void Doctor::setEspecialidad(const char* especialidad) {
    if (Validaciones::validarTexto(especialidad, 1, 49)) {
        strncpy(this->especialidad, especialidad, 49);
        this->especialidad[49] = '\0';
    }
}

void Doctor::setAniosExperiencia(int anios) {
    if (Validaciones::validarRango(anios, 0, 60)) {
        this->aniosExperiencia = anios;
    }
}

void Doctor::setCostoConsulta(float costo) {
    if (Validaciones::validarFloat(costo, 0.0f, 10000.0f)) {
        this->costoConsulta = costo;
    }
}

void Doctor::setHorario(const char* horario) {
    strncpy(this->horario, horario, 49);
    this->horario[49] = '\0';
}

void Doctor::setTelefono(const char* telefono) {
    if (Validaciones::validarTelefono(telefono)) {
        strncpy(this->telefono, telefono, 14);
        this->telefono[14] = '\0';
    }
}

void Doctor::setEmail(const char* email) {
    if (Validaciones::validarEmail(email)) {
        strncpy(this->email, email, 49);
        this->email[49] = '\0';
    }
}

void Doctor::setDisponible(bool disponible) {
    this->disponible = disponible;
}

// Métodos
void Doctor::incrementarPacientes() { cantidadPacientes++; }
void Doctor::incrementarCitas() { cantidadCitas++; }
void Doctor::marcarEliminado() { eliminado = true; }

void Doctor::mostrarInfo() const {
    cout << "\n INFORMACION DEL DOCTOR" << endl;
    cout << "=========================" << endl;
    cout << "ID: " << id << endl;
    cout << "Nombre: Dr. " << nombre << " " << apellido << endl;
    cout << "Cedula profesional: " << cedulaProfesional << endl;
    cout << "Especialidad: " << especialidad << endl;
    cout << "Anios experiencia: " << aniosExperiencia << endl;
    cout << "Costo consulta: $" << fixed << setprecision(2) << costoConsulta << endl;
    cout << "Horario: " << horario << endl;
    cout << "Teléfono: " << telefono << endl;
    cout << "Email: " << email << endl;
    cout << "Disponible: " << (disponible ? "Si" : "No") << endl;
    cout << "Pacientes: " << cantidadPacientes << " | Citas: " << cantidadCitas << endl;
    
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localtime(&fechaRegistro));
    cout << "Fecha de registro: " << buffer << endl;
}

void Doctor::mostrarResumen() const {
    cout << "ID: " << id << " | Dr. " << nombre << " " << apellido 
         << " | " << especialidad << " | Exp: " << aniosExperiencia 
         << " años | $" << fixed << setprecision(2) << costoConsulta << endl;
}

size_t Doctor::obtenerTamano() {
    return sizeof(Doctor);
}
