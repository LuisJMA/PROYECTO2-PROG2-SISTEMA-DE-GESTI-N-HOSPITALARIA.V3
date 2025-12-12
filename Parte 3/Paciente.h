#ifndef PACIENTE_HPP
#define PACIENTE_HPP

#include <cstring>
#include <ctime>

class Paciente {
private:
    int id;
    char nombre[50];
    char apellido[50];
    char cedula[20];
    int edad;
    char sexo;
    char tipoSangre[5];
    char telefono[15];
    char direccion[100];
    char email[50];
    char alergias[500];
    char observaciones[500];
    bool activo;
    int cantidadCitas;
    int cantidadConsultas;
    time_t fechaRegistro;
    bool eliminado;

public:
    Paciente();
    Paciente(int id, const char* nombre, const char* apellido, const char* cedula);
    
    // Getters
    int getId() const;
    const char* getNombre() const;
    const char* getApellido() const;
    const char* getCedula() const;
    int getEdad() const;
    char getSexo() const;
    const char* getTipoSangre() const;
    const char* getTelefono() const;
    const char* getDireccion() const;
    const char* getEmail() const;
    const char* getAlergias() const;
    const char* getObservaciones() const;
    bool getActivo() const;
    int getCantidadCitas() const;
    int getCantidadConsultas() const;
    time_t getFechaRegistro() const;
    bool getEliminado() const;
    
    // Setters con validaciones
    void setNombre(const char* nombre);
    void setApellido(const char* apellido);
    void setCedula(const char* cedula);
    void setEdad(int edad);
    void setSexo(char sexo);
    void setTipoSangre(const char* tipoSangre);
    void setTelefono(const char* telefono);
    void setDireccion(const char* direccion);
    void setEmail(const char* email);
    void setAlergias(const char* alergias);
    void setObservaciones(const char* observaciones);
    void setActivo(bool activo);
    
    // Métodos
    void incrementarCitas();
    void incrementarConsultas();
    void marcarEliminado();
    bool esMayorEdad() const;
    void mostrarInfo() const;
    void mostrarResumen() const;
    
    static size_t obtenerTamano();
};

#endif
