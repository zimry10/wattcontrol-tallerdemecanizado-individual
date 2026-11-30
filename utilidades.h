// =============================================================
// utilidades.h: Funciones propias y sobrecargadas (Evidencia 3)
// =============================================================
#pragma once

#include "configuracion.h"

// =============================================================
// 1. FUNCION SOBRECARGADA: sumar (1D y 2D)
// =============================================================

// Version 1 (1D): suma los elementos de un arreglo de un dia (24 horas)
float sumar(const float datos[], int n) {
    float total = 0.0;
    for (int i = 0; i < n; i++) {
        total += datos[i];
    }
    return total;
}

// Version 2 (2D): suma toda la matriz semanal (7 dias x 24 horas)
float sumar(const float matriz[][HORAS_DIA], int filas, int cols) {
    float total = 0.0;
    for (int d = 0; d < filas; d++) {
        for (int h = 0; h < cols; h++) {
            total += matriz[d][h];
        }
    }
    return total;
}

// =============================================================
// 2. FUNCION PROPIA: promedio
//    Calcula el promedio a partir de un total y una cantidad
// =============================================================
float promedio(float total, int cantidad) {
    if (cantidad <= 0) return 0.0;
    return total / cantidad;
}

// =============================================================
// 3. FUNCION PROPIA: diaMasCaro
//    Recibe los totales de cada dia (7) y retorna el indice (0..6)
//    del dia con mayor gasto
// =============================================================
int diaMasCaro(const float totalesDia[], int numDias) {
    int indiceMayor = 0;
    for (int d = 1; d < numDias; d++) {
        if (totalesDia[d] > totalesDia[indiceMayor]) {
            indiceMayor = d;
        }
    }
    return indiceMayor;
}

// =============================================================
// 4. FUNCION PROPIA: horaMasCara
//    Recorre la matriz completa y retorna la hora (0..23) en la que
//    se registro el mayor gasto con gestor (guarda el dia por referencia)
// =============================================================
int horaMasCara(const float matriz[][HORAS_DIA], int filas, int cols, int& diaDelPico) {
    int horaMayor = 0;
    diaDelPico = 0;
    float maxCosto = matriz[0][0];

    for (int d = 0; d < filas; d++) {
        for (int h = 0; h < cols; h++) {
            if (matriz[d][h] > maxCosto) {
                maxCosto = matriz[d][h];
                diaDelPico = d;
                horaMayor = h;
            }
        }
    }
    return horaMayor;
}

// =============================================================
// FUNCION SOBRECARGADA DE FORMATO: linea
// =============================================================
void linea(int largo) {
    for (int i = 0; i < largo; i++) cout << '-';
    cout << endl;
}

void linea(int largo, char simbolo) {
    for (int i = 0; i < largo; i++) cout << simbolo;
    cout << endl;
}

// =============================================================
// VALIDACION DE CADENAS (string): nombre del negocio y responsable
// Usa empty(), length() y at() exigidos en la Evidencia 3
// =============================================================

// Valida el nombre del negocio (no vacio, minimo 3 caracteres)
bool nombreNegocioInvalido(const string& texto) {
    if (texto.empty()) return true;
    if (texto.length() < LONGITUD_MIN_TEXTO) return true;
    return false;
}

// Valida el nombre del responsable (no vacio, minimo 3 caracteres, sin digitos)
bool nombreResponsableInvalido(const string& texto) {
    if (texto.empty()) return true;
    if (texto.length() < LONGITUD_MIN_TEXTO) return true;

    for (size_t i = 0; i < texto.length(); i++) {
        char c = texto.at(i);
        if (isdigit(c)) {
            return true; // No se permiten numeros en el nombre de la persona
        }
    }
    return false;
}