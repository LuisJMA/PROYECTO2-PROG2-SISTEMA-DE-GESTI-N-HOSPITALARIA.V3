#ifndef CONSTANTES_HPP
#define CONSTANTES_HPP

#include <string>

namespace Rutas {
    const std::string ARCHIVO_HOSPITAL = "hospital.bin";
    const std::string ARCHIVO_PACIENTES = "pacientes.bin";
    const std::string ARCHIVO_DOCTORES = "doctores.bin";
    const std::string ARCHIVO_CITAS = "citas.bin";
    const std::string ARCHIVO_HISTORIALES = "historiales.bin";
}

namespace Limites {
    const int MAX_CITAS_PACIENTE = 20;
    const int MAX_CITAS_DOCTOR = 30;
    const int MAX_PACIENTES_DOCTOR = 50;
    const int VERSION_ACTUAL = 1;
}

#endif
