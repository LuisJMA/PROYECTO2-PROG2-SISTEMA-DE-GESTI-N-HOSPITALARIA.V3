#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

#include <cstring>
#include <iostream>

class Validaciones {
public:
    static bool validarTexto(const char* texto, int min, int max);
    static bool validarCedula(const char* cedula);
    static bool validarEmail(const char* email);
    static bool validarTelefono(const char* telefono);
    static bool validarFecha(const char* fecha);
    static bool validarHora(const char* hora);
    static bool validarRango(int valor, int min, int max);
    static bool validarFloat(float valor, float min, float max);
    static void limpiarBuffer();
    static void pausar();
};

#endif
