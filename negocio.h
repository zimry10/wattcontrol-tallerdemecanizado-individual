// =============================================================
// 8. CLASE COORDINADORA: Negocio (Taller de mecanizado)
//    Integra Composicion (Medidor), Agregacion (Carga*[3]) y
//    Asociacion (Mercado*), y ejecuta la simulacion semanal (EA3).
// =============================================================
#pragma once

#include "utilidades.h"
#include "carga.h"
#include "CargaAplazable.h"
#include "medidor.h"
#include "Mercado.h"

class Negocio {
private:
    string nombre;
    string responsable;
    Medidor medidor;                            // Composicion: nace y muere con el Negocio
    Carga* cargas[MAX_CARGAS];                  // Agregacion: arreglo de punteros a Carga
    int numCargas;
    Mercado* mercado;                           // Asociacion: puntero a Mercado externo
    float potenciaContratada;
    int horasSimuladas;
    int fallas;
    float costos[DIAS_SEMANA][HORAS_DIA];       // Matriz 7x24: costo con gestor en cada hora
    int diasCumplidos[MAX_CARGAS];              // Dias de la semana en que cada carga cumplio su meta diaria
    bool semanaSimulada;                        // Indica si ya se corrio simularSemana()

    // Regla 6: Si la potencia encendida supera la potencia contratada (10 kW),
    // apaga la carga aplazable de mayor potencia y muestra una alerta opcional.
    void verificarPotencia(bool mostrarAlerta) {
        float potenciaActiva = 0.0;
        for (int i = 0; i < numCargas; i++) {
            if (cargas[i]->estaEncendida()) {
                potenciaActiva += cargas[i]->getPotencia();
            }
        }

        while (potenciaActiva > potenciaContratada) {
            int indiceMayor = -1;
            float mayorPotencia = 0.0;

            // Busca la carga aplazable encendida con mayor potencia (ej. Torno CNC: 7.5 kW)
            for (int i = 0; i < numCargas; i++) {
                if (cargas[i]->estaEncendida() && cargas[i]->esAplazable()) {
                    if (cargas[i]->getPotencia() > mayorPotencia) {
                        mayorPotencia = cargas[i]->getPotencia();
                        indiceMayor = i;
                    }
                }
            }

            if (indiceMayor == -1) {
                break;
            }

            if (mostrarAlerta) {
                cout << "  [ALERTA REGLA 6] Potencia solicitada (" << potenciaActiva
                     << " kW) supera contratada (" << potenciaContratada
                     << " kW) -> Se apaga: " << cargas[indiceMayor]->getNombre() << endl;
            }

            potenciaActiva -= cargas[indiceMayor]->getPotencia();
            cargas[indiceMayor]->deshacerEncendido();
        }
    }

public:
    // Constructor del Negocio (corregido: la matriz se inicializa DENTRO de las llaves)
    Negocio(string n, string resp, float pMax, Mercado* m) {
        nombre = n;
        responsable = resp;
        potenciaContratada = pMax;
        mercado = m;
        numCargas = 0;
        horasSimuladas = 0;
        fallas = 0;
        semanaSimulada = false;

        for (int i = 0; i < MAX_CARGAS; i++) {
            diasCumplidos[i] = 0;
        }

        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                costos[d][h] = 0.0;
            }
        }
    }

    // Agrega una carga creada en el exterior (Agregacion)
    void agregarCarga(Carga* c) {
        if (numCargas < MAX_CARGAS) {
            cargas[numCargas] = c;
            numCargas++;
        }
    }

    // Muestra la configuracion del negocio y sus cargas conectadas
    void mostrar() {
        cout << "Negocio: " << nombre << " | Responsable: " << responsable << endl;
        cout << "Potencia contratada: " << fixed << setprecision(1) << potenciaContratada << " kW" << endl;
        for (int i = 0; i < numCargas; i++) {
            cout << "  - " << cargas[i]->getNombre()
                 << " (" << cargas[i]->getPotencia() << " kW)" << endl;
        }
    }

    // Opcion 2: Evalua que haria cada carga ante una lectura puntual (sin alterar estadisticas)
    void evaluar(int hora, float precio, float nivel) {
        cout << fixed << setprecision(1);
        cout << "\nEvaluacion para Hora: " << hora << " h | Precio: $" << precio
             << " COP/kWh | Embalses: " << nivel << " %" << endl;

        if (nivel < NIVEL_ALERTA_EMBALSES) {
            cout << "  [ALERTA REGLA 2] Riesgo de racionamiento (embalses < "
                 << NIVEL_ALERTA_EMBALSES << " %): solo funciona carga critica." << endl;
        }

        // Paso 1: Cada carga decide polimorficamente (Reglas 1 a 5)
        float potenciaSolicitada = 0.0;
        bool quiereEncender[MAX_CARGAS];
        for (int i = 0; i < numCargas; i++) {
            quiereEncender[i] = cargas[i]->debeEncender(hora, precio, nivel);
            if (quiereEncender[i]) {
                potenciaSolicitada += cargas[i]->getPotencia();
            }
        }

        // Paso 2: Si supera potencia contratada, se apaga la aplazable de mayor potencia (Regla 6)
        if (potenciaSolicitada > potenciaContratada) {
            int indiceMayor = -1;
            float mayorPotencia = 0.0;
            for (int i = 0; i < numCargas; i++) {
                if (quiereEncender[i] && cargas[i]->esAplazable()) {
                    if (cargas[i]->getPotencia() > mayorPotencia) {
                        mayorPotencia = cargas[i]->getPotencia();
                        indiceMayor = i;
                    }
                }
            }
            if (indiceMayor != -1) {
                cout << "  [ALERTA REGLA 6] Potencia (" << potenciaSolicitada
                     << " kW) > contratada (" << potenciaContratada
                     << " kW) -> Se apaga: " << cargas[indiceMayor]->getNombre() << endl;
                quiereEncender[indiceMayor] = false;
            }
        }

        // Paso 3: Muestra la decision final para cada carga
        for (int i = 0; i < numCargas; i++) {
            cout << "  " << setw(28) << left << cargas[i]->getNombre() << right
                 << (quiereEncender[i] ? "ENCENDER" : "APAGAR / APLAZAR") << endl;
        }
    }

    // Simula la semana completa (7 dias x 24 horas = 168 horas) con matriz real de XM
    void simularSemana() {
        // Reinicia el medidor, las cargas y la matriz de costos
        medidor.reiniciar();
        for (int i = 0; i < numCargas; i++) {
            cargas[i]->reiniciar();
            diasCumplidos[i] = 0;
        }
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                costos[d][h] = 0.0;
            }
        }
        horasSimuladas = 0;
        fallas = 0;

        // Potencia total del escenario SIN gestor (las 3 cargas encendidas todo el tiempo)
        float potenciaSinGestor = 0.0;
        for (int i = 0; i < numCargas; i++) {
            potenciaSinGestor += cargas[i]->getPotencia();
        }

        cout << fixed << setprecision(0);
        cout << "\n--- SIMULACION SEMANAL (7 DIAS x 24 HORAS): " << nombre << " ---" << endl;

        // Dos for anidados: d recorre los 7 dias (filas) y h las 24 horas (columnas)
        for (int d = 0; d < DIAS_SEMANA; d++) {
            int horasDia[MAX_CARGAS] = {0}; // Horas trabajadas por cada carga en el dia d

            for (int h = 0; h < HORAS_DIA; h++) {
                // Asociacion: consulta a Mercado el precio real de la matriz [d][h]
                float precio = mercado->precio(d, h);
                float nivel = mercado->nivelEmbalses(h);

                // break: Emergencia de racionamiento si precio > 1500 Y embalses < 40 %
                // Detiene la simulacion del dia d y pasa al siguiente dia
                if (precio > PRECIO_EMERGENCIA && nivel < NIVEL_ALERTA_EMBALSES) {
                    cout << "  [" << DIAS[d] << " " << h << "h] EMERGENCIA (Precio $" << precio
                         << ", Embalses " << nivel << "%): se detiene el dia (break)." << endl;
                    break;
                }

                horasSimuladas++;

                // continue: Falla de lectura del sensor (1 de cada 20 veces)
            // En caso de falla, esa hora SOLO funciona la carga critica
            if (rand() % FALLA_CADA == 0) {
                float kwhCritica = 0.0;
                float costoCritica = 0.0;
                for (int i = 0; i < numCargas; i++) {
                    if (!cargas[i]->esAplazable()) {
                        cargas[i]->encender();
                        horasDia[i]++;
                        kwhCritica += cargas[i]->getPotencia();
                        costoCritica += cargas[i]->costoHora(precio);
                    } else {
                        cargas[i]->apagar();
                    }
                }
                costos[d][h] = costoCritica;
                medidor.registrarHora(kwhCritica, potenciaSinGestor, precio);
                fallas++;
                cout << "  [" << DIAS[d] << " " << h << "h] Falla de lectura (Embalses "
                     << nivel << "%): solo opera carga critica (continue)." << endl;
                continue;
            }

            // Operacion normal CON gestor:
                // 1. Cada carga aplica su regla polimorfica (Reglas 1 a 5)
                for (int i = 0; i < numCargas; i++) {
                    if (cargas[i]->debeEncender(h, precio, nivel)) {
                        cargas[i]->encender();
                    } else {
                        cargas[i]->apagar();
                    }
                }

                // 2. Verifica potencia contratada y apaga la aplazable mayor si excede 10 kW (Regla 6)
                verificarPotencia(false);

                // 3. Calcula kWh y costo real de esta hora con gestor y lo guarda en costos[d][h]
                float kwhHora = 0.0;
                float costoHora = 0.0;
                for (int i = 0; i < numCargas; i++) {
                    if (cargas[i]->estaEncendida()) {
                        horasDia[i]++;
                        kwhHora += cargas[i]->getPotencia();
                        costoHora += cargas[i]->costoHora(precio);
                    }
                }
                costos[d][h] = costoHora;

                // 4. Registra en el Medidor (composicion) los datos con y sin gestor
                medidor.registrarHora(kwhHora, potenciaSinGestor, precio);
            }

            // Al terminar el dia d, verifica si cada carga aplazable cumplio sus horas minimas diarias
            for (int i = 0; i < numCargas; i++) {
                if (cargas[i]->esAplazable()) {
                    CargaAplazable* aplazable = static_cast<CargaAplazable*>(cargas[i]);
                    if (horasDia[i] >= aplazable->getHorasMinimas()) {
                        diasCumplidos[i]++;
                    }
                }
            }
        }

        semanaSimulada = true;
        cout << "Semana simulada: " << horasSimuladas << " de " << (DIAS_SEMANA * HORAS_DIA)
             << " horas | Fallas de lectura: " << fallas << endl;
        cout << "Seleccione la opcion de reporte semanal para ver el analisis completo." << endl;
    }

    // Muestra la matriz completa costos[7][24] (7 dias x 24 horas)
    void mostrarMatrizCostos() {
        if (!semanaSimulada) {
            cout << "\nPrimero debe simular la semana completa." << endl;
            return;
        }

        cout << "\nMATRIZ DE COSTOS CON GESTOR (COP) - " << nombre << endl;
        cout << setw(10) << "Dia";
        for (int h = 0; h < HORAS_DIA; h += 2) {
            cout << setw(6) << h;
        }
        cout << endl;
        linea(10 + 6 * 12);

        cout << fixed << setprecision(0);
        for (int d = 0; d < DIAS_SEMANA; d++) {
            cout << setw(10) << DIAS[d];
            for (int h = 0; h < HORAS_DIA; h += 2) {
                cout << setw(6) << costos[d][h];
            }
            cout << endl;
        }
        linea(10 + 6 * 12);
    }

    // Reporte semanal completo: usa sumar (1D y 2D), promedio, diaMasCaro, horaMasCara y linea
    void reporteSemana() {
        if (!semanaSimulada) {
            cout << "\nPrimero debe simular la semana completa." << endl;
            return;
        }

        float totalPorDia[DIAS_SEMANA];

        cout << endl;
        linea(62, '=');
        cout << "REPORTE SEMANAL - " << nombre << " (Resp: " << responsable << ")" << endl;
        linea(62, '=');
        cout << "Horas simuladas: " << horasSimuladas << " de " << (DIAS_SEMANA * HORAS_DIA)
             << " | Fallas de lectura: " << fallas << endl;
        linea(62);

        // Tabla de costos diarios usando sumar() en su version 1D
        cout << setw(12) << "Dia" << setw(22) << "Costo Con Gestor" << setw(24) << "Promedio Horario" << endl;
        linea(62);
        cout << fixed << setprecision(0);
        for (int d = 0; d < DIAS_SEMANA; d++) {
            totalPorDia[d] = sumar(costos[d], HORAS_DIA); // Sobrecarga 1D
            float promDia = promedio(totalPorDia[d], HORAS_DIA);
            cout << setw(12) << DIAS[d]
                 << " $" << setw(18) << totalPorDia[d] << " COP"
                 << " $" << setw(18) << promDia << " COP/h" << endl;
        }
        linea(62);

        // Total semanal usando sumar() en su version 2D y proyeccion mensual
        float totalSemanaCon = sumar(costos, DIAS_SEMANA, HORAS_DIA); // Sobrecarga 2D
        float promedioDiario = promedio(totalSemanaCon, DIAS_SEMANA);
        float proyeccionMensual = totalSemanaCon * SEMANAS_MES;

        // Dia mas caro y hora mas cara de toda la semana
        int idxDiaCaro = diaMasCaro(totalPorDia, DIAS_SEMANA);
        int diaDelPico = 0;
        int idxHoraCara = horaMasCara(costos, DIAS_SEMANA, HORAS_DIA, diaDelPico);

        cout << "Total semana (con gestor):   $" << totalSemanaCon << " COP" << endl;
        cout << "Promedio diario:             $" << promedioDiario << " COP/dia" << endl;
        cout << "Proyeccion mensual (4 sem):  $" << proyeccionMensual << " COP/mes" << endl;
        cout << "Dia mas caro de la semana:   " << DIAS[idxDiaCaro]
             << " ($" << totalPorDia[idxDiaCaro] << " COP)" << endl;
        cout << "Hora mas cara de la semana:  " << DIAS[diaDelPico] << " a las " << idxHoraCara
             << ":00 h ($" << costos[diaDelPico][idxHoraCara] << " COP)" << endl;

        // Uso semanal por carga y verificacion de horas minimas semanales (horasMinimas * 7)
        linea(62);
        cout << "Desempeno de Cargas en la Semana:" << endl;
        bool produccionIncompleta = false;

        for (int i = 0; i < numCargas; i++) {
            float kwhCarga = cargas[i]->getHorasUso() * cargas[i]->getPotencia();
            cout << "  - " << setw(28) << left << cargas[i]->getNombre() << right
                 << setw(3) << cargas[i]->getHorasUso() << " h | "
                 << fixed << setprecision(1) << setw(6) << kwhCarga << " kWh";

            if (cargas[i]->esAplazable()) {
                CargaAplazable* aplazable = static_cast<CargaAplazable*>(cargas[i]);
                cout << " | Dias cumplidos: " << diasCumplidos[i] << " de " << DIAS_SEMANA
                     << " (min " << aplazable->getHorasMinimas() << " h/dia)";
                if (diasCumplidos[i] < DIAS_SEMANA) {
                    produccionIncompleta = true;
                }
            }
            cout << endl;
        }

        if (produccionIncompleta) {
            cout << "\n  [!] ALERTA: produccion incompleta (no se cumplieron todos los dias de la semana)." << endl;
        } else {
            cout << "\n  [OK] Produccion semanal completada dentro de las horas minimas." << endl;
        }

        // Comparativa energetica y economica desde el Medidor (Composicion)
        linea(62);
        cout << "Comparativa Energetica y Economica (Medidor):" << endl;
        cout << fixed << setprecision(1);
        cout << "  Consumo con gestor:  " << medidor.getKwhCon() << " kWh" << endl;
        cout << "  Consumo sin gestor:  " << medidor.getKwhSin() << " kWh" << endl;
        cout << fixed << setprecision(0);
        cout << "  Costo con gestor:   $" << medidor.getCostoCon() << " COP" << endl;
        cout << "  Costo sin gestor:   $" << medidor.getCostoSin() << " COP" << endl;
        cout << "  Ahorro semanal:     $" << medidor.calcularAhorroPesos() << " COP ("
             << fixed << setprecision(1) << medidor.calcularAhorroPorcentaje() << " %)" << endl;
        linea(62, '=');
    }
};