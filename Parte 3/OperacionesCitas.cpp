#include "OperacionesCitas.h"
#include "GestorArchivos.h"
#include "Validaciones.h"
#include <iostream>
#include <vector>

using namespace std;

void OperacionesCitas::agendarCita(Hospital& hospital) {
    cout << "\n=== AGENDAR NUEVA CITA ===" << endl;
    
    int idPaciente, idDoctor;
    char fecha[11], hora[6];
    
    // Listar pacientes
    vector<Paciente> pacientes = GestorArchivos::obtenerPacientes();
    if (pacientes.empty()) {
        cout << " No hay pacientes registrados." << endl;
        return;
    }
    
    cout << "\nPACIENTES DISPONIBLES:" << endl;
    for (const auto& paciente : pacientes) {
        paciente.mostrarResumen();
    }
    
    // Seleccionar paciente
    do {
        cout << "\nID del paciente: ";
        cin >> idPaciente;
        Validaciones::limpiarBuffer();
        
        if (!GestorArchivos::buscarPacientePorId(idPaciente)) {
            cout << " Paciente no encontrado." << endl;
        } else break;
    } while (true);
    
    // Listar doctores
    vector<Doctor> doctores = GestorArchivos::obtenerDoctores();
    if (doctores.empty()) {
        cout << " No hay doctores registrados." << endl;
        return;
    }
    
    cout << "\nDOCTORES DISPONIBLES:" << endl;
    for (const auto& doctor : doctores) {
        doctor.mostrarResumen();
    }
    
    // Seleccionar doctor
    do {
        cout << "\nID del doctor: ";
        cin >> idDoctor;
        Validaciones::limpiarBuffer();
        
        Doctor* doctor = GestorArchivos::buscarDoctorPorId(idDoctor);
        if (!doctor) {
            cout << " Doctor no encontrado." << endl;
        } else if (!doctor->getDisponible()) {
            cout << " Doctor no disponible." << endl;
            delete doctor;
        } else {
            delete doctor;
            break;
        }
    } while (true);
    
    // Fecha
    do {
        cout << "Fecha (YYYY-MM-DD): ";
        cin.getline(fecha, 11);
        if (!Validaciones::validarFecha(fecha)) {
            cout << " Fecha invalida." << endl;
        } else break;
    } while (true);
    
    // Hora
    do {
        cout << "Hora (HH:MM): ";
        cin.getline(hora, 6);
        if (!Validaciones::validarHora(hora)) {
            cout << " Hora invalida." << endl;
        } else break;
    } while (true);
    
    // Motivo
    char motivo[150];
    cout << "Motivo de la consulta: ";
    cin.getline(motivo, 150);
    
    // Crear cita
    Cita cita(hospital.generarIDCita(), idPaciente, idDoctor, fecha, hora);
    cita.setMotivo(motivo);
    cita.setEstado("Agendada");
    
    // Guardar cita
    if (GestorArchivos::guardarCita(cita)) {
        hospital.incrementarCitas();
        GestorArchivos::guardarHospital(hospital);
        
        // Actualizar contadores
        Paciente* paciente = GestorArchivos::buscarPacientePorId(idPaciente);
        if (paciente) {
            paciente->incrementarCitas();
            GestorArchivos::actualizarPaciente(*paciente);
            delete paciente;
        }
        
        Doctor* doctor = GestorArchivos::buscarDoctorPorId(idDoctor);
        if (doctor) {
            doctor->incrementarCitas();
            GestorArchivos::actualizarDoctor(*doctor);
            delete doctor;
        }
        
        cout << " Cita agendada exitosamente. ID: " << cita.getId() << endl;
    } else {
        cout << " Error al agendar cita." << endl;
    }
}

void OperacionesCitas::buscarCitaPorId() {
    cout << "\n=== BUSCAR CITA POR ID ===" << endl;
    
    int id;
    cout << "ID de la cita: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Cita* cita = GestorArchivos::buscarCitaPorId(id);
    if (cita) {
        cita->mostrarInfo();
        delete cita;
    } else {
        cout << " Cita no encontrada." << endl;
    }
}

