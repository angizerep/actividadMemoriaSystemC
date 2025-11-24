# Actividad Práctica 4 – Simulación de una Memoria RAM en SystemC

## Descripción general
   En esta actividad se desarrolló y simuló un módulo de memoria RAM simple en SystemC.
   La memoria es de **8 bits de ancho y 256 posiciones**, capaz de realizar operaciones de **lectura y escritura sincrónicas al flanco positivo del reloj**, controladas por señales digitales. El comportamiento se valida mediante un testbench que escribe y lee valores en distintas direcciones, mostrando los resultados por consola.


## Objetivo general
   Desarrollar y simular un módulo de memoria en SystemC, comprendiendo su estructura interna, señales de control y la interacción con otros componentes digitales.


## Objetivos específicos cumplidos
1. **Modelar una memoria RAM simple utilizando SystemC.**  
   Se definió el módulo `Memoria` en el archivo `memoria.h`, con su estructura interna y puertos correspondientes.

2. **Implementar operaciones de lectura y escritura controladas por señales digitales.**  
   Dentro del proceso `mem_process()` se implementa:
   - Escritura cuando `write = 1`
   - Lectura cuando `write = 0`
   siempre que `enable = 1`.

3. **Aplicar sincronización por reloj y procesos sensibles (SC_METHOD o SC_THREAD).**  
   El módulo usa `SC_METHOD(mem_process)` sensible al **flanco positivo del reloj** con `sensitive << clk.pos()`, asegurando funcionamiento sincrónico.

4. **Verificar el comportamiento mediante un testbench de simulación.**  
   En `memoria_tb.cpp` se desarrolla un testbench en `sc_main` que controla señales y ejecuta escrituras/lecturas.

## Módulo de memoria (`memoria.h`)
El módulo `Memoria` representa una RAM con:

### Entradas
- `clk` : señal de reloj.
- `enable` : habilita el uso de la memoria.
- `write` : determina operación (1 = escritura, 0 = lectura).
- `address` : dirección de memoria de 8 bits (0 a 255).
- `data_in` : dato de entrada de 8 bits.

### Salida
- `data_out` : dato leído de 8 bits.

### Estructura interna
- Se usa un arreglo interno exactamente como exige el enunciado:  
  `sc_uint<8> mem[256];`

### Funcionamiento
- Todas las operaciones ocurren únicamente cuando `enable = 1`.
- En cada flanco positivo de `clk`:
  - Si `write = 1`, se escribe `data_in` en `mem[address]`.
  - Si `write = 0`, se lee `mem[address]` y se envía por `data_out`.
- Si `enable = 0`, se coloca `data_out = 0`.

## Testbench (`memoria_tb.cpp`)
El testbench realiza la validación solicitada:

1. Inicializa señales y crea el reloj con periodo de 10 ns.
2. **Escritura de 3 valores distintos en direcciones diferentes:**
   - Dirección `0x10` → dato `0xAA`
   - Dirección `0x20` → dato `0x55`
   - Dirección `0x30` → dato `0xF0`
3. **Lectura posterior de esas mismas direcciones**, imprimiendo el valor leído por consola.
4. Finaliza la simulación con `sc_stop()`.

## Compilación y ejecución

### Compilar
```bash
clang++ memoria_tb.cpp -std=c++17 \
 -I/opt/systemc/include \
 -L/opt/systemc/lib -lsystemc \
 -Wl,-rpath,/opt/systemc/lib \
 -o salida
```

### Ejecutar
```bash
./salida
```

### Salida esperada
Al ejecutar, se obtiene una salida similar a:

```
Read [0x10] = 0xaa
Read [0x20] = 0x55
Read [0x30] = 0xf0
Info: /OSCI/SystemC: Simulation stopped by user.
```

Lo cual confirma que la memoria guarda y retorna correctamente los valores escritos.

