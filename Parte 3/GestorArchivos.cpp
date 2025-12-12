#include "GestorArchivos.h"
#include "Constantes.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

// ============================================================================
// MÉTODOS PRIVADOS
// ============================================================================

long GestorArchivos::calcularPosicion(size_t tamano, int indice) {
    return sizeof(ArchivoHeader) + (indice * tamano);
}

bool GestorArchivos::crearArchivo(const string& archivo, size_t tamanoRegistro) {
    cout << " Creando archivo: " << archivo << endl;
    
    ofstream file(archivo, ios::binary);
    if (!file.is_open()) {
        cerr << " Error: No se pudo crear archivo: " << archivo << endl;
        return false;
    }
    
    ArchivoHeader header;
    header.cantidadRegistros = 0;
    header.proximoID = 1;
    header.registrosActivos = 0;
    header.version = 1;
    
    file.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    file.close();
    
    cout << " Archivo creado exitosamente." << endl;
    return true;
}

ArchivoHeader GestorArchivos::leerHeader(const string& archivo) {
    ArchivoHeader header;
    header.cantidadRegistros = 0;
    header.proximoID = 1;
    header.registrosActivos = 0;
    header.version = 1;
    
    ifstream file(archivo, ios::binary);
    if (file.is_open()) {
        file.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
        file.close();
    }
    
    return header;
}

bool GestorArchivos::actualizarHeader(const string& archivo, const ArchivoHeader& header) {
    fstream file(archivo, ios::binary | ios::in | ios::out);
    if (!file.is_open()) {
        cerr << " Error: No se pudo abrir archivo: " << archivo << endl;
        return false;
    }
    
    file.seekp(0);
    file.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    file.close();
    
    return true;
}

bool GestorArchivos::guardarRegistroGenerico(const void* registro, size_t tamano, const string& archivo) {
    cout << " Guardando registro en: " << archivo << endl;
    
    // Abrir archivo en modo lectura/escritura
    fstream file(archivo, ios::binary | ios::in | ios::out);
    
    // Si el archivo no existe, crearlo
    if (!file.is_open()) {
        file.open(archivo, ios::binary | ios::out);
        if (!file.is_open()) {
            cerr << " Error: No se pudo crear/abrir archivo: " << archivo << endl;
            return false;
        }
        
        // Crear header inicial
        ArchivoHeader header;
        header.cantidadRegistros = 0;
        header.proximoID = 1;
        header.registrosActivos = 0;
        header.version = 1;
        
        file.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
        file.close();
        
        // Reabrir en modo lectura/escritura
        file.open(archivo, ios::binary | ios::in | ios::out);
        if (!file.is_open()) {
            return false;
        }
    }
    
    // Leer header actual
    file.seekg(0);
    ArchivoHeader header;
    file.read(reinterpret_cast<char*>(&header), sizeof(ArchivoHeader));
    
    // Calcular posición para nuevo registro
    long posicion = calcularPosicion(tamano, header.cantidadRegistros);
    
    // Escribir el registro
    file.seekp(posicion);
    file.write(reinterpret_cast<const char*>(registro), tamano);
    
    // Actualizar header
    header.cantidadRegistros++;
    header.proximoID++;
    header.registrosActivos++;
    
    // Guardar header actualizado
    file.seekp(0);
    file.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    file.close();
    
    cout << " Registro guardado. Total registros: " << header.cantidadRegistros << endl;
    return true;
}

vector<char> GestorArchivos::leerRegistroGenerico(int indice, size_t tamano, const string& archivo) {
    vector<char> buffer(tamano);
    
    ifstream file(archivo, ios::binary);
    if (!file.is_open()) {
        return vector<char>(); // Vector vacío
    }
    
    ArchivoHeader header = leerHeader(archivo);
    if (indice < 0 || indice >= header.cantidadRegistros) {
        file.close();
        return vector<char>(); // Vector vacío
    }
    
    long posicion = calcularPosicion(tamano, indice);
    file.seekg(posicion);
    file.read(buffer.data(), tamano);
    file.close();
    
    return buffer;
}

