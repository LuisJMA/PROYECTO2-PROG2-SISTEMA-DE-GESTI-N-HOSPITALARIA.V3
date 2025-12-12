#include "Paciente.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

Paciente::Paciente() : 
	id(-1), edad(0), sexo(' '), activo(true), 
    cantidadCitas(0), cantidadConsultas(0), eliminado(false) {
    strcpy(nombre, "");
    strcpy(apellido, "");
    strcpy(cedula, "");
    strcpy(tipoSangre, "");
    strcpy(telefono, "");
    strcpy(direccion, "");
    strcpy(email, "");
    strcpy(alergias, "");
    strcpy(observaciones, "");
    fechaRegistro = time(nullptr);
}

Paciente::Paciente(int id, const char* nombre, const char* apellido, const char* cedula)
    : id(id), edad(0), sexo(' '), activo(true), 
      cantidadCitas(0), cantidadConsultas(0), eliminado(false) {
    
    setNombre(nombre);
    setApellido(apellido);
    setCedula(cedula);
    
    strcpy(tipoSangre, "");
    strcpy(telefono, "");
    strcpy(direccion, "");
    strcpy(email, "");
    strcpy(alergias, "");
    strcpy(observaciones, "");
    fechaRegistro = time(nullptr);
}

// Getters
int Paciente::getId() const { return id; }
const char* Paciente::getNombre() const { return nombre; }
const char* Paciente::getApellido() const { return apellido; }
const char* Paciente::getCedula() const { return cedula; }
int Paciente::getEdad() const { return edad; }
char Paciente::getSexo() const { return sexo; }
const char* Paciente::getTipoSangre() const { return tipoSangre; }
const char* Paciente::getTelefono() const { return telefono; }
const char* Paciente::getDireccion() const { return direccion; }
const char* Paciente::getEmail() const { return email; }
const char* Paciente::getAlergias() const { return alergias; }
const char* Paciente::getObservaciones() const { return observaciones; }
bool Paciente::getActivo() const { return activo; }
int Paciente::getCantidadCitas() const { return cantidadCitas; }
int Paciente::getCantidadConsultas() const { return cantidadConsultas; }
time_t Paciente::getFechaRegistro() const { return fechaRegistro; }
bool Paciente::getEliminado() const { return eliminado; }

// Setters
void Paciente::setNombre(const char* nombre) {
    if (Validaciones::validarTexto(nombre, 1, 49)) {
        strncpy(this->nombre, nombre, 49);
        this->nombre[49] = '\0';
    }
}

void Paciente::setApellido(const char* apellido) {
    if (Validaciones::validarTexto(apellido, 1, 49)) {
        strncpy(this->apellido, apellido, 49);
        this->apellido[49] = '\0';
    }
}

void Paciente::setCedula(const char* cedula) {
    if (Validaciones::validarCedula(cedula)) {
        strncpy(this->cedula, cedula, 19);
        this->cedula[19] = '\0';
    }
}

void Paciente::setEdad(int edad) {
    if (Validaciones::validarRango(edad, 0, 120)) {
        this->edad = edad;
    }
}

void Paciente::setSexo(char sexo) {
    if (sexo == 'M' || sexo == 'F' || sexo == 'm' || sexo == 'f') {
        this->sexo = toupper(sexo);
    }
}

void Paciente::setTipoSangre(const char* tipoSangre) {
    strncpy(this->tipoSangre, tipoSangre, 4);
    this->tipoSangre[4] = '\0';
}

void Paciente::setTelefono(const char* telefono) {
    if (Validaciones::validarTelefono(telefono)) {
        strncpy(this->telefono, telefono, 14);
        this->telefono[14] = '\0';
    }
}

void Paciente::setDireccion(const char* direccion) {
    strncpy(this->direccion, direccion, 99);
    this->direccion[99] = '\0';
}

void Paciente::setEmail(const char* email) {
    if (Validaciones::validarEmail(email)) {
        strncpy(this->email, email, 49);
        this->email[49] = '\0';
    }
}

void Paciente::setAlergias(const char* alergias) {
    strncpy(this->alergias, alergias, 499);
    this->alergias[499] = '\0';
}

void Paciente::setObservaciones(const char* observaciones) {
    strncpy(this->observaciones, observaciones, 499);
    this->observaciones[499] = '\0';
}

void Paciente::setActivo(bool activo) {
    this->activo = activo;
}

// Métodos
void Paciente::incrementarCitas() { cantidadCitas++; }
void Paciente::incrementarConsultas() { cantidadConsultas++; }
void Paciente::marcarEliminado() { eliminado = true; }
bool Paciente::esMayorEdad() const { return edad >= 18; }

void Paciente::mostrarInfo() const {
    cout << "\n INFORMACION DEL PACIENTE" << endl;
    cout << "==========================" << endl;
    cout << "ID: " << id << endl;
    cout << "Nombre: " << nombre << " " << apellido << endl;
    cout << "Cedula: " << cedula << endl;
    cout << "Edad: " << edad << " | Sexo: " << sexo << endl;
    cout << "Tipo de sangre: " << tipoSangre << endl;
    cout << "Telefono: " << telefono << endl;
    cout << "Direccion: " << direccion << endl;
    cout << "Email: " << email << endl;
    cout << "Alergias: " << (strlen(alergias) > 0 ? alergias : "Ninguna") << endl;
    cout << "Observaciones: " << (strlen(observaciones) > 0 ? observaciones : "Ninguna") << endl;
    cout << "Citas: " << cantidadCitas << " | Consultas: " << cantidadConsultas << endl;
    
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", localtime(&fechaRegistro));
    cout << "Fecha de registro: " << buffer << endl;
}

void Paciente::mostrarResumen() const {
    cout << "ID: " << id << " | " << nombre << " " << apellido 
         << " | Cedula: " << cedula << " | Edad: " << edad 
         << " | Sexo: " << sexo << endl;
}

size_t Paciente::obtenerTamano() {
    return sizeof(Paciente);
}
