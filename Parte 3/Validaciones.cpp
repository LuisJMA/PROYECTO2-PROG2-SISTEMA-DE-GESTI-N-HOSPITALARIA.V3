#include "Validaciones.h"
#include <cctype>

bool Validaciones::validarTexto(const char* texto, int min, int max) {
    int longitud = strlen(texto);
    return longitud >= min && longitud <= max;
}

bool Validaciones::validarCedula(const char* cedula) {
    if (strlen(cedula) < 5 || strlen(cedula) > 20) return false;
    for (int i = 0; cedula[i] != '\0'; i++) {
        if (!isdigit(cedula[i]) && cedula[i] != '-') return false;
    }
    return true;
}

bool Validaciones::validarEmail(const char* email) {
    if (strlen(email) < 5 || strlen(email) > 50) return false;
    bool tieneArroba = false;
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') {
            if (tieneArroba) return false;
            tieneArroba = true;
        }
    }
    return tieneArroba;
}

bool Validaciones::validarTelefono(const char* telefono) {
    if (strlen(telefono) < 7 || strlen(telefono) > 15) return false;
    for (int i = 0; telefono[i] != '\0'; i++) {
        if (!isdigit(telefono[i]) && telefono[i] != ' ' && telefono[i] != '-') return false;
    }
    return true;
}

bool Validaciones::validarFecha(const char* fecha) {
    if (strlen(fecha) != 10) return false;
    if (fecha[4] != '-' || fecha[7] != '-') return false;
    
    int anio = atoi(fecha);
    int mes = atoi(fecha + 5);
    int dia = atoi(fecha + 8);
    
    if (anio < 1900 || anio > 2100) return false;
    if (mes < 1 || mes > 12) return false;
    
    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (mes == 2 && (anio % 4 == 0 && (anio % 100 != 0 || anio % 400 == 0))) {
        if (dia < 1 || dia > 29) return false;
    } else {
        if (dia < 1 || dia > diasPorMes[mes-1]) return false;
    }
    
    return true;
}

bool Validaciones::validarHora(const char* hora) {
    if (strlen(hora) != 5) return false;
    if (hora[2] != ':') return false;
    
    int horas = atoi(hora);
    int minutos = atoi(hora + 3);
    
    return horas >= 0 && horas <= 23 && minutos >= 0 && minutos <= 59;
}

bool Validaciones::validarRango(int valor, int min, int max) {
    return valor >= min && valor <= max;
}

bool Validaciones::validarFloat(float valor, float min, float max) {
    return valor >= min && valor <= max;
}

void Validaciones::limpiarBuffer() {
    std::cin.clear();
    std::cin.ignore(10000, '\n');
}

void Validaciones::pausar() {
    std::cout << "\nPresione Enter para continuar...";
    std::cin.get();
}