// ============================================================================
// MÉTODOS PÚBLICOS - INICIALIZACIÓN
// ============================================================================

bool GestorArchivos::inicializarSistema() {
    cout << "\n=== INICIALIZANDO SISTEMA DE ARCHIVOS ===" << endl;
    
    bool success = true;
    
    // Solo crear archivos si no existen
    ifstream test(Rutas::ARCHIVO_HOSPITAL, ios::binary);
    if (!test.is_open()) {
        if (!crearArchivo(Rutas::ARCHIVO_HOSPITAL, Hospital::obtenerTamano())) {
            cerr << " Error: No se pudo crear archivo hospital." << endl;
            success = false;
        }
    }
    test.close();
    
    test.open(Rutas::ARCHIVO_PACIENTES, ios::binary);
    if (!test.is_open()) {
        if (!crearArchivo(Rutas::ARCHIVO_PACIENTES, Paciente::obtenerTamano())) {
            cerr << " Error: No se pudo crear archivo pacientes." << endl;
            success = false;
        }
    }
    test.close();
    
    test.open(Rutas::ARCHIVO_DOCTORES, ios::binary);
    if (!test.is_open()) {
        if (!crearArchivo(Rutas::ARCHIVO_DOCTORES, Doctor::obtenerTamano())) {
            cerr << " Error: No se pudo crear archivo doctores." << endl;
            success = false;
        }
    }
    test.close();
    
    test.open(Rutas::ARCHIVO_CITAS, ios::binary);
    if (!test.is_open()) {
        if (!crearArchivo(Rutas::ARCHIVO_CITAS, Cita::obtenerTamano())) {
            cerr << " Error: No se pudo crear archivo citas." << endl;
            success = false;
        }
    }
    test.close();
    
    test.open(Rutas::ARCHIVO_HISTORIALES, ios::binary);
    if (!test.is_open()) {
        if (!crearArchivo(Rutas::ARCHIVO_HISTORIALES, HistorialMedico::obtenerTamano())) {
            cerr << " Error: No se pudo crear archivo historiales." << endl;
            success = false;
        }
    }
    test.close();
    
    if (success) {
        cout << " Sistema inicializado correctamente." << endl;
    } else {
        cout << " Error al inicializar sistema." << endl;
    }
    
    return success;
}

// ============================================================================
// HOSPITAL
// ============================================================================

bool GestorArchivos::guardarHospital(const Hospital& hospital) {
    cout << " Guardando hospital..." << endl;
    
    ofstream file(Rutas::ARCHIVO_HOSPITAL, ios::binary);
    if (!file.is_open()) {
        cerr << " Error: No se pudo abrir archivo del hospital." << endl;
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(&hospital), Hospital::obtenerTamano());
    file.close();
    
    cout << " Hospital guardado exitosamente." << endl;
    return true;
}

bool GestorArchivos::cargarHospital(Hospital& hospital) {
    ifstream file(Rutas::ARCHIVO_HOSPITAL, ios::binary);
    if (!file.is_open()) {
        // Si no existe, crear uno nuevo
        hospital = Hospital();
        return guardarHospital(hospital);
    }
    
    file.read(reinterpret_cast<char*>(&hospital), Hospital::obtenerTamano());
    file.close();
    
    return true;
}

// ============================================================================
// PACIENTES
// ============================================================================

bool GestorArchivos::guardarPaciente(const Paciente& paciente) {
    cout << " Guardando paciente ID: " << paciente.getId() << "..." << endl;
    return guardarRegistroGenerico(&paciente, Paciente::obtenerTamano(), Rutas::ARCHIVO_PACIENTES);
}

Paciente* GestorArchivos::buscarPacientePorId(int id) {
    vector<Paciente> pacientes = obtenerPacientes();
    
    for (const auto& paciente : pacientes) {
        if (paciente.getId() == id && !paciente.getEliminado()) {
            return new Paciente(paciente);
        }
    }
    
    return nullptr;
}

