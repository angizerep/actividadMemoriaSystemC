// memoria_tb.cpp
#include <systemc.h>
#include "memoria.h"

int sc_main(int argc, char* argv[]) {

    // Señales
    sc_signal<bool> enable;
    sc_signal<bool> write;
    sc_signal<sc_uint<8>> address;
    sc_signal<sc_uint<8>> data_in;
    sc_signal<sc_uint<8>> data_out;

    sc_clock clk("clk", 10, SC_NS); // periodo 10ns

    // Instancia del módulo
    Memoria mem("Memoria");
    mem.clk(clk);
    mem.enable(enable);
    mem.write(write);
    mem.address(address);
    mem.data_in(data_in);
    mem.data_out(data_out);

    // --- Simulación ---
    enable = 0;
    write = 0;
    address = 0;
    data_in = 0;

    sc_start(5, SC_NS); // medio ciclo para arrancar estable

    // 1) Escrituras
    enable = 1;
    write = 1;

    address = 0x10; data_in = 0xAA;  // 170 decimal
    sc_start(10, SC_NS);           // un flanco de clk

    address = 0x20; data_in = 0x55;  // 85 decimal
    sc_start(10, SC_NS);

    address = 0x30; data_in = 0xF0;  // 240 decimal
    sc_start(10, SC_NS);

    // 2) Lecturas
    write = 0;

    address = 0x10;
    sc_start(10, SC_NS);
    std::cout << "Read [0x10] = 0x" << std::hex << data_out.read() << std::endl;

    address = 0x20;
    sc_start(10, SC_NS);
    std::cout << "Read [0x20] = 0x" << std::hex << data_out.read() << std::endl;

    address = 0x30;
    sc_start(10, SC_NS);
    std::cout << "Read [0x30] = 0x" << std::hex << data_out.read() << std::endl;

    sc_stop();
    return 0;
}
