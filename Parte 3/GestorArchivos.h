#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

#include "ArchivoHeader.h"
#include "Hospital.h"
#include "Paciente.h"
#include "Doctor.h"
#include "Citas.h"
#include "HistorialMedico.h"
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <cstring>

using namespace std;

class GestorArchivos {
private:
    // Métodos privados auxiliares
    static long calcularPosicion(size_t tamano, int indice);
    static bool crearArchivo(const std::string& archivo, size_t tamanoRegistro);
    static ArchivoHeader leerHeader(const std::string& archivo);
    static bool actualizarHeader(const std::string& archivo, const ArchivoHeader& header);
    
    // Métodos genéricos privados (sin templates)
    static bool guardarRegistroGenerico(const void* registro, size_t tamano, const std::string& archivo);
    static std::vector<char> leerRegistroGenerico(int indice, size_t tamano, const std::string& archivo);

public:
    static bool inicializarSistema();
    
    // Hospital
    static bool guardarHospital(const Hospital& hospital);
    static bool cargarHospital(Hospital& hospital);
    
    // Pacientes
    static bool guardarPaciente(const Paciente& paciente);
    static Paciente* buscarPacientePorId(int id);
    static Paciente* buscarPacientePorCedula(const char* cedula);
    static bool actualizarPaciente(const Paciente& paciente);
    static bool eliminarPaciente(int id);
    static std::vector<Paciente> obtenerPacientes();
    static int contarPacientes();
    
    // Doctores
    static bool guardarDoctor(const Doctor& doctor);
    static Doctor* buscarDoctorPorId(int id);
    static Doctor* buscarDoctorPorCedula(const char* cedula);
    static bool actualizarDoctor(const Doctor& doctor);
    static bool eliminarDoctor(int id);
    static std::vector<Doctor> obtenerDoctores();
    static int contarDoctores();
    
    // Citas
    static bool guardarCita(const Cita& cita);
    static Cita* buscarCitaPorId(int id);
    static bool actualizarCita(const Cita& cita);
    static bool eliminarCita(int id);
    static std::vector<Cita> obtenerCitas();
    static std::vector<Cita> obtenerCitasPorPaciente(int idPaciente);
    static std::vector<Cita> obtenerCitasPorDoctor(int idDoctor);
    static int contarCitas();
    
    // Historial Médico
    static bool guardarHistorial(const HistorialMedico& historial);
    static HistorialMedico* buscarHistorialPorId(int id);
    static bool actualizarHistorial(const HistorialMedico& historial);
    static bool eliminarHistorial(int id);
    static std::vector<HistorialMedico> obtenerHistorial();
    static std::vector<HistorialMedico> obtenerHistorialPorPaciente(int idPaciente);
    static std::vector<HistorialMedico> obtenerHistorialPorDoctor(int idDoctor);
    static int contarHistorial();
};

#endif
