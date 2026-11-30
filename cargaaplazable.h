// =============================================================
// 5. HERENCIA: CargaAplazable ES UNA Carga
//    Reglas 2 a 5: Se aplaza con condicion compuesta (&&, ||, !)
//    si embalses < 40 %, si es hora pico o si precio > 750.
// =============================================================
#pragma once
#include "carga.h"
class CargaAplazable : public Carga {
private:
    int horasMinimas;

public:
    CargaAplazable(string n, float p, int hMin) : Carga(n, p) {
        horasMinimas = hMin;
    }

    // Implementacion polimorfica con condicion logica compuesta
    bool debeEncender(int hora, float precio, float nivel) override {
        // Regla 2: Embalses por debajo del nivel de alerta (< 40 %)
        bool alertaEmbalses = (nivel < NIVEL_ALERTA_EMBALSES);

        // Regla 3: Hora pico (18, 19 o 20 h)
        bool esHoraPico = (hora >= PICO_INICIO && hora <= PICO_FIN);

        // Regla 4: Precio mayor al precio "caro" del negocio (> 750 COP/kWh)
        bool esPrecioCaro = (precio > PRECIO_CARO);

        // Regla 5: Enciende unicamente si NO se cumple ninguna condicion de aplazamiento
        return !(alertaEmbalses || esHoraPico || esPrecioCaro);
    }

    bool esAplazable() override {
        return true;
    }

    // Verifica si la maquina alcanzo su meta diaria de horas de trabajo
    bool cumpleHorasMinimas() {
        return horasUso >= horasMinimas;
    }

    int getHorasMinimas() { return horasMinimas; }
};