Paciente* GestorArchivos::buscarPacientePorCedula(const char* cedula) {
    vector<Paciente> pacientes = obtenerPacientes();
    
    for (const auto& paciente : pacientes) {
        if (strcmp(paciente.getCedula(), cedula) == 0 && !paciente.getEliminado()) {
            return new Paciente(paciente);
        }
    }
    
    return nullptr;
}

bool GestorArchivos::actualizarPaciente(const Paciente& paciente) {
    // Obtener todos los pacientes
    vector<Paciente> pacientes = obtenerPacientes();
    bool encontrado = false;
    
    // Buscar y reemplazar
    for (auto& p : pacientes) {
        if (p.getId() == paciente.getId()) {
            p = paciente;
            encontrado = true;
            break;
        }
    }
    
    if (!encontrado) {
        cout << " Paciente no encontrado para actualizar." << endl;
        return false;
    }
    
    // Recrear archivo con pacientes actualizados
    crearArchivo(Rutas::ARCHIVO_PACIENTES, Paciente::obtenerTamano());
    
    for (const auto& p : pacientes) {
        if (!guardarRegistroGenerico(&p, Paciente::obtenerTamano(), Rutas::ARCHIVO_PACIENTES)) {
            return false;
        }
    }
    
    cout << " Paciente actualizado exitosamente." << endl;
    return true;
}

bool GestorArchivos::eliminarPaciente(int id) {
    Paciente* paciente = buscarPacientePorId(id);
    if (!paciente) {
        return false;
    }
    
    paciente->marcarEliminado();
    bool resultado = actualizarPaciente(*paciente);
    delete paciente;
    
    return resultado;
}

vector<Paciente> GestorArchivos::obtenerPacientes() {
    vector<Paciente> pacientes;
    
    ifstream file(Rutas::ARCHIVO_PACIENTES, ios::binary);
    if (!file.is_open()) {
        cout << " Archivo de pacientes no existe o no se puede abrir." << endl;
        return pacientes;
    }
    
    ArchivoHeader header = leerHeader(Rutas::ARCHIVO_PACIENTES);
    
    for (int i = 0; i < header.cantidadRegistros; i++) {
        vector<char> buffer = leerRegistroGenerico(i, Paciente::obtenerTamano(), Rutas::ARCHIVO_PACIENTES);
        if (buffer.empty()) continue;
        
        Paciente paciente;
        memcpy(&paciente, buffer.data(), Paciente::obtenerTamano());
        
        if (!paciente.getEliminado()) {
            pacientes.push_back(paciente);
        }
    }
    
    file.close();
    cout << " Pacientes obtenidos: " << pacientes.size() << endl;
    return pacientes;
}

int GestorArchivos::contarPacientes() {
    return obtenerPacientes().size();
}

// ============================================================================
// DOCTORES
// ============================================================================

bool GestorArchivos::guardarDoctor(const Doctor& doctor) {
    cout << " Guardando doctor ID: " << doctor.getId() << "..." << endl;
    return guardarRegistroGenerico(&doctor, Doctor::obtenerTamano(), Rutas::ARCHIVO_DOCTORES);
}

Doctor* GestorArchivos::buscarDoctorPorId(int id) {
    vector<Doctor> doctores = obtenerDoctores();
    
    for (const auto& doctor : doctores) {
        if (doctor.getId() == id && !doctor.getEliminado()) {
            return new Doctor(doctor);
        }
    }
    
    return nullptr;
}

Doctor* GestorArchivos::buscarDoctorPorCedula(const char* cedula) {
    vector<Doctor> doctores = obtenerDoctores();
    
    for (const auto& doctor : doctores) {
        if (strcmp(doctor.getCedulaProfesional(), cedula) == 0 && !doctor.getEliminado()) {
            return new Doctor(doctor);
        }
    }
    
    return nullptr;
}

