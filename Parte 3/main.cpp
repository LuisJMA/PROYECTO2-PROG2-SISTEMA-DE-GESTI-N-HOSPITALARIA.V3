#include <iostream>
#include "Hospital.h"
#include "GestorArchivos.h"
#include "OperacionesPacientes.h"
#include "OperacionesDoctores.h"
#include "OperacionesCitas.h"
#include "OperacionesHistorial.h"
#include "Validaciones.h"

using namespace std;

void mostrarMenuPrincipal();
void menuPacientes(Hospital& hospital);
void menuDoctores(Hospital& hospital);
void menuCitas(Hospital& hospital);
void menuHistorial(Hospital& hospital);

int main() {
    cout << "==========================================" << endl;
    cout << "     SISTEMA HOSPITALARIO COMPLETO" << endl;
    cout << "     Programacion Orientada a Objetos" << endl;
    cout << "==========================================" << endl;
    
    // Inicializar sistema
    if (!GestorArchivos::inicializarSistema()) {
        cout << " Error al inicializar el sistema." << endl;
        return 1;
    }
    
    // Cargar hospital
    Hospital hospital;
    if (!GestorArchivos::cargarHospital(hospital)) {
        // Crear hospital por defecto si no existe
        hospital = Hospital();
        GestorArchivos::guardarHospital(hospital);
    }
    
    // Menu principal
    int opcion;
    do {
        mostrarMenuPrincipal();
        cin >> opcion;
        Validaciones::limpiarBuffer();
        
        switch (opcion) {
            case 1:
                menuPacientes(hospital);
                break;
            case 2:
                menuDoctores(hospital);
                break;
            case 3:
                menuCitas(hospital);
                break;
            case 4:
                menuHistorial(hospital);
                break;
            case 5:
                hospital.mostrarEstadisticas();
                Validaciones::pausar();
                break;
            case 6:
                hospital.mostrarInfo();
                Validaciones::pausar();
                break;
            case 0:
                // Guardar y salir
                GestorArchivos::guardarHospital(hospital);
                cout << "\n Datos guardados. ¡Hasta pronto!" << endl;
                break;
            default:
                cout << " Opcion invalida. Intente nuevamente." << endl;
                Validaciones::pausar();
        }
    } while (opcion != 0);
    
    return 0;
}

void mostrarMenuPrincipal() {
    cout << "\n+----------------------------------------+" << endl;
    cout << "¦        MENU PRINCIPAL - HOSPITAL      ¦" << endl;
    cout << "¦----------------------------------------¦" << endl;
    cout << "¦ 1. Gestion de Pacientes               ¦" << endl;
    cout << "¦ 2. Gestion de Doctores                ¦" << endl;
    cout << "¦ 3. Gestion de Citas                   ¦" << endl;
    cout << "¦ 4. Historial Medico                   ¦" << endl;
    cout << "¦ 5. Ver Estadisticas                   ¦" << endl;
    cout << "¦ 6. Informacion del Hospital           ¦" << endl;
    cout << "¦ 0. Salir                              ¦" << endl;
    cout << "+----------------------------------------+" << endl;
    cout << "Opcion: ";
}

void menuPacientes(Hospital& hospital) {
    int opcion;
    do {
        cout << "\n+----------------------------------------+" << endl;
        cout << "¦        GESTION DE PACIENTES           ¦" << endl;
        cout << "¦----------------------------------------¦" << endl;
        cout << "¦ 1. Registrar nuevo paciente           ¦" << endl;
        cout << "¦ 2. Buscar paciente por ID             ¦" << endl;
        cout << "¦ 3. Buscar paciente por cedula         ¦" << endl;
        cout << "¦ 4. Modificar paciente                 ¦" << endl;
        cout << "¦ 5. Eliminar paciente                  ¦" << endl;
        cout << "¦ 6. Listar todos los pacientes         ¦" << endl;
        cout << "¦ 7. Ver historial medico               ¦" << endl;
        cout << "¦ 0. Volver al menu principal           ¦" << endl;
        cout << "+----------------------------------------+" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        Validaciones::limpiarBuffer();
        
        switch (opcion) {
            case 1:
                OperacionesPacientes::registrarPaciente(hospital);
                Validaciones::pausar();
                break;
            case 2:
                OperacionesPacientes::buscarPacientePorId();
                Validaciones::pausar();
                break;
            case 3:
                OperacionesPacientes::buscarPacientePorCedula();
                Validaciones::pausar();
                break;
            case 4:
                OperacionesPacientes::modificarPaciente();
                Validaciones::pausar();
                break;
            case 5:
                OperacionesPacientes::eliminarPaciente();
                Validaciones::pausar();
                break;
            case 6:
                OperacionesPacientes::listarPacientes();
                Validaciones::pausar();
                break;
            case 7:
                OperacionesPacientes::verHistorialPaciente();
                Validaciones::pausar();
                break;
            case 0:
                cout << "Volviendo al menu principal..." << endl;
                break;
            default:
                cout << " Opción invalida." << endl;
        }
    } while (opcion != 0);
}

