#include "OperacionesDoctores.h"
#include "GestorArchivos.h"
#include "Validaciones.h"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

void OperacionesDoctores::registrarDoctor(Hospital& hospital) {
    cout << "\n=== REGISTRO DE NUEVO DOCTOR ===" << endl;
    
    char nombre[50], apellido[50], cedula[20], especialidad[50];
    
    // Nombre
    do {
        cout << "Nombre: ";
        cin.getline(nombre, 50);
        if (!Validaciones::validarTexto(nombre, 1, 49)) {
            cout << " Nombre invalido." << endl;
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
    
    // Cédula profesional
    do {
        cout << "Cédula profesional: ";
        cin.getline(cedula, 20);
        if (!Validaciones::validarCedula(cedula)) {
            cout << " Cedula invalida." << endl;
        } else if (GestorArchivos::buscarDoctorPorCedula(cedula)) {
            cout << " Ya existe un doctor con esta cedula." << endl;
        } else break;
    } while (true);
    
    // Especialidad
    do {
        cout << "Especialidad: ";
        cin.getline(especialidad, 50);
        if (!Validaciones::validarTexto(especialidad, 1, 49)) {
            cout << " Especialidad invalida." << endl;
        } else break;
    } while (true);
    
    // Crear doctor
    Doctor doctor(hospital.generarIDDoctor(), nombre, apellido, cedula, especialidad);
    
    // Años experiencia
    int experiencia;
    do {
        cout << "Años de experiencia: ";
        cin >> experiencia;
        Validaciones::limpiarBuffer();
        if (!Validaciones::validarRango(experiencia, 0, 60)) {
            cout << " Experiencia invalida. Debe ser entre 0 y 60 años." << endl;
        } else break;
    } while (true);
    doctor.setAniosExperiencia(experiencia);
    
    // Costo consulta
    float costo;
    do {
        cout << "Costo de consulta: $";
        cin >> costo;
        Validaciones::limpiarBuffer();
        if (!Validaciones::validarFloat(costo, 0.0f, 10000.0f)) {
            cout << " Costo invalido. Debe ser entre $0 y $10000." << endl;
        } else break;
    } while (true);
    doctor.setCostoConsulta(costo);
    
    // Teléfono
    char telefono[15];
    do {
        cout << "Telefono: ";
        cin.getline(telefono, 15);
        if (!Validaciones::validarTelefono(telefono)) {
            cout << " Teléfono invalido." << endl;
        } else break;
    } while (true);
    doctor.setTelefono(telefono);
    
    // Email
    char email[50];
    do {
        cout << "Email: ";
        cin.getline(email, 50);
        if (!Validaciones::validarEmail(email)) {
            cout << " Email invalido." << endl;
        } else break;
    } while (true);
    doctor.setEmail(email);
    
    // Horario
    char horario[50];
    cout << "Horario de atencion: ";
    cin.getline(horario, 50);
    doctor.setHorario(horario);
    
    // Guardar doctor
    if (GestorArchivos::guardarDoctor(doctor)) {
        hospital.incrementarDoctores();
        GestorArchivos::guardarHospital(hospital);
        cout << " Doctor registrado exitosamente. ID: " << doctor.getId() << endl;
    } else {
        cout << " Error al registrar doctor." << endl;
    }
}

void OperacionesDoctores::buscarDoctorPorId() {
    cout << "\n=== BUSCAR DOCTOR POR ID ===" << endl;
    
    int id;
    cout << "ID del doctor: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Doctor* doctor = GestorArchivos::buscarDoctorPorId(id);
    if (doctor) {
        doctor->mostrarInfo();
        delete doctor;
    } else {
        cout << " Doctor no encontrado." << endl;
    }
}

void OperacionesDoctores::buscarDoctorPorCedula() {
    cout << "\n=== BUSCAR DOCTOR POR CEDULA ===" << endl;
    
    char cedula[20];
    cout << "Cedula profesional: ";
    cin.getline(cedula, 20);
    
    Doctor* doctor = GestorArchivos::buscarDoctorPorCedula(cedula);
    if (doctor) {
        doctor->mostrarInfo();
        delete doctor;
    } else {
        cout << " Doctor no encontrado." << endl;
    }
}

void OperacionesDoctores::modificarDoctor() {
    cout << "\n=== MODIFICAR DOCTOR ===" << endl;
    
    int id;
    cout << "ID del doctor a modificar: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Doctor* doctor = GestorArchivos::buscarDoctorPorId(id);
    if (!doctor) {
        cout << " Doctor no encontrado." << endl;
        return;
    }
    
    doctor->mostrarInfo();
    
    cout << "\nIngrese nuevos datos (deje vacio para mantener):" << endl;
    
    char buffer[100];
    
    // Nombre
    cout << "Nuevo nombre [" << doctor->getNombre() << "]: ";
    cin.getline(buffer, 50);
    if (strlen(buffer) > 0) doctor->setNombre(buffer);
    
    // Apellido
    cout << "Nuevo apellido [" << doctor->getApellido() << "]: ";
    cin.getline(buffer, 50);
    if (strlen(buffer) > 0) doctor->setApellido(buffer);
    
    // Especialidad
    cout << "Nueva especialidad [" << doctor->getEspecialidad() << "]: ";
    cin.getline(buffer, 50);
    if (strlen(buffer) > 0) doctor->setEspecialidad(buffer);
    
    // Experiencia
    cout << "Nueva experiencia [" << doctor->getAniosExperiencia() << "]: ";
    cin.getline(buffer, 10);
    if (strlen(buffer) > 0) doctor->setAniosExperiencia(atoi(buffer));
    
    // Costo
    cout << "Nuevo costo [$" << doctor->getCostoConsulta() << "]: $";
    cin.getline(buffer, 15);
    if (strlen(buffer) > 0) doctor->setCostoConsulta(atof(buffer));
    
    if (GestorArchivos::actualizarDoctor(*doctor)) {
        cout << " Doctor modificado exitosamente." << endl;
    } else {
        cout << " Error al modificar doctor." << endl;
    }
    
    delete doctor;
}

void OperacionesDoctores::eliminarDoctor() {
    cout << "\n=== ELIMINAR DOCTOR ===" << endl;
    
    int id;
    cout << "ID del doctor a eliminar: ";
    cin >> id;
    Validaciones::limpiarBuffer();
    
    Doctor* doctor = GestorArchivos::buscarDoctorPorId(id);
    if (!doctor) {
        cout << " Doctor no encontrado." << endl;
        return;
    }
    
    doctor->mostrarResumen();
    
    cout << "\n¿Esta seguro de eliminar este doctor? (s/n): ";
    char confirmacion;
    cin >> confirmacion;
    Validaciones::limpiarBuffer();
    
    if (confirmacion == 's' || confirmacion == 'S') {
        if (GestorArchivos::eliminarDoctor(id)) {
            cout << " Doctor eliminado exitosamente." << endl;
        } else {
            cout << " Error al eliminar doctor." << endl;
        }
    } else {
        cout << " Eliminacion cancelada." << endl;
    }
    
    delete doctor;
}

void OperacionesDoctores::listarDoctores() {
    cout << "\n=== LISTA DE DOCTORES ===" << endl;
    
    vector<Doctor> doctores = GestorArchivos::obtenerDoctores();
    
    if (doctores.empty()) {
        cout << "No hay doctores registrados." << endl;
        return;
    }
    
    cout << "\nTotal doctores: " << doctores.size() << endl;
    cout << "==================================" << endl;
    
    for (const auto& doctor : doctores) {
        doctor.mostrarResumen();
    }
}

void OperacionesDoctores::listarDoctoresPorEspecialidad() {
    cout << "\n=== LISTAR DOCTORES POR ESPECIALIDAD ===" << endl;
    
    char especialidad[50];
    cout << "Especialidad a buscar: ";
    cin.getline(especialidad, 50);
    
    vector<Doctor> doctores = GestorArchivos::obtenerDoctores();
    vector<Doctor> resultados;
    
    for (const auto& doctor : doctores) {
        if (strcmp(doctor.getEspecialidad(), especialidad) == 0) {
            resultados.push_back(doctor);
        }
    }
    
    if (resultados.empty()) {
        cout << " No se encontraron doctores con esa especialidad." << endl;
        return;
    }
    
    cout << "\nDoctores de " << especialidad << " (" << resultados.size() << "):" << endl;
    cout << "==================================" << endl;
    
    for (const auto& doctor : resultados) {
        doctor.mostrarResumen();
    }
}
