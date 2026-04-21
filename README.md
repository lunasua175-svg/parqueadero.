# Sistema de Gestión de Parqueadero

Sistema de gestión de parqueadero en consola desarrollado en C++20. Permite registrar entradas y salidas de vehículos, visualizar el mapa del parqueadero en tiempo real y controlar la caja de ingresos.

---

## Requisitos

- Compilador C++20 (MSVC, MinGW o equivalente)
- CMake 4.2 o superior
- Sistema operativo **Windows** (usa `windows.h` para colores en consola)

---

## Compilación

```bash
cmake -B build
cmake --build build
```

El ejecutable se genera como `parqueadero.exe` dentro de la carpeta `build/`.

---

## Estructura del proyecto

```
parqueadero/
├── CMakeLists.txt   # Configuración de CMake
├── parqueadero.h    # Cabecera global: structs, constantes y declaraciones
├── main.cpp         # Punto de entrada
├── sistema.cpp      # Menú, colores y ciclo principal
├── mapa.cpp         # Inicialización y renderizado del mapa
└── vehiculos.cpp    # Lógica de vehículos, pagos y estadísticas
```

---

## Funcionamiento

Al iniciar, el programa construye un mapa de **16×16** celdas con los siguientes tipos de celda:

| Símbolo | Significado  |
|---------|--------------|
| `I`     | Entrada      |
| `S`     | Salida       |
| `###`   | Pared        |
| ` . `   | Vía          |
| ` E `   | Espacio libre |
| `abc`   | Espacio ocupado (muestra las últimas 3 letras de la placa) |
| ` X `   | Inaccesible  |

El mapa se actualiza en pantalla con cada operación.

---

## Menú de opciones

```
1. Registrar ingreso   — Asigna un espacio libre al vehículo ingresado
2. Registrar salida    — Calcula el cobro y libera el espacio
3. Ver disponibilidad  — Muestra espacios libres, ocupados y porcentaje de ocupación
4. Consultar vehículo  — Busca un vehículo por placa y muestra cuánto llevaría pagado
5. Ver caja            — Total de ingresos, entradas y salidas del día
0. Salir
```

---

## Tarifa

La tarifa está definida como constante en `parqueadero.h`:

```cpp
const double TARIFA_MINUTO = 100.0; // pesos por minuto
```

Se cobra un **mínimo de 1 minuto**. El cobro se calcula al registrar la salida con `calcularPago()`.

---

## Detalles técnicos

- Los espacios de parqueo se almacenan en un arreglo global `espacios[MAX_ESPACIOS]` (máximo 200).
- La hora de entrada se registra con `time(0)` y el tiempo transcurrido se calcula con `difftime()`.
- Los ingresos de la caja se pasan por **puntero** (`double*`) entre funciones para reflejar los cambios globalmente.
- Los espacios ocupados se marcan en el arreglo y en la matriz del mapa (`'O'`); al liberar se restauran a `'E'`.
- Los colores de consola se manejan con `SetConsoleTextAttribute` de la API de Windows.

---

## Limitaciones conocidas

- Solo funciona en Windows por el uso de `windows.h` y `system("cls")`.
- No persiste datos entre sesiones (no hay guardado en archivo).
- La asignación de espacio es secuencial (primer espacio libre encontrado), sin optimización por proximidad.
