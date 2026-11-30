// =============================================================
// 3. CLASE BASE ABSTRACTA: Carga
//    Define los atributos comunes (# protected) y el metodo
//    virtual puro debeEncender() para polimorfismo.
// =============================================================
#pragma once
#include "configuracion.h"
class Carga {
protected:
    string nombre;
    float potenciaKW;
    bool encendida;
    int horasUso;

public:
    // Constructor: inicializa nombre, potencia, estado apagado y 0 horas de uso
    Carga(string n, float p) {
        nombre = n;
        potenciaKW = p;
        encendida = false;
        horasUso = 0;
    }

    // Destructor virtual obligatorio en clases base polimorficas
    virtual ~Carga() {}

    // Metodo virtual puro (= 0): convierte a Carga en clase ABSTRACTA.
    // Cada clase hija implementa su propia regla de encendido (Polimorfismo).
    virtual bool debeEncender(int hora, float precio, float nivel) = 0;

    // Identifica si la carga puede ser apagada por exceso de potencia (Regla 6)
    virtual bool esAplazable() = 0;

    // Enciende la carga y suma una hora de uso
    void encender() {
        encendida = true;
        horasUso++;
    }

    // Apaga la carga
    void apagar() {
        encendida = false;
    }

    // Revierte el encendido de la hora actual si fue apagada por Regla 6
    void deshacerEncendido() {
        if (encendida) {
            encendida = false;
            if (horasUso > 0) {
                horasUso--;
            }
        }
    }

    // Reinicia el estado y el contador de horas antes de una nueva simulacion
    void reiniciar() {
        encendida = false;
        horasUso = 0;
    }

    // Calcula el costo energetico de esta carga en una hora (kW * COP/kWh)
    float costoHora(float precio) {
        if (encendida) {
            return potenciaKW * precio;
        }
        return 0.0;
    }

    // Getters publicos de consulta
    string getNombre() { return nombre; }
    float getPotencia() { return potenciaKW; }
    bool estaEncendida() { return encendida; }
    int getHorasUso() { return horasUso; }
};