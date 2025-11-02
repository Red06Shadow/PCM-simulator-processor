#include <cpu/cpu.hpp>

int main(int args, const char *argv[])
{
    Cpu::configure(true, 1, {
        initialize_ram(INI_SETUP, {
            _u8I(Nucleo::Opcodes::addr8r8),\
            Nucleo::mdrcobtructor(Nucleo::MDR::_regsistes, Registers::id::AH, Registers::id::BH),\
            _u8I(Nucleo::Opcodes::pushi8),\
            0xFF,\
            _u8I(Nucleo::Opcodes::popr8),\
            Nucleo::mdrcobtructor(Nucleo::MDR::_regsistes, Registers::id::AH, Registers::id::AL),\
            _u8I(Nucleo::Opcodes::hlt)\
        })
    },
    {
    initialize_regs({
        {Registers::id::AL, 1},
        {Registers::id::AH, 6},
        {Registers::id::BL, 2},
        {Registers::id::BH, 6},
        {Registers::id::CL, 3},
        {Registers::id::CH, 7},
        {Registers::id::DL, 4},
        {Registers::id::DH, 8},

        {Registers::id::SP, 0x0100},
        {Registers::id::BP, 0x0100},
        {Registers::id::SI, 0x0200},
        {Registers::id::DI, 0x0210}
        }),
    initialize_regs()
    }
);
    Cpu::powerOn();
    Cpu::update();
    Cpu::powerOff();
    while (Cpu::command());
    return 0;
}