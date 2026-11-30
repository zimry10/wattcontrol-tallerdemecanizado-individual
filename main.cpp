// =============================================================
// 9. FUNCION PRINCIPAL (main) - Evidencia de Aprendizaje 3
//    Valida nombre del negocio y responsable (string), crea
//    las instancias del Taller de Mecanizado y ejecuta el menu
//    semanal (7 dias x 24 horas).
// =============================================================
#include "cargacritica.h"
#include "cargaaplazable.h"
#include "negocio.h"

int main() {
    // Inicializa la semilla aleatoria
    srand(SEMILLA);

    // 1. Validacion de cadenas (string) con getline, empty(), length() y at()
    string nombreNegocio;
    string nombreResponsable;

    cout << "============================================================" << endl;
    cout << "       WATTCONTROL - GESTOR INTELIGENTE DE ENERGIA (EA3)    " << endl;
    cout << "============================================================" << endl;

    do {
        cout << "Ingrese el nombre del negocio (ej. Taller de Mecanizado): ";
        getline(cin, nombreNegocio);
        if (nombreNegocioInvalido(nombreNegocio)) {
            cout << "  [Error] El nombre del negocio no puede estar vacio ni tener menos de "
                 << LONGITUD_MIN_TEXTO << " caracteres." << endl;
        }
    } while (nombreNegocioInvalido(nombreNegocio));

    do {
        cout << "Ingrese el nombre del responsable: ";
        getline(cin, nombreResponsable);
        if (nombreResponsableInvalido(nombreResponsable)) {
            cout << "  [Error] El responsable debe tener minimo " << LONGITUD_MIN_TEXTO
                 << " caracteres y no puede contener numeros." << endl;
        }
    } while (nombreResponsableInvalido(nombreResponsable));

    // 2. Asociacion: el Mercado existe de manera independiente al Negocio
    Mercado mercado;

    // 3. Agregacion: las cargas se crean afuera y luego se agregan al Negocio
    CargaCritica iluminacionPC("Iluminacion y computadores", POTENCIA_CRITICA);
    CargaAplazable tornoCNC("Torno CNC", POTENCIA_TORNO, HORAS_MIN_TORNO);
    CargaAplazable compresor("Compresor", POTENCIA_COMPRESOR, HORAS_MIN_COMPRESOR);

    // 4. Se instancia el Negocio (crea internamente su Medidor por Composicion)
    Negocio taller(nombreNegocio, nombreResponsable, POTENCIA_CONTRATADA, &mercado);
    taller.agregarCarga(&iluminacionPC);
    taller.agregarCarga(&tornoCNC);
    taller.agregarCarga(&compresor);

    cout << endl;
    taller.mostrar();

    // Variables para la lectura manual puntual (inician con valores validos)
    int hora = 10;
    float precio = 500.0;
    float nivelEmbalses = 65.0;
    int opcion;

    // 5. Menu principal con do-while y switch
    do {
        cout << "\n===== WattControl - " << nombreNegocio << " =====" << endl;
        cout << "1. Ingresar lectura manual puntual (hora, precio, embalses)" << endl;
        cout << "2. Evaluar decision de cada carga con lectura manual" << endl;
        cout << "3. Simular semana completa (7 dias x 24 h - Datos XM)" << endl;
        cout << "4. Ver matriz de costos semanales (7 x 24)" << endl;
        cout << "5. Ver reporte semanal completo y proyeccion mensual" << endl;
        cout << "0. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            // Validacion de hora (0 a 23)
            do {
                cout << "Hora (" << HORA_MIN << " a " << HORA_MAX << "): ";
                cin >> hora;
                if (hora < HORA_MIN || hora > HORA_MAX) {
                    cout << "  Error: la hora debe estar entre " << HORA_MIN
                         << " y " << HORA_MAX << "." << endl;
                }
            } while (hora < HORA_MIN || hora > HORA_MAX);

            // Validacion de precio (> 0)
            do {
                cout << "Precio de bolsa (COP/kWh > " << PRECIO_MIN_VALIDO << "): ";
                cin >> precio;
                if (precio <= PRECIO_MIN_VALIDO) {
                    cout << "  Error: el precio debe ser mayor que "
                         << PRECIO_MIN_VALIDO << "." << endl;
                }
            } while (precio <= PRECIO_MIN_VALIDO);

            // Validacion de nivel de embalses (0 a 100 %)
            do {
                cout << "Nivel de embalses (" << NIVEL_MIN << " a " << NIVEL_MAX << " %): ";
                cin >> nivelEmbalses;
                if (nivelEmbalses < NIVEL_MIN || nivelEmbalses > NIVEL_MAX) {
                    cout << "  Error: el nivel de embalses debe estar entre "
                         << NIVEL_MIN << " % y " << NIVEL_MAX << " %." << endl;
                }
            } while (nivelEmbalses < NIVEL_MIN || nivelEmbalses > NIVEL_MAX);

            cout << "Lectura manual guardada correctamente." << endl;
            break;

        case 2:
            taller.evaluar(hora, precio, nivelEmbalses);
            break;

        case 3:
            taller.simularSemana();
            break;

        case 4:
            taller.mostrarMatrizCostos();
            break;

        case 5:
            taller.reporteSemana();
            break;

        case 0:
            cout << "Saliendo de WattControl. Hasta luego." << endl;
            break;

        default:
            cout << "Opcion invalida. Intente nuevamente." << endl;
            break;
        }

        if (opcion != 0) {
            cout << endl << "Presione Enter para continuar...";
            cin.ignore(1000, '\n');
            cin.get();
        }
    } while (opcion != 0);

    return 0;
}