void OperacionesCitas::modificarCita() {
    cout << "\n=== MODIFICAR CITA ===" << endl;
    
    int id;
    cout << "ID de la cita a modificar: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Cita* cita = GestorArchivos::buscarCitaPorId(id);
    if (!cita) {
        cout << " Cita no encontrada." << endl;
        return;
    }
    
    cita->mostrarInfo();
    
    cout << "\nIngrese nuevos datos (deje vacio para mantener):" << endl;
    
    char buffer[100];
    
    // Fecha
    cout << "Nueva fecha [" << cita->getFecha() << "]: ";
    cin.getline(buffer, 11);
    if (strlen(buffer) > 0) cita->setFecha(buffer);
    
    // Hora
    cout << "Nueva hora [" << cita->getHora() << "]: ";
    cin.getline(buffer, 6);
    if (strlen(buffer) > 0) cita->setHora(buffer);
    
    // Motivo
    cout << "Nuevo motivo [" << cita->getMotivo() << "]: ";
    cin.getline(buffer, 150);
    if (strlen(buffer) > 0) cita->setMotivo(buffer);
    
    // Estado
    cout << "Nuevo estado [" << cita->getEstado() << "]: ";
    cin.getline(buffer, 20);
    if (strlen(buffer) > 0) cita->setEstado(buffer);
    
    if (GestorArchivos::actualizarCita(*cita)) {
        cout << " Cita modificada exitosamente." << endl;
    } else {
        cout << " Error al modificar cita." << endl;
    }
    
    delete cita;
}

void OperacionesCitas::cancelarCita() {
    cout << "\n=== CANCELAR CITA ===" << endl;
    
    int id;
    cout << "ID de la cita a cancelar: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Cita* cita = GestorArchivos::buscarCitaPorId(id);
    if (!cita) {
        cout << " Cita no encontrada." << endl;
        return;
    }
    
    cita->mostrarInfo();
    
    cout << "\n¿Está seguro de cancelar esta cita? (s/n): ";
    char confirmacion;
    cin >> confirmacion;
    Validaciones::limpiarBuffer();
    
    if (confirmacion == 's' || confirmacion == 'S') {
        cita->cancelar();
        if (GestorArchivos::actualizarCita(*cita)) {
            cout << " Cita cancelada exitosamente." << endl;
        } else {
            cout << " Error al cancelar cita." << endl;
        }
    } else {
        cout << " Cancelacion abortada." << endl;
    }
    
    delete cita;
}

void OperacionesCitas::listarCitas() {
    cout << "\n=== LISTA DE CITAS ===" << endl;
    
    vector<Cita> citas = GestorArchivos::obtenerCitas();
    
    if (citas.empty()) {
        cout << "No hay citas agendadas." << endl;
        return;
    }
    
    cout << "\nTotal citas: " << citas.size() << endl;
    cout << "==================================" << endl;
    
    for (const auto& cita : citas) {
        cout << "Cita #" << cita.getId() << " | " << cita.getFecha() 
             << " " << cita.getHora() << " | Paciente: " << cita.getIdPaciente()
             << " | Doctor: " << cita.getIdDoctor() << " | Estado: " 
             << cita.getEstado() << endl;
    }
}

void OperacionesCitas::listarCitasPorPaciente() {
    cout << "\n=== CITAS POR PACIENTE ===" << endl;
    
    int idPaciente;
    cout << "ID del paciente: ";
    cin >> idPaciente;
    Validaciones::limpiarBuffer();
    
    Paciente* paciente = GestorArchivos::buscarPacientePorId(idPaciente);
    if (!paciente) {
        cout << " Paciente no encontrado." << endl;
        return;
    }
    
    cout << "\nCitas del paciente: ";
    paciente->mostrarResumen();
    delete paciente;
    
    vector<Cita> citas = GestorArchivos::obtenerCitasPorPaciente(idPaciente);
    
    if (citas.empty()) {
        cout << "\nEl paciente no tiene citas agendadas." << endl;
        return;
    }
    
    cout << "\nCITAS (" << citas.size() << "):" << endl;
    cout << "==================================" << endl;
    
    for (const auto& cita : citas) {
        cout << "Cita #" << cita.getId() << " | " << cita.getFecha() 
             << " " << cita.getHora() << " | Doctor: " << cita.getIdDoctor()
             << " | Estado: " << cita.getEstado() << endl;
    }
}

void OperacionesCitas::listarCitasPorDoctor() {
    cout << "\n=== CITAS POR DOCTOR ===" << endl;
    
    int idDoctor;
    cout << "ID del doctor: ";
    cin >> idDoctor;
    Validaciones::limpiarBuffer();
    
    Doctor* doctor = GestorArchivos::buscarDoctorPorId(idDoctor);
    if (!doctor) {
        cout << " Doctor no encontrado." << endl;
        return;
    }
    
    cout << "\nCitas del doctor: ";
    doctor->mostrarResumen();
    delete doctor;
    
    vector<Cita> citas = GestorArchivos::obtenerCitasPorDoctor(idDoctor);
    
    if (citas.empty()) {
        cout << "\nEl doctor no tiene citas agendadas." << endl;
        return;
    }
    
    cout << "\nCITAS (" << citas.size() << "):" << endl;
    cout << "==================================" << endl;
    
    for (const auto& cita : citas) {
        cout << "Cita #" << cita.getId() << " | " << cita.getFecha() 
             << " " << cita.getHora() << " | Paciente: " << cita.getIdPaciente()
             << " | Estado: " << cita.getEstado() << endl;
    }
}
