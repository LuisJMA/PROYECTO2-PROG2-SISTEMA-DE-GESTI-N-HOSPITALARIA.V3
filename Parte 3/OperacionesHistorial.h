#ifndef OPERACIONES_HISTORIAL_HPP
#define OPERACIONES_HISTORIAL_HPP

#include "Hospital.h"
#include "HistorialMedico.h"

class OperacionesHistorial {
public:
    static void agregarConsulta(Hospital& hospital);
    static void buscarConsultaPorId();
    static void modificarConsulta();
    static void listarConsultas();
    static void listarConsultasPorPaciente();
    static void listarConsultasPorDoctor();
};

#endif
