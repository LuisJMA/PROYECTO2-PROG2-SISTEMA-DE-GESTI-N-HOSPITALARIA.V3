#ifndef OPERACIONES_CITAS_HPP
#define OPERACIONES_CITAS_HPP

#include "Hospital.h"
#include "Citas.h"

class OperacionesCitas {
public:
    static void agendarCita(Hospital& hospital);
    static void buscarCitaPorId();
    static void modificarCita();
    static void cancelarCita();
    static void listarCitas();
    static void listarCitasPorPaciente();
    static void listarCitasPorDoctor();
};

#endif
