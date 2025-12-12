#ifndef CITA_HPP
#define CITA_HPP

#include <cstring>
#include <ctime>

class Cita {
private:
    int id;
    int idPaciente;
    int idDoctor;
    char fecha[11];
    char hora[6];
    char motivo[150];
    char estado[20];
    char observaciones[200];
    bool atendida;
    int idConsulta;
    time_t fechaCreacion;
    bool eliminado;

public:
    Cita();
    Cita(int id, int idPaciente, int idDoctor, const char* fecha, const char* hora);
    
    // Getters
    int getId() const;
    int getIdPaciente() const;
    int getIdDoctor() const;
    const char* getFecha() const;
    const char* getHora() const;
    const char* getMotivo() const;
    const char* getEstado() const;
    const char* getObservaciones() const;
    bool getAtendida() const;
    int getIdConsulta() const;
    time_t getFechaCreacion() const;
    bool getEliminado() const;
    
    // Setters
    void setIdPaciente(int id);
    void setIdDoctor(int id);
    void setFecha(const char* fecha);
    void setHora(const char* hora);
    void setMotivo(const char* motivo);
    void setEstado(const char* estado);
    void setObservaciones(const char* observaciones);
    void setAtendida(bool atendida);
    void setIdConsulta(int id);
    
    // Métodos
    void marcarAtendida(int idConsulta = -1);
    void cancelar();
    void reagendar(const char* nuevaFecha, const char* nuevaHora);
    void marcarEliminado();
    void mostrarInfo() const;
    
    static size_t obtenerTamano();
};

#endif
