#include "cpu.hpp"


Ram* Cpu::ram = nullptr;
Nucleo* Cpu::nucleos[MAX];
std::thread *Cpu::activos[MAX];
IOManager Cpu::inputoutput;
bool Cpu::debug_ = false, Cpu::power = false, Cpu::uselecturequeue = true;

bool Cpu::pause(u8 id)
{
    if(!uselecturequeue) return true;
    if(coladeejecucion.front() != id) return true;
    return false;
}

void Cpu::handle(Nucleo &nucleo, bool &power)
{
    size_t clock = 0;
    while (!nucleo.regs.flags.get(Flags::id::AF) && power && !nucleo.regs.end_signal)
    {
        if(Cpu::pause(nucleo.id)) continue;
        if (nucleo.regs.flags.get(Flags::id::IF))
        {
            if (clock >= size_t(300000000))
            {
                // Nucleo::
                clock = 0;
                continue;
            }
        }
        else
            clock = 0;
        chrono::time_point t_clock = chrono::now();
        nucleo.next();
        clock += chrono::count<chrono::nanoseconds>(chrono::now() - t_clock);
        if(debug_)
        {
            std::cout << "Nucleo #" << int(nucleo.id) << " pide ejecucion de instruccion de depuracion." << std::endl;
            uselecturequeue = false;
            while (Cpu::command(&nucleo, clock));
            u8 i = coladeejecucion.front();
            coladeejecucion.pop();
            coladeejecucion.push(i);
            uselecturequeue = true;
        }
    }
    std::cout << "Nucleo #" << int(nucleo.id) << " termino su ejecucion." << std::endl << std::fflush;
}
