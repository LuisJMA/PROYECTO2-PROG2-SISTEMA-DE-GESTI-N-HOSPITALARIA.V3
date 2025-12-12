#ifndef HOSPITAL_HPP
#define HOSPITAL_HPP

#include <cstring>

class Hospital {
private:
    char nombre[100];
    char direccion[150];
    char telefono[15];
    int siguienteIDPaciente;
    int siguienteIDDoctor;
    int siguienteIDCita;
    int siguienteIDConsulta;
    int totalPacientes;
    int totalDoctores;
    int totalCitas;
    int totalConsultas;

public:
    Hospital();
    Hospital(const char* nombre, const char* direccion, const char* telefono);
    
    // Getters
    const char* getNombre() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    int getSiguienteIDPaciente() const;
    int getSiguienteIDDoctor() const;
    int getSiguienteIDCita() const;
    int getSiguienteIDConsulta() const;
    int getTotalPacientes() const;
    int getTotalDoctores() const;
    int getTotalCitas() const;
    int getTotalConsultas() const;
    
    // Setters
    void setNombre(const char* nombre);
    void setDireccion(const char* direccion);
    void setTelefono(const char* telefono);
    
    // Generadores de ID
    int generarIDPaciente();
    int generarIDDoctor();
    int generarIDCita();
    int generarIDConsulta();
    
    // Incrementadores
    void incrementarPacientes();
    void incrementarDoctores();
    void incrementarCitas();
    void incrementarConsultas();
    
    // Mostrar información
    void mostrarInfo() const;
    void mostrarEstadisticas() const;
    
    static size_t obtenerTamano();
};

#endif