bool GestorArchivos::actualizarDoctor(const Doctor& doctor) {
    vector<Doctor> doctores = obtenerDoctores();
    bool encontrado = false;
    
    for (auto& d : doctores) {
        if (d.getId() == doctor.getId()) {
            d = doctor;
            encontrado = true;
            break;
        }
    }
    
    if (!encontrado) {
        return false;
    }
    
    crearArchivo(Rutas::ARCHIVO_DOCTORES, Doctor::obtenerTamano());
    
    for (const auto& d : doctores) {
        guardarDoctor(d);
    }
    
    return true;
}

bool GestorArchivos::eliminarDoctor(int id) {
    Doctor* doctor = buscarDoctorPorId(id);
    if (!doctor) {
        return false;
    }
    
    doctor->marcarEliminado();
    bool resultado = actualizarDoctor(*doctor);
    delete doctor;
    
    return resultado;
}

vector<Doctor> GestorArchivos::obtenerDoctores() {
    vector<Doctor> doctores;
    
    ifstream file(Rutas::ARCHIVO_DOCTORES, ios::binary);
    if (!file.is_open()) {
        return doctores;
    }
    
    ArchivoHeader header = leerHeader(Rutas::ARCHIVO_DOCTORES);
    
    for (int i = 0; i < header.cantidadRegistros; i++) {
        vector<char> buffer = leerRegistroGenerico(i, Doctor::obtenerTamano(), Rutas::ARCHIVO_DOCTORES);
        if (buffer.empty()) continue;
        
        Doctor doctor;
        memcpy(&doctor, buffer.data(), Doctor::obtenerTamano());
        
        if (!doctor.getEliminado()) {
            doctores.push_back(doctor);
        }
    }
    
    file.close();
    return doctores;
}

int GestorArchivos::contarDoctores() {
    return obtenerDoctores().size();
}

// ============================================================================
// CITAS
// ============================================================================

bool GestorArchivos::guardarCita(const Cita& cita) {
    cout << " Guardando cita ID: " << cita.getId() << "..." << endl;
    return guardarRegistroGenerico(&cita, Cita::obtenerTamano(), Rutas::ARCHIVO_CITAS);
}

Cita* GestorArchivos::buscarCitaPorId(int id) {
    vector<Cita> citas = obtenerCitas();
    
    for (const auto& cita : citas) {
        if (cita.getId() == id && !cita.getEliminado()) {
            return new Cita(cita);
        }
    }
    
    return nullptr;
}

bool GestorArchivos::actualizarCita(const Cita& cita) {
    vector<Cita> citas = obtenerCitas();
    bool encontrado = false;
    
    for (auto& c : citas) {
        if (c.getId() == cita.getId()) {
            c = cita;
            encontrado = true;
            break;
        }
    }
    
    if (!encontrado) {
        return false;
    }
    
    crearArchivo(Rutas::ARCHIVO_CITAS, Cita::obtenerTamano());
    
    for (const auto& c : citas) {
        guardarCita(c);
    }
    
    return true;
}

bool GestorArchivos::eliminarCita(int id) {
    Cita* cita = buscarCitaPorId(id);
    if (!cita) {
        return false;
    }
    
    cita->marcarEliminado();
    bool resultado = actualizarCita(*cita);
    delete cita;
    
    return resultado;
}

vector<Cita> GestorArchivos::obtenerCitas() {
    vector<Cita> citas;
    
    ifstream file(Rutas::ARCHIVO_CITAS, ios::binary);
    if (!file.is_open()) {
        return citas;
    }
    
    ArchivoHeader header = leerHeader(Rutas::ARCHIVO_CITAS);
    
    for (int i = 0; i < header.cantidadRegistros; i++) {
        vector<char> buffer = leerRegistroGenerico(i, Cita::obtenerTamano(), Rutas::ARCHIVO_CITAS);
        if (buffer.empty()) continue;
        
        Cita cita;
        memcpy(&cita, buffer.data(), Cita::obtenerTamano());
        
        if (!cita.getEliminado()) {
            citas.push_back(cita);
        }
    }
    
    file.close();
    return citas;
}