void menuDoctores(Hospital& hospital) {
    int opcion;
    do {
        cout << "\n+----------------------------------------+" << endl;
        cout << "¦         GESTION DE DOCTORES           ¦" << endl;
        cout << "¦----------------------------------------¦" << endl;
        cout << "¦ 1. Registrar nuevo doctor             ¦" << endl;
        cout << "¦ 2. Buscar doctor por ID               ¦" << endl;
        cout << "¦ 3. Buscar doctor por cedula           ¦" << endl;
        cout << "¦ 4. Modificar doctor                   ¦" << endl;
        cout << "¦ 5. Eliminar doctor                    ¦" << endl;
        cout << "¦ 6. Listar todos los doctores          ¦" << endl;
        cout << "¦ 7. Listar por especialidad            ¦" << endl;
        cout << "¦ 0. Volver al menú principal           ¦" << endl;
        cout << "+----------------------------------------+" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        Validaciones::limpiarBuffer();
        
        switch (opcion) {
            case 1:
                OperacionesDoctores::registrarDoctor(hospital);
                Validaciones::pausar();
                break;
            case 2:
                OperacionesDoctores::buscarDoctorPorId();
                Validaciones::pausar();
                break;
            case 3:
                OperacionesDoctores::buscarDoctorPorCedula();
                Validaciones::pausar();
                break;
            case 4:
                OperacionesDoctores::modificarDoctor();
                Validaciones::pausar();
                break;
            case 5:
                OperacionesDoctores::eliminarDoctor();
                Validaciones::pausar();
                break;
            case 6:
                OperacionesDoctores::listarDoctores();
                Validaciones::pausar();
                break;
            case 7:
                OperacionesDoctores::listarDoctoresPorEspecialidad();
                Validaciones::pausar();
                break;
            case 0:
                cout << "Volviendo al menú principal..." << endl;
                break;
            default:
                cout << " Opcion invalida." << endl;
        }
    } while (opcion != 0);
}

void menuCitas(Hospital& hospital) {
    int opcion;
    do {
        cout << "\n+----------------------------------------+" << endl;
        cout << "¦          GESTION DE CITAS             ¦" << endl;
        cout << "¦----------------------------------------¦" << endl;
        cout << "¦ 1. Agendar nueva cita                 ¦" << endl;
        cout << "¦ 2. Buscar cita por ID                 ¦" << endl;
        cout << "¦ 3. Modificar cita                     ¦" << endl;
        cout << "¦ 4. Cancelar cita                      ¦" << endl;
        cout << "¦ 5. Listar todas las citas             ¦" << endl;
        cout << "¦ 6. Listar citas por paciente          ¦" << endl;
        cout << "¦ 7. Listar citas por doctor            ¦" << endl;
        cout << "¦ 0. Volver al menú principal           ¦" << endl;
        cout << "+----------------------------------------+" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        Validaciones::limpiarBuffer();
        
        switch (opcion) {
            case 1:
                OperacionesCitas::agendarCita(hospital);
                Validaciones::pausar();
                break;
            case 2:
                OperacionesCitas::buscarCitaPorId();
                Validaciones::pausar();
                break;
            case 3:
                OperacionesCitas::modificarCita();
                Validaciones::pausar();
                break;
            case 4:
                OperacionesCitas::cancelarCita();
                Validaciones::pausar();
                break;
            case 5:
                OperacionesCitas::listarCitas();
                Validaciones::pausar();
                break;
            case 6:
                OperacionesCitas::listarCitasPorPaciente();
                Validaciones::pausar();
                break;
            case 7:
                OperacionesCitas::listarCitasPorDoctor();
                Validaciones::pausar();
                break;
            case 0:
                cout << "Volviendo al menu principal..." << endl;
                break;
            default:
                cout << " Opcion invalida." << endl;
        }
    } while (opcion != 0);
}

void menuHistorial(Hospital& hospital) {
    int opcion;
    do {
        cout << "\n+----------------------------------------+" << endl;
        cout << "¦         HISTORIAL MEDICO              ¦" << endl;
        cout << "¦----------------------------------------¦" << endl;
        cout << "¦ 1. Agregar nueva consulta             ¦" << endl;
        cout << "¦ 2. Buscar consulta por ID             ¦" << endl;
        cout << "¦ 3. Modificar consulta                 ¦" << endl;
        cout << "¦ 4. Listar todas las consultas         ¦" << endl;
        cout << "¦ 5. Listar consultas por paciente      ¦" << endl;
        cout << "¦ 6. Listar consultas por doctor        ¦" << endl;
        cout << "¦ 0. Volver al menu principal           ¦" << endl;
        cout << "+----------------------------------------+" << endl;
        cout << "Opcion: ";
        cin >> opcion;
        Validaciones::limpiarBuffer();
        
        switch (opcion) {
            case 1:
                OperacionesHistorial::agregarConsulta(hospital);
                Validaciones::pausar();
                break;
            case 2:
                OperacionesHistorial::buscarConsultaPorId();
                Validaciones::pausar();
                break;
            case 3:
                OperacionesHistorial::modificarConsulta();
                Validaciones::pausar();
                break;
            case 4:
                OperacionesHistorial::listarConsultas();
                Validaciones::pausar();
                break;
            case 5:
                OperacionesHistorial::listarConsultasPorPaciente();
                Validaciones::pausar();
                break;
            case 6:
                OperacionesHistorial::listarConsultasPorDoctor();
                Validaciones::pausar();
                break;
            case 0:
                cout << "Volviendo al menu principal..." << endl;
                break;
            default:
                cout << " Opcion invalida." << endl;
        }
    } while (opcion != 0);
}
