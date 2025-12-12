#ifndef OPERACIONES_DOCTORES_HPP
#define OPERACIONES_DOCTORES_HPP

#include "Hospital.h"
#include "Doctor.h"

class OperacionesDoctores {
public:
    static void registrarDoctor(Hospital& hospital);
    static void buscarDoctorPorId();
    static void buscarDoctorPorCedula();
    static void modificarDoctor();
    static void eliminarDoctor();
    static void listarDoctores();
    static void listarDoctoresPorEspecialidad();
};

#endif
