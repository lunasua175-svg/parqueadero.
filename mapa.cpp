#include "parqueadero.h"

// aqui defino los globales del arreglo de espacios
Espacio espacios[MAX_ESPACIOS];
int totalEspacios = 0;

// arma el mapa con paredes, vias, entrada, salida y parqueos
void inicializarMapa(char mapa[FILAS][COLUMNAS]) {
    // primero lleno todo de pared
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            mapa[i][j] = 'P';
        }
    }

    // el interior lo pongo como via
    for (int i = 1; i < FILAS - 1; i++) {
        for (int j = 1; j < COLUMNAS - 1; j++) {
            mapa[i][j] = 'V';
        }
    }

    // entrada y salida arriba
    mapa[0][2]  = 'I';
    mapa[0][13] = 'S';

    // pongo parqueos en filas y columnas especificas
    // las filas/columnas que no aparecen aqui quedan como via
    // asi cada parqueo tiene una via al lado
    int filasP[8]  = {2, 3, 5, 6, 8, 9, 11, 12};
    int colsP[10]  = {2, 3, 4, 5, 7, 8, 9, 10, 12, 13};

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 10; j++) {
            mapa[filasP[i]][colsP[j]] = 'E';
        }
    }

    // unos espacios quedan inaccesibles (realismo)
    mapa[3][3]  = 'N';
    mapa[6][8]  = 'N';
    mapa[9][4]  = 'N';
    mapa[12][9] = 'N';
}

// recorre el mapa y guarda cada 'E' en el arreglo de espacios
void registrarEspaciosEnLista(char mapa[FILAS][COLUMNAS]) {
    totalEspacios = 0;
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (mapa[i][j] == 'E') {
                espacios[totalEspacios].fila = i;
                espacios[totalEspacios].columna = j;
                espacios[totalEspacios].ocupado = false;
                espacios[totalEspacios].placa = "";
                totalEspacios++;
            }
        }
    }
}

// devuelve los ultimos 3 caracteres de la placa (para mostrar en el mapa)
string placaCorta(string placa) {
    if (placa.length() <= 3) {
        while (placa.length() < 3) placa = placa + " ";
        return placa;
    }
    return placa.substr(placa.length() - 3, 3);
}

// busca a que espacio corresponde una celda (fila, columna)
int indiceEspacioEnCelda(int f, int c) {
    for (int i = 0; i < totalEspacios; i++) {
        if (espacios[i].fila == f && espacios[i].columna == c) {
            return i;
        }
    }
    return -1;
}

// dibuja el mapa en la consola con colores
void mostrarMapa(char mapa[FILAS][COLUMNAS]) {
    ponerColor(15);
    cout << endl;
    cout << "         MAPA DEL PARQUEADERO" << endl << endl;

    // encabezado con numeros de columna
    cout << "      ";
    for (int j = 0; j < COLUMNAS; j++) {
        if (j < 10) cout << " " << j << " ";
        else        cout << " " << j;
    }
    cout << endl;

    for (int i = 0; i < FILAS; i++) {
        ponerColor(15);
        if (i < 10) cout << "  " << i << "   ";
        else        cout << "  " << i << "  ";

        for (int j = 0; j < COLUMNAS; j++) {
            char t = mapa[i][j];

            if (t == 'P') {
                ponerColor(79);   // rojo = pared
                cout << "###";
            } else if (t == 'V') {
                ponerColor(112);  // gris = via
                cout << " . ";
            } else if (t == 'E') {
                ponerColor(224);  // amarillo = libre
                cout << " E ";
            } else if (t == 'O') {
                ponerColor(192);  // rojo claro = ocupado
                int idx = indiceEspacioEnCelda(i, j);
                if (idx != -1) cout << placaCorta(espacios[idx].placa);
                else           cout << " O ";
            } else if (t == 'N') {
                ponerColor(135);  // gris oscuro = inaccesible
                cout << " X ";
            } else if (t == 'I') {
                ponerColor(47);   // verde = entrada
                cout << " I ";
            } else if (t == 'S') {
                ponerColor(63);   // cyan = salida
                cout << " S ";
            }
        }
        ponerColor(15);
        cout << endl;
    }

    // leyenda
    cout << endl;
    cout << "  Leyenda:  ";
    ponerColor(47);  cout << " I ";  ponerColor(15); cout << " Entrada    ";
    ponerColor(63);  cout << " S ";  ponerColor(15); cout << " Salida     ";
    ponerColor(79);  cout << "###";  ponerColor(15); cout << " Pared" << endl;
    cout << "            ";
    ponerColor(112); cout << " . ";  ponerColor(15); cout << " Via        ";
    ponerColor(224); cout << " E ";  ponerColor(15); cout << " Libre      ";
    ponerColor(192); cout << "abc";  ponerColor(15); cout << " Ocupado" << endl;
    cout << "            ";
    ponerColor(135); cout << " X ";  ponerColor(15); cout << " Inaccesible" << endl;
    cout << endl;
}
