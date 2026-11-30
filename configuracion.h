// =============================================================
// WattControl - Gestor inteligente de energia (El Nino 2026)
// Negocio: Taller de mecanizado (Ultimo digito documento: 2 - 3)
// Evidencia de Aprendizaje 3 - Programacion Orientada a Objetos
// =============================================================

// --- Librerias estandar --------------------------------------
#pragma once            // #pragma once: si dos archivos lo incluyen, se copia una sola vez
#include <iostream>   // cout y cin (entrada y salida por consola)
#include <iomanip>    // setw, fixed y setprecision (formato de tablas)
#include <string>     // tipo string para nombres y textos
#include <cstdlib>    // rand() y srand() para generacion aleatoria
#include <cctype>     // isalpha() e isdigit() para validar nombres

using namespace std;

// =============================================================
// 1. DIRECTIVAS DEL PREPROCESADOR (#define)
// =============================================================
#define DIAS_SEMANA 7      // Simulacion de una semana completa (7 dias)    
#define HORAS_DIA 24       // Duracion de la simulacion diaria (24 horas)
#define MAX_CARGAS 3       // Cantidad maxima de cargas del taller (1 critica + 2 aplazables)
#define SEMILLA 2026       // Semilla fija para reproducibilidad de precios y embalses

// =============================================================
// 2. CONSTANTES DEL NEGOCIO: TALLER DE MECANIZADO (const)
//    Ninguna regla ni validacion utiliza numeros literales.
// =============================================================

// --- Potencias nominales de las tres cargas (en kW) ---
const float POTENCIA_CRITICA = 1.5;      // Iluminacion y computadores (nunca se apaga)
const float POTENCIA_TORNO = 7.5;        // Aplazable 1: Torno CNC
const float POTENCIA_COMPRESOR = 3.0;    // Aplazable 2: Compresor de aire

// --- Potencia maxima contratada con el operador de red (en kW) ---
const float POTENCIA_CONTRATADA = 10.0;

// --- Umbrales de precio de bolsa (en COP/kWh) y embalses (en %) ---
const float PRECIO_CARO = 750.0;             // Umbral de precio "caro" para el taller
const float PRECIO_EMERGENCIA = 1500.0;      // Precio extremo para emergencia de racionamiento
const float NIVEL_ALERTA_EMBALSES = 40.0;    // Umbral de riesgo de racionamiento (< 40 %)

// --- Franja de hora pico (18:00 a 20:00 h inclusive) ---
const int PICO_INICIO = 18;
const int PICO_FIN = 20;

// --- Horas minimas de operacion diaria (justificadas en el informe) ---
// Torno CNC: minimo 6 horas para cumplir el mecanizado de pedidos del dia
const int HORAS_MIN_TORNO = 6;
// Compresor: minimo 4 horas para mantener presion neumatica y limpieza del taller
const int HORAS_MIN_COMPRESOR = 4;

// --- Constantes de validacion de entradas y fallas de sensores ---
const int HORA_MIN = 0;
const int HORA_MAX = 23;
const float PRECIO_MIN_VALIDO = 0.0;
const float NIVEL_MIN = 0.0;
const float NIVEL_MAX = 100.0;
const int FALLA_CADA = 20;               // 1 de cada 20 lecturas falla (continue)

// --- Rangos para simular el nivel de los embalses nacionales (%) ---
const int EMBALSE_MIN_SIM = 25;          // Permite que en algunas horas baje de 40 %
const int EMBALSE_RANGO_SIM = 71;        // 25 + (0..70) = entre 25 % y 95 %

const int SEMANAS_MES = 4; 
const int LONGITUD_MIN_TEXTO = 3;        // Longitud minima para validar textos

// Nombres de los dias de la semana (fila 0 = Lunes ... fila 6 = Domingo)
const string DIAS[DIAS_SEMANA] = {"Lunes", "Martes", "Miercoles", "Jueves",
                                  "Viernes", "Sabado", "Domingo"};