#include "OperacionesPacientes.h"
#include "GestorArchivos.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

void OperacionesPacientes::registrarPaciente(Hospital& hospital) {
    cout << "\n=== REGISTRO DE NUEVO PACIENTE ===" << endl;
    
    char nombre[50], apellido[50], cedula[20];
    
    // Nombre
    do {
        cout << "Nombre: ";
        cin.getline(nombre, 50);
        if (!Validaciones::validarTexto(nombre, 1, 49)) {
            cout << " Nombre invalido. Minimo 1 caracter, maximo 49." << endl;
        } else break;
    } while (true);
    
    // Apellido
    do {
        cout << "Apellido: ";
        cin.getline(apellido, 50);
        if (!Validaciones::validarTexto(apellido, 1, 49)) {
            cout << " Apellido invalido." << endl;
        } else break;
    } while (true);
    
    // Cédula
    do {
        cout << "Cedula: ";
        cin.getline(cedula, 20);
        if (!Validaciones::validarCedula(cedula)) {
            cout << " Cedula invalida." << endl;
        } else if (GestorArchivos::buscarPacientePorCedula(cedula)) {
            cout << " Ya existe un paciente con esta cedula." << endl;
        } else break;
    } while (true);
    
    // Crear paciente
    Paciente paciente(hospital.generarIDPaciente(), nombre, apellido, cedula);
    
    // Edad
    int edad;
    do {
        cout << "Edad: ";
        cin >> edad;
        Validaciones::limpiarBuffer();
        if (!Validaciones::validarRango(edad, 0, 120)) {
            cout << " Edad invalida. Debe ser entre 0 y 120 años." << endl;
        } else break;
    } while (true);
    paciente.setEdad(edad);
    
    // Sexo
    char sexo;
    do {
        cout << "Sexo (M/F): ";
        cin >> sexo;
        Validaciones::limpiarBuffer();
        paciente.setSexo(sexo);
        if (paciente.getSexo() == ' ') {
            cout << " Sexo invalido. Use M o F." << endl;
        } else break;
    } while (true);
    
    // Teléfono
    char telefono[15];
    do {
        cout << "Telefono: ";
        cin.getline(telefono, 15);
        if (!Validaciones::validarTelefono(telefono)) {
            cout << " Telefono invalido." << endl;
        } else break;
    } while (true);
    paciente.setTelefono(telefono);
    
    // Email
    char email[50];
    do {
        cout << "Email: ";
        cin.getline(email, 50);
        if (!Validaciones::validarEmail(email)) {
            cout << " Email invalido." << endl;
        } else break;
    } while (true);
    paciente.setEmail(email);
    
    // Dirección
    char direccion[100];
    cout << "Direccion: ";
    cin.getline(direccion, 100);
    paciente.setDireccion(direccion);
    
    // Tipo de sangre
    char tipoSangre[5];
    cout << "Tipo de sangre: ";
    cin.getline(tipoSangre, 5);
    paciente.setTipoSangre(tipoSangre);
    
    // Alergias
    char alergias[500];
    cout << "Alergias: ";
    cin.getline(alergias, 500);
    paciente.setAlergias(alergias);
    
    // Observaciones
    char observaciones[500];
    cout << "Observaciones: ";
    cin.getline(observaciones, 500);
    paciente.setObservaciones(observaciones);
    
    // Guardar paciente
    if (GestorArchivos::guardarPaciente(paciente)) {
        hospital.incrementarPacientes();
        GestorArchivos::guardarHospital(hospital);
        cout << " Paciente registrado exitosamente. ID: " << paciente.getId() << endl;
    } else {
        cout << " Error al registrar paciente." << endl;
    }
}

void OperacionesPacientes::buscarPacientePorId() {
    cout << "\n=== BUSCAR PACIENTE POR ID ===" << endl;
    
    int id;
    cout << "ID del paciente: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Paciente* paciente = GestorArchivos::buscarPacientePorId(id);
    if (paciente) {
        paciente->mostrarInfo();
        delete paciente;
    } else {
        cout << " Paciente no encontrado." << endl;
    }
}

void OperacionesPacientes::buscarPacientePorCedula() {
    cout << "\n=== BUSCAR PACIENTE POR CEDULA ===" << endl;
    
    char cedula[20];
    cout << "Cedula: ";
    cin.getline(cedula, 20);
    
    Paciente* paciente = GestorArchivos::buscarPacientePorCedula(cedula);
    if (paciente) {
        paciente->mostrarInfo();
        delete paciente;
    } else {
        cout << " Paciente no encontrado." << endl;
    }
}

