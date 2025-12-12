#ifndef DOCTOR_HPP
#define DOCTOR_HPP

#include <cstring>
#include <ctime>

class Doctor {
private:
    int id;
    char nombre[50];
    char apellido[50];
    char cedulaProfesional[20];
    char especialidad[50];
    int aniosExperiencia;
    float costoConsulta;
    char horario[50];
    char telefono[15];
    char email[50];
    bool disponible;
    int cantidadPacientes;
    int cantidadCitas;
    time_t fechaRegistro;
    bool eliminado;

public:
    Doctor();
    Doctor(int id, const char* nombre, const char* apellido, 
           const char* cedulaProfesional, const char* especialidad);
    
    // Getters
    int getId() const;
    const char* getNombre() const;
    const char* getApellido() const;
    const char* getCedulaProfesional() const;
    const char* getEspecialidad() const;
    int getAniosExperiencia() const;
    float getCostoConsulta() const;
    const char* getHorario() const;
    const char* getTelefono() const;
    const char* getEmail() const;
    bool getDisponible() const;
    int getCantidadPacientes() const;
    int getCantidadCitas() const;
    time_t getFechaRegistro() const;
    bool getEliminado() const;
    
    // Setters
    void setNombre(const char* nombre);
    void setApellido(const char* apellido);
    void setCedulaProfesional(const char* cedula);
    void setEspecialidad(const char* especialidad);
    void setAniosExperiencia(int anios);
    void setCostoConsulta(float costo);
    void setHorario(const char* horario);
    void setTelefono(const char* telefono);
    void setEmail(const char* email);
    void setDisponible(bool disponible);
    
    // Métodos
    void incrementarPacientes();
    void incrementarCitas();
    void marcarEliminado();
    void mostrarInfo() const;
    void mostrarResumen() const;
    
    static size_t obtenerTamano();
};

#endif
