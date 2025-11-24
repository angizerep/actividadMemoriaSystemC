// memoria.h
#ifndef MEMORIA_H
#define MEMORIA_H

#include <systemc.h>

SC_MODULE(Memoria) {
    // Puertos
    sc_in<bool> clk;
    sc_in<bool> enable;
    sc_in<bool> write;                 // 1=escritura, 0=lectura
    sc_in<sc_uint<8>> address;         // 8 bits -> 0..255
    sc_in<sc_uint<8>> data_in;
    sc_out<sc_uint<8>> data_out;

    // Memoria interna
    sc_uint<8> mem[256];

    void mem_process() {
        if (enable.read()) {
            sc_uint<8> addr = address.read();

            if (write.read()) {
                // Escritura sincrónica
                mem[addr] = data_in.read();
            } else {
                // Lectura sincrónica
                data_out.write(mem[addr]);
            }
        } 
        // Si enable=0, opcionalmente puedes mantener salida o poner 0
        else {
            data_out.write(0);
        }
    }

    SC_CTOR(Memoria) {
        // Inicializa memoria a 0 (buena práctica)
        for (int i = 0; i < 256; i++) mem[i] = 0;

        SC_METHOD(mem_process);
        sensitive << clk.pos();  // flanco positivo
        dont_initialize();       // evita ejecución al tiempo 0
    }
};

#endif
