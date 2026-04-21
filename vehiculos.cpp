#include "parqueadero.h"

// contadores de entradas y salidas
int totalEntradas = 0;
int totalSalidas = 0;

// busca el primer espacio que no este ocupado
int buscarEspacioLibre() {
    for (int i = 0; i < totalEspacios; i++) {
        if (!espacios[i].ocupado) return i;
    }
    return -1; // no hay
}

// busca un carro por su placa
int buscarPorPlaca(string placa) {
    for (int i = 0; i < totalEspacios; i++) {
        if (espacios[i].ocupado && espacios[i].placa == placa) return i;
    }
    return -1;
}

// ocupa un espacio (uso de puntero a la estructura)
void ocuparEspacio(Espacio *e, string placa) {
    e->ocupado = true;
    e->placa = placa;
    e->horaEntrada = time(0); // tiempo del sistema
}

// libera un espacio (tambien con puntero)
void liberarEspacio(Espacio *e) {
    e->ocupado = false;
    e->placa = "";
}

// calcula cuanto debe pagar el cliente
double calcularPago(time_t entrada, time_t salida) {
    double segs = difftime(salida, entrada);
    double mins = segs / 60.0;
    if (mins < 1.0) mins = 1.0; // minimo 1 minuto
    return mins * TARIFA_MINUTO;
}

// registra un carro que entra
void registrarIngreso(char mapa[FILAS][COLUMNAS]) {
    string placa;
    ponerColor(15);
    cout << endl << "--- Registrar ingreso ---" << endl;
    cout << "Placa (sin espacios): ";
    cin >> placa;

    // revisar que no este ya adentro
    if (buscarPorPlaca(placa) != -1) {
        cout << endl << ">> ese carro ya esta adentro" << endl;
        pausar();
        return;
    }

    int pos = buscarEspacioLibre();
    if (pos == -1) {
        cout << endl << ">> parqueadero lleno" << endl;
        pausar();
        return;
    }

    // paso la direccion del espacio a la funcion (puntero)
    ocuparEspacio(&espacios[pos], placa);

    int f = espacios[pos].fila;
    int c = espacios[pos].columna;
    mapa[f][c] = 'O'; // cambio el mapa

    totalEntradas++;

    cout << endl << ">> registrado" << endl;
    cout << "   placa:    " << placa << endl;
    cout << "   posicion: (" << f << ", " << c << ")" << endl;
    cout << "   entrada:  " << ctime(&espacios[pos].horaEntrada);
    pausar();
}

// registra salida y cobra
// uso puntero double* para ir sumando a la caja
void registrarSalida(char mapa[FILAS][COLUMNAS], double *ingresos) {
    string placa;
    ponerColor(15);
    cout << endl << "--- Registrar salida ---" << endl;
    cout << "Placa: ";
    cin >> placa;

    int pos = buscarPorPlaca(placa);
    if (pos == -1) {
        cout << endl << ">> no encontre ese carro" << endl;
        pausar();
        return;
    }

    time_t ahora = time(0);
    double segs = difftime(ahora, espacios[pos].horaEntrada);
    double mins = segs / 60.0;
    double pago = calcularPago(espacios[pos].horaEntrada, ahora);

    // factura
    cout << endl << "======= FACTURA =======" << endl;
    cout << "  placa:         " << placa << endl;
    cout << "  posicion:      (" << espacios[pos].fila << ", " << espacios[pos].columna << ")" << endl;
    cout << "  hora entrada:  " << ctime(&espacios[pos].horaEntrada);
    cout << "  hora salida:   " << ctime(&ahora);
    cout << "  tiempo (min):  " << mins << endl;
    cout << "  total a pagar: $" << pago << endl;
    cout << "=======================" << endl;

    int f = espacios[pos].fila;
    int c = espacios[pos].columna;
    liberarEspacio(&espacios[pos]);
    mapa[f][c] = 'E'; // vuelve a estar libre

    // sumo a la caja por medio del puntero
    *ingresos = *ingresos + pago;

    totalSalidas++;

    cout << endl << ">> espacio libre otra vez" << endl;
    pausar();
}

// muestra cuantos espacios libres y ocupados hay
void mostrarDisponibilidad() {
    int ocupados = 0;
    int libres = 0;

    for (int i = 0; i < totalEspacios; i++) {
        if (espacios[i].ocupado) ocupados++;
        else                     libres++;
    }

    int porc = 0;
    if (totalEspacios > 0) porc = (ocupados * 100) / totalEspacios;

    ponerColor(15);
    cout << endl << "------ DISPONIBILIDAD ------" << endl;
    cout << "  total:     " << totalEspacios << endl;
    cout << "  libres:    " << libres << endl;
    cout << "  ocupados:  " << ocupados << endl;
    cout << "  ocupacion: " << porc << " %" << endl;
    cout << "----------------------------" << endl;

    if (ocupados > 0) {
        cout << endl << "Carros dentro:" << endl;
        for (int i = 0; i < totalEspacios; i++) {
            if (espacios[i].ocupado) {
                cout << "  - " << espacios[i].placa;
                cout << " en (" << espacios[i].fila << "," << espacios[i].columna << ")";
                cout << "  entro: " << ctime(&espacios[i].horaEntrada);
            }
        }
    } else {
        cout << endl << "  (no hay carros ahora)" << endl;
    }
    pausar();
}

// consulta un vehiculo por placa
void consultarVehiculo() {
    string placa;
    ponerColor(15);
    cout << endl << "--- Consultar vehiculo ---" << endl;
    cout << "Placa: ";
    cin >> placa;

    int pos = buscarPorPlaca(placa);
    if (pos == -1) {
        cout << endl << ">> " << placa << " no esta dentro" << endl;
    } else {
        time_t ahora = time(0);
        double mins = difftime(ahora, espacios[pos].horaEntrada) / 60.0;
        double cobro = calcularPago(espacios[pos].horaEntrada, ahora);

        cout << endl;
        cout << "  placa:           " << espacios[pos].placa << endl;
        cout << "  posicion:        (" << espacios[pos].fila << ", " << espacios[pos].columna << ")" << endl;
        cout << "  hora entrada:    " << ctime(&espacios[pos].horaEntrada);
        cout << "  minutos dentro:  " << mins << endl;
        cout << "  pagaria ahora:   $" << cobro << endl;
    }
    pausar();
}

// muestra la caja (usa puntero para leer el total)
void mostrarIngresos(double *ingresos) {
    ponerColor(15);
    cout << endl;
    cout << "-------- CAJA --------" << endl;
    cout << "  entradas:   " << totalEntradas << endl;
    cout << "  salidas:    " << totalSalidas << endl;
    cout << "  total caja: $" << *ingresos << endl;
    cout << "----------------------" << endl;
    pausar();
}
