// =============================================================
// Mercado.h - Clase Mercado (Evidencia de Aprendizaje 3)
// =============================================================
#pragma once

#include "configuracion.h"

class Mercado {
private:
    // Matriz 7x24 con los precios reales de XM (21 al 27 de septiembre de 2026)
    // Filas: dias de la semana (0 = Lunes 21 ... 6 = Domingo 27)
    // Columnas: horas del dia (0 a 23)
    const float PRECIOS[DIAS_SEMANA][HORAS_DIA] = {
        // Filas 0 a 3 (Lunes 21 a Jueves 24) del Anexo B:
        {398,398,461,502,502,511,511,502,511,502,511,565,565,565,596,596,753,753,1093,1093,884,753,596,565}, // Dia 0: Lunes 21 sep
        {415,415,421,499,499,538,538,510,499,499,538,573,538,573,661,712,1040,712,1611,837,860,712,661,661}, // Dia 1: Martes 22 sep
        {463,465,465,465,465,467,465,467,465,465,465,465,465,465,504,648,656,656,1612,1273,940,656,648,580}, // Dia 2: Miercoles 23 sep
        {569,569,569,569,569,569,569,569,569,495,569,569,569,569,712,712,712,712,1601,1601,928,712,712,712}, // Dia 3: Jueves 24 sep

        // Filas 4 a 6 (Viernes 25 a Domingo 27) del Anexo B:
        {526,526,526,526,526,537,537,642,537,537,537,642,537,970,970,970,970,970,1603,1603,970,970,970,833},
        {584,584,598,603,603,640,640,603,598,598,598,705,705,705,705,705,705,705,1602,751,705,705,640,598},
        {456,570,518,609,609,609,570,456,456,456,456,456,456,456,609,609,641,644,890,890,890,817,644,620}
    };

public:
    // Nuevo metodo EA3: devuelve el precio real de bolsa para un dia (0..6) y hora (0..23)
    float precio(int dia, int hora) {
        if (dia < 0 || dia >= DIAS_SEMANA || hora < 0 || hora >= HORAS_DIA) {
            return 0.0;
        }
        return PRECIOS[dia][hora];
    }

    // Nivel de los embalses nacionales (%) para evaluar las reglas de las cargas
    float nivelEmbalses(int hora) {
        return EMBALSE_MIN_SIM + rand() % EMBALSE_RANGO_SIM;
    }
};