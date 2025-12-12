#ifndef OPERACIONES_PACIENTES_HPP
#define OPERACIONES_PACIENTES_HPP

#include "Hospital.h"
#include "Paciente.h"

class OperacionesPacientes {
public:
    static void registrarPaciente(Hospital& hospital);
    static void buscarPacientePorId();
    static void buscarPacientePorCedula();
    static void modificarPaciente();
    static void eliminarPaciente();
    static void listarPacientes();
    static void verHistorialPaciente();
};

#endif
