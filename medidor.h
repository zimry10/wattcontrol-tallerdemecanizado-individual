// =============================================================
// 6. COMPOSICION: Medidor (es parte del Negocio)
//    Acumula kWh y costos tanto con gestor como sin gestor.
// =============================================================
#pragma once
#include "configuracion.h"
class Medidor {
private:
    float kwhCon;
    float kwhSin;
    float costoCon;
    float costoSin;

public:
    Medidor() {
        reiniciar();
    }

    void reiniciar() {
        kwhCon = 0.0;
        kwhSin = 0.0;
        costoCon = 0.0;
        costoSin = 0.0;
    }

    // Registra el consumo (kWh) y costo ($) de una hora simulada
    void registrarHora(float kwhConGestor, float kwhSinGestor, float precio) {
        kwhCon += kwhConGestor;
        kwhSin += kwhSinGestor;
        costoCon += kwhConGestor * precio;
        costoSin += kwhSinGestor * precio;
    }

    // Calcula el ahorro economico total en pesos (COP)
    float calcularAhorroPesos() {
        return costoSin - costoCon;
    }

    // Calcula el porcentaje de ahorro respecto al escenario sin gestor
    float calcularAhorroPorcentaje() {
        if (costoSin > 0.0) {
            return ((costoSin - costoCon) / costoSin) * 100.0;
        }
        return 0.0;
    }

    float getKwhCon() { return kwhCon; }
    float getKwhSin() { return kwhSin; }
    float getCostoCon() { return costoCon; }
    float getCostoSin() { return costoSin; }
};