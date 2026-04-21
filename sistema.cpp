#include "parqueadero.h"

// cambia el color de la consola (windows)
void ponerColor(int codigo) {
    HANDLE c = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(c, codigo);
}

// espera que el usuario presione enter
void pausar() {
    cout << endl << "Presione ENTER para continuar...";
    cin.ignore();
    cin.get();
}

// menu principal
void mostrarMenu() {
    ponerColor(15);
    cout << endl << "======= MENU =======" << endl;
    cout << "  1. Registrar ingreso" << endl;
    cout << "  2. Registrar salida" << endl;
    cout << "  3. Ver disponibilidad" << endl;
    cout << "  4. Consultar vehiculo" << endl;
    cout << "  5. Ver caja" << endl;
    cout << "  0. Salir" << endl;
    cout << "====================" << endl;
    cout << "  Opcion: ";
}

// pantalla de bienvenida
void mostrarBienvenida() {
    system("cls");
    ponerColor(15);
    cout << endl;
    cout << "  =========================================" << endl;
    cout << "      Sistema de gestion de parqueadero" << endl;
    cout << "            Parcial corte 2" << endl;
    cout << "  =========================================" << endl;
    cout << endl;
    cout << "  Tarifa: $" << TARIFA_MINUTO << " por minuto" << endl;
    cout << endl;
    pausar();
}

// bucle principal del sistema
// recibe la caja por puntero para poder modificarla
void ejecutarSistema(char mapa[FILAS][COLUMNAS], double *ingresos) {
    int op = -1;
    while (op != 0) {
        system("cls");
        mostrarMapa(mapa);
        mostrarMenu();
        cin >> op;

        if      (op == 1) registrarIngreso(mapa);
        else if (op == 2) registrarSalida(mapa, ingresos);
        else if (op == 3) mostrarDisponibilidad();
        else if (op == 4) consultarVehiculo();
        else if (op == 5) mostrarIngresos(ingresos);
        else if (op == 0) cout << endl << "Saliendo..." << endl;
        else {
            cout << endl << ">> opcion invalida" << endl;
            pausar();
        }
    }
}

// arranca todo el programa
void iniciarPrograma() {
    char mapa[FILAS][COLUMNAS];
    double caja = 0.0;

    mostrarBienvenida();
    inicializarMapa(mapa);
    registrarEspaciosEnLista(mapa);
    ejecutarSistema(mapa, &caja); // paso la caja por puntero
}