void OperacionesPacientes::modificarPaciente() {
    cout << "\n=== MODIFICAR PACIENTE ===" << endl;
    
    int id;
    cout << "ID del paciente a modificar: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Paciente* paciente = GestorArchivos::buscarPacientePorId(id);
    if (!paciente) {
        cout << " Paciente no encontrado." << endl;
        return;
    }
    
    paciente->mostrarInfo();
    
    cout << "\nIngrese nuevos datos (deje vacio para mantener):" << endl;
    
    char buffer[100];
    
    // Nombre
    cout << "Nuevo nombre [" << paciente->getNombre() << "]: ";
    cin.getline(buffer, 50);
    if (strlen(buffer) > 0) paciente->setNombre(buffer);
    
    // Apellido
    cout << "Nuevo apellido [" << paciente->getApellido() << "]: ";
    cin.getline(buffer, 50);
    if (strlen(buffer) > 0) paciente->setApellido(buffer);
    
    // Edad
    cout << "Nueva edad [" << paciente->getEdad() << "]: ";
    cin.getline(buffer, 10);
    if (strlen(buffer) > 0) paciente->setEdad(atoi(buffer));
    
    // Teléfono
    cout << "Nuevo telefono [" << paciente->getTelefono() << "]: ";
    cin.getline(buffer, 15);
    if (strlen(buffer) > 0) paciente->setTelefono(buffer);
    
    // Email
    cout << "Nuevo email [" << paciente->getEmail() << "]: ";
    cin.getline(buffer, 50);
    if (strlen(buffer) > 0) paciente->setEmail(buffer);
    
    if (GestorArchivos::actualizarPaciente(*paciente)) {
        cout << " Paciente modificado exitosamente." << endl;
    } else {
        cout << " Error al modificar paciente." << endl;
    }
    
    delete paciente;
}

void OperacionesPacientes::eliminarPaciente() {
    cout << "\n=== ELIMINAR PACIENTE ===" << endl;
    
    int id;
    cout << "ID del paciente a eliminar: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Paciente* paciente = GestorArchivos::buscarPacientePorId(id);
    if (!paciente) {
        cout << " Paciente no encontrado." << endl;
        return;
    }
    
    paciente->mostrarResumen();
    
    cout << "\n¿Esta seguro de eliminar este paciente? (s/n): ";
    char confirmacion;
    cin >> confirmacion;
    Validaciones::limpiarBuffer();
    
    if (confirmacion == 's' || confirmacion == 'S') {
        if (GestorArchivos::eliminarPaciente(id)) {
            cout << " Paciente eliminado exitosamente." << endl;
        } else {
            cout << " Error al eliminar paciente." << endl;
        }
    } else {
        cout << " Eliminacion cancelada." << endl;
    }
    
    delete paciente;
}

void OperacionesPacientes::listarPacientes() {
    cout << "\n=== LISTA DE PACIENTES ===" << endl;
    
    vector<Paciente> pacientes = GestorArchivos::obtenerPacientes();
    
    if (pacientes.empty()) {
        cout << "No hay pacientes registrados." << endl;
        return;
    }
    
    cout << "\nTotal pacientes: " << pacientes.size() << endl;
    cout << "==================================" << endl;
    
    for (const auto& paciente : pacientes) {
        paciente.mostrarResumen();
    }
}

void OperacionesPacientes::verHistorialPaciente() {
    cout << "\n=== HISTORIAL MEDICO DE PACIENTE ===" << endl;
    
    int id;
    cout << "ID del paciente: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Paciente* paciente = GestorArchivos::buscarPacientePorId(id);
    if (!paciente) {
        cout << " Paciente no encontrado." << endl;
        return;
    }
    
    cout << "\nPaciente: ";
    paciente->mostrarResumen();
    delete paciente;
    
    vector<HistorialMedico> historial = GestorArchivos::obtenerHistorialPorPaciente(id);
    
    if (historial.empty()) {
        cout << "\nEl paciente no tiene consultas registradas." << endl;
        return;
    }
    
    cout << "\nCONSULTAS MEDICAS (" << historial.size() << "):" << endl;
    cout << "==================================" << endl;
    
    for (const auto& consulta : historial) {
        consulta.mostrarInfo();
        cout << endl;
    }
}
