// =============================================================
// 4. HERENCIA: CargaCritica ES UNA Carga
//    Regla 1: Siempre permanece encendida.
// =============================================================

#pragma once
#include "carga.h"
class CargaCritica : public Carga {
public:
    CargaCritica(string n, float p) : Carga(n, p) {}

    // Implementacion polimorfica: la carga critica nunca se apaga
    bool debeEncender(int hora, float precio, float nivel) override {
        return true;
    }

    bool esAplazable() override {
        return false;
    }
};