vector<Cita> GestorArchivos::obtenerCitasPorPaciente(int idPaciente) {
    vector<Cita> todas = obtenerCitas();
    vector<Cita> resultado;
    
    for (const auto& cita : todas) {
        if (cita.getIdPaciente() == idPaciente) {
            resultado.push_back(cita);
        }
    }
    
    return resultado;
}

vector<Cita> GestorArchivos::obtenerCitasPorDoctor(int idDoctor) {
    vector<Cita> todas = obtenerCitas();
    vector<Cita> resultado;
    
    for (const auto& cita : todas) {
        if (cita.getIdDoctor() == idDoctor) {
            resultado.push_back(cita);
        }
    }
    
    return resultado;
}

int GestorArchivos::contarCitas() {
    return obtenerCitas().size();
}

// ============================================================================
// HISTORIAL MÉDICO
// ============================================================================

bool GestorArchivos::guardarHistorial(const HistorialMedico& historial) {
    cout << " Guardando historial ID: " << historial.getId() << "..." << endl;
    return guardarRegistroGenerico(&historial, HistorialMedico::obtenerTamano(), Rutas::ARCHIVO_HISTORIALES);
}

HistorialMedico* GestorArchivos::buscarHistorialPorId(int id) {
    vector<HistorialMedico> historiales = obtenerHistorial();
    
    for (const auto& historial : historiales) {
        if (historial.getId() == id && !historial.getEliminado()) {
            return new HistorialMedico(historial);
        }
    }
    
    return nullptr;
}

bool GestorArchivos::actualizarHistorial(const HistorialMedico& historial) {
    vector<HistorialMedico> historiales = obtenerHistorial();
    bool encontrado = false;
    
    for (auto& h : historiales) {
        if (h.getId() == historial.getId()) {
            h = historial;
            encontrado = true;
            break;
        }
    }
    
    if (!encontrado) {
        return false;
    }
    
    crearArchivo(Rutas::ARCHIVO_HISTORIALES, HistorialMedico::obtenerTamano());
    
    for (const auto& h : historiales) {
        guardarHistorial(h);
    }
    
    return true;
}

bool GestorArchivos::eliminarHistorial(int id) {
    HistorialMedico* historial = buscarHistorialPorId(id);
    if (!historial) {
        return false;
    }
    
    historial->marcarEliminado();
    bool resultado = actualizarHistorial(*historial);
    delete historial;
    
    return resultado;
}

vector<HistorialMedico> GestorArchivos::obtenerHistorial() {
    vector<HistorialMedico> historiales;
    
    ifstream file(Rutas::ARCHIVO_HISTORIALES, ios::binary);
    if (!file.is_open()) {
        return historiales;
    }
    
    ArchivoHeader header = leerHeader(Rutas::ARCHIVO_HISTORIALES);
    
    for (int i = 0; i < header.cantidadRegistros; i++) {
        vector<char> buffer = leerRegistroGenerico(i, HistorialMedico::obtenerTamano(), Rutas::ARCHIVO_HISTORIALES);
        if (buffer.empty()) continue;
        
        HistorialMedico historial;
        memcpy(&historial, buffer.data(), HistorialMedico::obtenerTamano());
        
        if (!historial.getEliminado()) {
            historiales.push_back(historial);
        }
    }
    
    file.close();
    return historiales;
}

vector<HistorialMedico> GestorArchivos::obtenerHistorialPorPaciente(int idPaciente) {
    vector<HistorialMedico> todas = obtenerHistorial();
    vector<HistorialMedico> resultado;
    
    for (const auto& historial : todas) {
        if (historial.getIdPaciente() == idPaciente) {
            resultado.push_back(historial);
        }
    }
    
    return resultado;
}

vector<HistorialMedico> GestorArchivos::obtenerHistorialPorDoctor(int idDoctor) {
    vector<HistorialMedico> todas = obtenerHistorial();
    vector<HistorialMedico> resultado;
    
    for (const auto& historial : todas) {
        if (historial.getIdDoctor() == idDoctor) {
            resultado.push_back(historial);
        }
    }
    
    return resultado;
}

int GestorArchivos::contarHistorial() {
    return obtenerHistorial().size();
}
