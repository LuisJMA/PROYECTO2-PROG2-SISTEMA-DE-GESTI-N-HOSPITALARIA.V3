#include "OperacionesHistorial.h"
#include "GestorArchivos.h"
#include "Validaciones.h"
#include <iostream>
#include <vector>

using namespace std;

void OperacionesHistorial::agregarConsulta(Hospital& hospital) {
    cout << "\n=== AGREGAR CONSULTA MÉDICA ===" << endl;
    
    int idPaciente, idDoctor;
    char fecha[11], hora[6];
    
    // Listar pacientes
    vector<Paciente> pacientes = GestorArchivos::obtenerPacientes();
    if (pacientes.empty()) {
        cout << " No hay pacientes registrados." << endl;
        return;
    }
    
    cout << "\nPACIENTES:" << endl;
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
    
    cout << "\nDOCTORES:" << endl;
    for (const auto& doctor : doctores) {
        doctor.mostrarResumen();
    }
    
    // Seleccionar doctor
    do {
        cout << "\nID del doctor: ";
        cin >> idDoctor;
        Validaciones::limpiarBuffer();
        
        if (!GestorArchivos::buscarDoctorPorId(idDoctor)) {
            cout << " Doctor no encontrado." << endl;
        } else break;
    } while (true);
    
    // Fecha
    do {
        cout << "Fecha (YYYY-MM-DD): ";
        cin.getline(fecha, 11);
        if (!Validaciones::validarFecha(fecha)) {
            cout << " Fecha inválida." << endl;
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
    
    // Diagnóstico
    char diagnostico[200];
    cout << "Diagnóstico: ";
    cin.getline(diagnostico, 200);
    
    // Tratamiento
    char tratamiento[200];
    cout << "Tratamiento: ";
    cin.getline(tratamiento, 200);
    
    // Medicamentos
    char medicamentos[150];
    cout << "Medicamentos: ";
    cin.getline(medicamentos, 150);
    
    // Costo
    float costo;
    do {
        cout << "Costo: $";
        cin >> costo;
        Validaciones::limpiarBuffer();
        if (costo < 0) {
            cout << " Costo no puede ser negativo." << endl;
        } else break;
    } while (true);
    
    // Crear consulta
    HistorialMedico consulta(hospital.generarIDConsulta(), idPaciente, idDoctor, fecha, hora);
    consulta.setDiagnostico(diagnostico);
    consulta.setTratamiento(tratamiento);
    consulta.setMedicamentos(medicamentos);
    consulta.setCosto(costo);
    
    // Guardar consulta
    if (GestorArchivos::guardarHistorial(consulta)) {
        hospital.incrementarConsultas();
        GestorArchivos::guardarHospital(hospital);
        
        // Actualizar contador del paciente
        Paciente* paciente = GestorArchivos::buscarPacientePorId(idPaciente);
        if (paciente) {
            paciente->incrementarConsultas();
            GestorArchivos::actualizarPaciente(*paciente);
            delete paciente;
        }
        
        cout << " Consulta agregada exitosamente. ID: " << consulta.getId() << endl;
    } else {
        cout << " Error al agregar consulta." << endl;
    }
}

void OperacionesHistorial::buscarConsultaPorId() {
    cout << "\n=== BUSCAR CONSULTA POR ID ===" << endl;
    
    int id;
    cout << "ID de la consulta: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    HistorialMedico* consulta = GestorArchivos::buscarHistorialPorId(id);
    if (consulta) {
        consulta->mostrarInfo();
        delete consulta;
    } else {
        cout << " Consulta no encontrada." << endl;
    }
}

void OperacionesHistorial::modificarConsulta() {
    cout << "\n=== MODIFICAR CONSULTA ===" << endl;
    
    int id;
    cout << "ID de la consulta a modificar: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    HistorialMedico* consulta = GestorArchivos::buscarHistorialPorId(id);
    if (!consulta) {
        cout << " Consulta no encontrada." << endl;
        return;
    }
    
    consulta->mostrarInfo();
    
    cout << "\nIngrese nuevos datos (deje vacio para mantener):" << endl;
    
    char buffer[200];
    
    // Diagnóstico
    cout << "Nuevo diagnostico [" << consulta->getDiagnostico() << "]: ";
    cin.getline(buffer, 200);
    if (strlen(buffer) > 0) consulta->setDiagnostico(buffer);
    
    // Tratamiento
    cout << "Nuevo tratamiento [" << consulta->getTratamiento() << "]: ";
    cin.getline(buffer, 200);
    if (strlen(buffer) > 0) consulta->setTratamiento(buffer);
    
    // Medicamentos
    cout << "Nuevos medicamentos [" << consulta->getMedicamentos() << "]: ";
    cin.getline(buffer, 150);
    if (strlen(buffer) > 0) consulta->setMedicamentos(buffer);
    
    // Costo
    cout << "Nuevo costo [$" << consulta->getCosto() << "]: $";
    cin.getline(buffer, 20);
    if (strlen(buffer) > 0) consulta->setCosto(atof(buffer));
    
    if (GestorArchivos::actualizarHistorial(*consulta)) {
        cout << " Consulta modificada exitosamente." << endl;
    } else {
        cout << " Error al modificar consulta." << endl;
    }
    
    delete consulta;
}

void OperacionesHistorial::listarConsultas() {
    cout << "\n=== LISTA DE CONSULTAS ===" << endl;
    
    vector<HistorialMedico> consultas = GestorArchivos::obtenerHistorial();
    
    if (consultas.empty()) {
        cout << "No hay consultas registradas." << endl;
        return;
    }
    
    cout << "\nTotal consultas: " << consultas.size() << endl;
    cout << "==================================" << endl;
    
    for (const auto& consulta : consultas) {
        cout << "Consulta #" << consulta.getId() << " | " << consulta.getFecha()
             << " | Paciente: " << consulta.getIdPaciente() << " | Doctor: " 
             << consulta.getIdDoctor() << " | Costo: $" << consulta.getCosto() << endl;
    }
}

void OperacionesHistorial::listarConsultasPorPaciente() {
    cout << "\n=== CONSULTAS POR PACIENTE ===" << endl;
    
    int idPaciente;
    cout << "ID del paciente: ";
    cin >> idPaciente;
    Validaciones::limpiarBuffer();
    
    Paciente* paciente = GestorArchivos::buscarPacientePorId(idPaciente);
    if (!paciente) {
        cout << " Paciente no encontrado." << endl;
        return;
    }
    
    cout << "\nConsultas del paciente: ";
    paciente->mostrarResumen();
    delete paciente;
    
    vector<HistorialMedico> consultas = GestorArchivos::obtenerHistorialPorPaciente(idPaciente);
    
    if (consultas.empty()) {
        cout << "\nEl paciente no tiene consultas registradas." << endl;
        return;
    }
    
    cout << "\nCONSULTAS (" << consultas.size() << "):" << endl;
    cout << "==================================" << endl;
    
    for (const auto& consulta : consultas) {
        cout << "Consulta #" << consulta.getId() << " | " << consulta.getFecha()
             << " " << consulta.getHora() << " | Doctor: " << consulta.getIdDoctor()
             << " | Costo: $" << consulta.getCosto() << endl;
    }
}

void OperacionesHistorial::listarConsultasPorDoctor() {
    cout << "\n=== CONSULTAS POR DOCTOR ===" << endl;
    
    int idDoctor;
    cout << "ID del doctor: ";
    cin >> idDoctor;
    Validaciones::limpiarBuffer();
    
    Doctor* doctor = GestorArchivos::buscarDoctorPorId(idDoctor);
    if (!doctor) {
        cout << " Doctor no encontrado." << endl;
        return;
    }
    
    cout << "\nConsultas del doctor: ";
    doctor->mostrarResumen();
    delete doctor;
    
    vector<HistorialMedico> consultas = GestorArchivos::obtenerHistorialPorDoctor(idDoctor);
    
    if (consultas.empty()) {
        cout << "\nEl doctor no tiene consultas registradas." << endl;
        return;
    }
    
    cout << "\nCONSULTAS (" << consultas.size() << "):" << endl;
    cout << "==================================" << endl;
    
    for (const auto& consulta : consultas) {
        cout << "Consulta #" << consulta.getId() << " | " << consulta.getFecha()
             << " " << consulta.getHora() << " | Paciente: " << consulta.getIdPaciente()
             << " | Costo: $" << consulta.getCosto() << endl;
    }
}
