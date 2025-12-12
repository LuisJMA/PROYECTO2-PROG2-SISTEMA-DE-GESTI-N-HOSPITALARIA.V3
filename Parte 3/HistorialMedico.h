#ifndef HISTORIAL_MEDICO_HPP
#define HISTORIAL_MEDICO_HPP

#include <cstring>
#include <ctime>

class HistorialMedico {
private:
    int id;
    int idPaciente;
    int idDoctor;
    char fecha[11];
    char hora[6];
    char diagnostico[200];
    char tratamiento[200];
    char medicamentos[150];
    float costo;
    int siguienteId;
    time_t fechaRegistro;
    bool eliminado;

public:
    HistorialMedico();
    HistorialMedico(int id, int idPaciente, int idDoctor, 
                    const char* fecha, const char* hora);
    
    // Getters
    int getId() const;
    int getIdPaciente() const;
    int getIdDoctor() const;
    const char* getFecha() const;
    const char* getHora() const;
    const char* getDiagnostico() const;
    const char* getTratamiento() const;
    const char* getMedicamentos() const;
    float getCosto() const;
    int getSiguienteId() const;
    time_t getFechaRegistro() const;
    bool getEliminado() const;
    
    // Setters
    void setIdPaciente(int id);
    void setIdDoctor(int id);
    void setFecha(const char* fecha);
    void setHora(const char* hora);
    void setDiagnostico(const char* diagnostico);
    void setTratamiento(const char* tratamiento);
    void setMedicamentos(const char* medicamentos);
    void setCosto(float costo);
    void setSiguienteId(int id);
    
    // Métodos
    void marcarEliminado();
    void mostrarInfo() const;
    
    static size_t obtenerTamano();
};

#endif
