#ifndef PARQUEADERO_H
#define PARQUEADERO_H

#include <iostream>
#include <string>
#include <ctime>
#include <windows.h>
using namespace std;

// tamaño del mapa (el enunciado pide minimo 16x16)
const int FILAS = 16;
const int COLUMNAS = 16;
const int MAX_ESPACIOS = 200;
const double TARIFA_MINUTO = 100.0; // pesos por minuto

// cada espacio de parqueo
struct Espacio {
    int fila;
    int columna;
    bool ocupado;
    string placa;
    time_t horaEntrada;
};

// variables que usan varios archivos
extern Espacio espacios[MAX_ESPACIOS];
extern int totalEspacios;
extern int totalEntradas;
extern int totalSalidas;

// sistema (colores, menu, etc)
void ponerColor(int codigo);
void pausar();
void mostrarMenu();
void mostrarBienvenida();
void ejecutarSistema(char mapa[FILAS][COLUMNAS], double *ingresos);
void iniciarPrograma();

// mapa
void inicializarMapa(char mapa[FILAS][COLUMNAS]);
void registrarEspaciosEnLista(char mapa[FILAS][COLUMNAS]);
void mostrarMapa(char mapa[FILAS][COLUMNAS]);
string placaCorta(string placa);
int indiceEspacioEnCelda(int f, int c);

// vehiculos
int buscarEspacioLibre();
int buscarPorPlaca(string placa);
void ocuparEspacio(Espacio *e, string placa);
void liberarEspacio(Espacio *e);
double calcularPago(time_t entrada, time_t salida);
void registrarIngreso(char mapa[FILAS][COLUMNAS]);
void registrarSalida(char mapa[FILAS][COLUMNAS], double *ingresos);
void mostrarDisponibilidad();
void consultarVehiculo();
void mostrarIngresos(double *ingresos);

#endif
