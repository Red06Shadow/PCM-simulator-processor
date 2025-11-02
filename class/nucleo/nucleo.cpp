#include "nucleo.hpp"

bool Flags::get(Flags::id _id)
{
    return reserve.number() & (1 << _id);
}

void Flags::set(Flags::id _id, bool _v)
{
    unsigned short bit = (1 << _id);
    if ((bit & reserve.number()) ^ _v)
        reserve.numberref() ^= bit;
}
void Flags::check()
{
    std::cout << "Carry flag: " << get(Flags::id::CF) << std::endl;
    std::cout << "Zero flag: " << get(Flags::id::ZF) << std::endl;
    std::cout << "Enamble/Disamble Interruption flag: " << get(Flags::id::IF) << std::endl;
    std::cout << "Enamble/Disamble Calculo Flotante flag: " << get(Flags::id::FF) << std::endl;
    std::cout << "Break flag: " << get(Flags::id::AF) << std::endl;
    std::cout << "Parid flag: " << get(Flags::id::PF) << std::endl;
    std::cout << "Overflow Flag: " << get(Flags::id::OF) << std::endl;
    std::cout << "Signo flag: " << get(Flags::id::SF) << std::endl;
}
void Flags::reset(Flags::id _id)
{
    if (_id == Flags::id::ALL)
        reserve = 0;
    else
        set(_id, 0);
}

void Flags::update(numbers::word value, bool isTest)
{
    set(Flags::id::ZF, value.number() == 0);
    set(Flags::id::SF, value.number() & 0b1000000000000000);
    set(Flags::id::PF, value.number() & 0b0000000000000010);
    if (!isTest)
        set(Flags::id::AF, value.number() & 0b0000000000000010);
}

Registers::Registers() : flags()
{
    registers16[0] = &ax;
    registers16[1] = &cx;
    registers16[2] = &dx;
    registers16[3] = &bx;
    registers16[4] = &sp;
    registers16[5] = &bp;
    registers16[6] = &si;
    registers16[7] = &di;

    registers8[0] = &registers16[0]->higth;
    registers8[1] = &registers16[1]->higth;
    registers8[2] = &registers16[2]->higth;
    registers8[3] = &registers16[3]->higth;
    registers8[4] = &registers16[0]->low;
    registers8[5] = &registers16[1]->low;
    registers8[6] = &registers16[2]->low;
    registers8[7] = &registers16[3]->low;

    registersS[0] = &cs;
    registersS[1] = &ds;
    registersS[2] = &ss;
    registersS[3] = &es;

    ax = 0,
    bx = 0,
    cx = 0,
    dx = 0,
    sp = 0,
    bp = 0,
    si = 0,
    di = 0;

    cs = 0,
    ds = 0,
    ss = 0,
    es = 0;

    int_signal = false, end_signal = false;
}

void Registers::check()
{
    std::cout << "ah: " << (numbers::hex << *registers8[0]) << " Decimal: " << (u16)(registers8[0]->value) << std::endl;
    std::cout << "ch: " << (numbers::hex << *registers8[1]) << " Decimal: " << (u16)(registers8[1]->value) << std::endl;
    std::cout << "dh: " << (numbers::hex << *registers8[2]) << " Decimal: " << (u16)(registers8[2]->value) << std::endl;
    std::cout << "bh: " << (numbers::hex << *registers8[3]) << " Decimal: " << (u16)(registers8[3]->value) << std::endl;

    std::cout << "al: " << (numbers::hex << *registers8[4]) << " Decimal: " << (u16)(registers8[4]->value) << std::endl;
    std::cout << "cl: " << (numbers::hex << *registers8[5]) << " Decimal: " << (u16)(registers8[5]->value) << std::endl;
    std::cout << "dl: " << (numbers::hex << *registers8[6]) << " Decimal: " << (u16)(registers8[6]->value) << std::endl;
    std::cout << "bl: " << (numbers::hex << *registers8[7]) << " Decimal: " << (u16)(registers8[7]->value) << std::endl;

    std::cout << "ax: " << (numbers::hex << *registers16[0]) << " Decimal: " << registers16[0]->number() << std::endl;
    std::cout << "cx: " << (numbers::hex << *registers16[1]) << " Decimal: " << registers16[1]->number() << std::endl;
    std::cout << "dx: " << (numbers::hex << *registers16[2]) << " Decimal: " << registers16[2]->number() << std::endl;
    std::cout << "bx: " << (numbers::hex << *registers16[3]) << " Decimal: " << registers16[3]->number() << std::endl;

    std::cout << "sp: " << (numbers::hex << *registers16[4]) << " Decimal: " << registers16[4]->number() << std::endl;
    std::cout << "bp: " << (numbers::hex << *registers16[5]) << " Decimal: " << registers16[5]->number() << std::endl;
    std::cout << "si: " << (numbers::hex << *registers16[6]) << " Decimal: " << registers16[6]->number() << std::endl;
    std::cout << "di: " << (numbers::hex << *registers16[7]) << " Decimal: " << registers16[7]->number() << std::endl;

    std::cout << "cs: " << (numbers::hex << *registersS[0]) << " Decimal: " << registersS[0]->number() << std::endl;
    std::cout << "ds: " << (numbers::hex << *registersS[1]) << " Decimal: " << registersS[1]->number() << std::endl;
    std::cout << "ss: " << (numbers::hex << *registersS[2]) << " Decimal: " << registersS[2]->number() << std::endl;
    std::cout << "es: " << (numbers::hex << *registersS[3]) << " Decimal: " << registersS[3]->number() << std::endl;

    flags.check();

    std::cout << "SIGNAL_END: " << end_signal << std::endl;
    std::cout << "SIGNAL_INTERRUP: " << int_signal << std::endl;
}

numbers::byte Nucleo::fecht8()
{
    numbers::byte u = _memory->get8(regs.pc.number());
    regs.pc++;
    return u;
}
numbers::word Nucleo::fecht16()
{
    numbers::word u = _memory->get16(regs.pc.number());
    regs.pc += 2;
    return u;
}

Nucleo::MdR Nucleo::mdr(u8 _mdr)
{
    MdR __mdr;
    __mdr.rm = (_mdr >> 6) & 0b11;
    __mdr.reg = (_mdr >> 3) & 0b111;
    __mdr.mod = _mdr & 0b111;
    return __mdr;
}

Nucleo::funtionmdr Nucleo::mdrs[32] = {
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.regs.si; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.regs.di; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.regs.si; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.regs.di; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.si; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.di; },
    nullptr,
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx; },
    /////////////////////////////////////////////////////////////////////
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.regs.si + nucleo.fecht8().value; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.regs.di + nucleo.fecht8().value; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.regs.si + nucleo.fecht8().value; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.regs.di + nucleo.fecht8().value; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.si + nucleo.fecht8().value; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.di + nucleo.fecht8().value; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.fecht8().value; },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.fecht8().value; },
    /////////////////////////////////////////////////////////////////////
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.regs.si + nucleo.fecht16().number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.regs.di + nucleo.fecht16().number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.regs.si + nucleo.fecht16().number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.regs.di + nucleo.fecht16().number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.si + nucleo.fecht16().number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.di + nucleo.fecht16().number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bp + nucleo.fecht16().number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return nucleo.regs.bx + nucleo.fecht16().number(); },
    /////////////////////////////////////////////////////////////////////
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.ax.low.value) : nucleo.regs.ax.number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.cx.low.value) : nucleo.regs.cx.number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.dx.low.value) : nucleo.regs.dx.number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.bx.low.value) : nucleo.regs.bx.number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.ax.higth.value) : nucleo.regs.sp.number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.cx.higth.value) : nucleo.regs.bp.number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.dx.higth.value) : nucleo.regs.si.number(); },
    [](Nucleo &nucleo, Nucleo::Size mode)
    { return (mode == Nucleo::Size::_8bits) ? numbers::word(nucleo.regs.bx.higth.value) : nucleo.regs.di.number(); }};

Nucleo::operationsNucleo Nucleo::operations[_u8I(Opcodes::ALL)] = {
    add_reg8_reg8,
    add_reg8_mem8,
    add_reg8_inm8,
    add_mem8_reg8,
    add_mem8_inm8,

    push_reg8,
    push_mem8,
    push_inm8,

    sub_reg8_reg8,
    sub_reg8_mem8,
    sub_reg8_inm8,
    sub_mem8_reg8,
    sub_mem8_inm8,

    pop_reg8,
    pop_mem8,
    nullptr,
    //////////////////////////
    mul_reg8,
    mul_mem8,
    mul_inm8,
    nullptr,
    nullptr,

    nullptr,
    nullptr,
    nullptr,

    div_reg8,
    div_mem8,
    div_inm8,
    nullptr,
    nullptr,

    nullptr,
    nullptr,
    nullptr,
    //////////////////////////
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,

    nullptr,
    nullptr,
    nullptr,

    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,

    nullptr,
    nullptr,
    nullptr,
    //////////////////////////
    mov_reg8_reg8,
    mov_reg8_mem8,
    mov_reg8_inm8,
    mov_mem8_reg8,
    mov_mem8_inm8,

    nullptr,
    nullptr,
    nullptr,

    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,

    nullptr,
    nullptr,
    nullptr,
    //////////////////////////
    clc,
    stc,
    aad,
    aaa,
    daa,

    das,
    cbw,
    cwd,

    cmc,
    jmpn,
    jmpf,
    intn,
    iretn,

    intf,
    iretf,
    calln,
    //////////////////////////
    retn,
    callf,
    retf,
    jo,
    jno,

    jc,
    jnc,
    je,

    jne,
    jge,
    jle,
    jg,
    jl,

    jp,
    jnp,
    jn,
    //////////////////////////
    jnn,
    ja,
    jna,
    jf,
    imul_reg8,

    imul_mem8,
    imul_inm8,
    nullptr,

    nullptr,
    hlt,
    nop,
    idiv_reg8,
    idiv_mem8,

    idiv_inm8,
    nullptr,
    nullptr
    //////////////////////////
};

void Nucleo::add_reg8_reg8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().number());
    Nucleo::add<i8, u8>(nucleo, 
    nucleo.regs.registers8[_mdr.mod]->number(), 
    nucleo.regs.registers8[_mdr.reg]->number(), 
    (i8&)nucleo.regs.registers8[_mdr.mod]->numberref()
    );
}
void Nucleo::add_reg8_mem8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().number());
    Nucleo::add<i8, u8>(nucleo, 
    nucleo.regs.registers8[_mdr.reg]->number(), 
    nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number()).number(), 
    (i8&)nucleo.regs.registers8[_mdr.reg]->numberref()
    );
}
void Nucleo::add_reg8_inm8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::add<i8, u8>(nucleo, 
    nucleo.regs.registers8[_mdr.mod]->number(), 
    nucleo.fecht8().number(),
    (i8&)nucleo.regs.registers8[_mdr.mod]->numberref()
    );
}
void Nucleo::add_mem8_reg8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    u16 position = nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number();
    u8 result;
    Nucleo::add<i8, u8>(nucleo, 
    nucleo._memory->get8(position).number(), 
    nucleo.regs.registers8[_mdr.reg]->number(),
    (i8&)result
    );
    nucleo._memory->set8(position, result);
}
void Nucleo::add_mem8_inm8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    u16 position = nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number();
    u8 result;
    Nucleo::add<i8, u8>(nucleo, 
    nucleo._memory->get8(position).number(), 
    nucleo.fecht8().number(),
    (i8&)result
    );
    nucleo._memory->set8(position, result);
}

void Nucleo::sub_reg8_reg8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().number());
    Nucleo::sub<i8, u8>(nucleo, 
    nucleo.regs.registers8[_mdr.mod]->number(), 
    nucleo.regs.registers8[_mdr.reg]->number(), 
    (i8&)nucleo.regs.registers8[_mdr.mod]->numberref()
    );
}
void Nucleo::sub_reg8_mem8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().number());
    Nucleo::sub<i8, u8>(nucleo, 
    nucleo.regs.registers8[_mdr.reg]->number(), 
    nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number()).number(), 
    (i8&)nucleo.regs.registers8[_mdr.reg]->numberref()
    );
}
void Nucleo::sub_reg8_inm8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::sub<i8, u8>(nucleo, 
    nucleo.regs.registers8[_mdr.mod]->number(), 
    nucleo.fecht8().number(),
    (i8&)nucleo.regs.registers8[_mdr.mod]->numberref()
    );
}
void Nucleo::sub_mem8_reg8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    u16 position = nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number();
    u8 result;
    Nucleo::sub<i8, u8>(nucleo, 
    nucleo._memory->get8(position).number(), 
    nucleo.regs.registers8[_mdr.reg]->number(),
    (i8&)result
    );
    nucleo._memory->set8(position, result);
}
void Nucleo::sub_mem8_inm8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    u16 position = nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number();
    u8 result;
    Nucleo::sub<i8, u8>(nucleo, 
    nucleo._memory->get8(position).number(), 
    nucleo.fecht8().number(),
    (i8&)result
    );
    nucleo._memory->set8(position, result);
}

void Nucleo::mov_reg8_reg8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    *nucleo.regs.registers8[_mdr.mod] = *nucleo.regs.registers8[_mdr.reg];
}
void Nucleo::mov_reg8_mem8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    *nucleo.regs.registers8[_mdr.reg] = nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number());
}
void Nucleo::mov_reg8_inm8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    *nucleo.regs.registers8[_mdr.mod] = nucleo.fecht8();
}
void Nucleo::mov_mem8_reg8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    u16 position = nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number();
    nucleo._memory->set8(position, *nucleo.regs.registers8[_mdr.reg]);
}
void Nucleo::mov_mem8_inm8(Nucleo &nucleo)
{
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    u16 position = nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number();
    nucleo._memory->set8(position, nucleo.fecht8());
}

void Nucleo::imul_reg8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::mul<i8, i16>(nucleo,
    (i8)(nucleo.regs.ax.low.number()), 
    (i8)nucleo.regs.registers8[_mdr.reg]->number(),
    (i16&)(nucleo.regs.ax.numberref())
    );
}
void Nucleo::imul_mem8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::mul<i8, i16>(nucleo,
    (i8)(nucleo.regs.ax.low.number()), 
    (i8)nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number()).number(),
    (i16&)(nucleo.regs.ax.numberref())
    );
}
void Nucleo::imul_inm8(Nucleo &nucleo) {
    Nucleo::mul<i8, i16>(nucleo,
    (i8)(nucleo.regs.ax.low.number()), 
    (i8)nucleo.fecht8().number(),
    (i16&)(nucleo.regs.ax.numberref())
    );
}
//////////////////////////////////////////

void Nucleo::idiv_reg8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::div<i8>(nucleo,
    (i8)(nucleo.regs.ax.low.number()), 
    (i8)nucleo.regs.registers8[_mdr.reg]->number(),
    (i8&)(nucleo.regs.ax.low.numberref())
    );
}
void Nucleo::idiv_mem8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::div<i8>(nucleo,
    (i8)(nucleo.regs.ax.low.number()), 
    (i8)nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number()).number(),
    (i8&)(nucleo.regs.ax.low.numberref())
    );
}
void Nucleo::idiv_inm8(Nucleo &nucleo) {
    Nucleo::div<i8>(nucleo,
    (i8)(nucleo.regs.ax.low.number()), 
    (i8)nucleo.fecht8().number(),
    (i8&)(nucleo.regs.ax.low.numberref())
    );
}

void Nucleo::mul_reg8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::mul<u8, u16>(nucleo,
    (u8)(nucleo.regs.ax.low.number()), 
    (u8)nucleo.regs.registers8[_mdr.reg]->number(),
    (u16&)(nucleo.regs.ax.numberref())
    );
}
void Nucleo::mul_mem8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::mul<u8, u16>(nucleo,
    (u8)(nucleo.regs.ax.low.number()), 
    (u8)nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number()).number(),
    (u16&)(nucleo.regs.ax.numberref())
    );
}
void Nucleo::mul_inm8(Nucleo &nucleo) {
    Nucleo::mul<u8, u16>(nucleo,
    (u8)(nucleo.regs.ax.low.number()), 
    (u8)nucleo.fecht8().number(),
    (u16&)(nucleo.regs.ax.numberref())
    );
}
//////////////////////////////////////////
void Nucleo::div_reg8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::div<u8>(nucleo,
    (u8)(nucleo.regs.ax.low.number()), 
    (u8)nucleo.regs.registers8[_mdr.reg]->number(),
    (u8&)(nucleo.regs.ax.low.numberref())
    );
}
void Nucleo::div_mem8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    Nucleo::div<u8>(nucleo,
    (u8)(nucleo.regs.ax.low.number()), 
    (u8)nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number()).number(),
    (u8&)(nucleo.regs.ax.low.numberref())
    );
}
void Nucleo::div_inm8(Nucleo &nucleo) {
    Nucleo::div<u8>(nucleo,
    (u8)(nucleo.regs.ax.low.number()), 
    (u8)nucleo.fecht8().number(),
    (u8&)(nucleo.regs.ax.low.numberref())
    );
}


void Nucleo::push_reg8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    size_t stackpointer = nucleo.regs.sp.number();
    nucleo._memory->push(stackpointer, *nucleo.regs.registers8[_mdr.mod]);
    nucleo.regs.sp = (u16)(stackpointer);
}
void Nucleo::push_mem8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    size_t stackpointer = nucleo.regs.sp.number();
    nucleo._memory->push(stackpointer, nucleo._memory->get8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number()));
    nucleo.regs.sp = (u16)(stackpointer);
}
void Nucleo::push_inm8(Nucleo &nucleo) {
    size_t stackpointer = nucleo.regs.sp.number();
    nucleo._memory->push(stackpointer, nucleo.fecht8());
    nucleo.regs.sp = (u16)(stackpointer);
}
//////////////////////////////////////////
void Nucleo::pop_reg8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    size_t stackpointer = nucleo.regs.sp.number();
    *nucleo.regs.registers8[_mdr.mod] = nucleo._memory->pop8(stackpointer);
    nucleo.regs.sp = (u16)(stackpointer);
}
void Nucleo::pop_mem8(Nucleo &nucleo) {
    Nucleo::MdR _mdr = nucleo.mdr(nucleo.fecht8().value);
    size_t stackpointer = nucleo.regs.sp.number();
    numbers::byte res = nucleo._memory->pop8(stackpointer);
    nucleo._memory->set8(nucleo.mdrs[(_mdr.rm << 3) + _mdr.mod](nucleo, Size::_8bits).number(), res);
    nucleo.regs.sp = (u16)(stackpointer);
}

void Nucleo::hlt(Nucleo &nucleo)
{
    nucleo.regs.end_signal = true;
}
void Nucleo::nop(Nucleo &nucleo)
{
}

void Nucleo::clc(Nucleo &nucleo)
{
    nucleo.regs.flags.set(Flags::id::CF, false);
}
void Nucleo::stc(Nucleo &nucleo)
{
    nucleo.regs.flags.set(Flags::id::CF, true);
}
void Nucleo::aad(Nucleo &nucleo)
{
    *nucleo.regs.registers8[4] = *nucleo.regs.registers8[0] * 10 + *nucleo.regs.registers8[4];
    *nucleo.regs.registers8[0] = 0;
}
void Nucleo::aaa(Nucleo &nucleo)
{
    if (nucleo.regs.registers8[4]->number() > 9 || nucleo.regs.flags.get(Flags::id::AF))
    {
        *nucleo.regs.registers8[4] = *nucleo.regs.registers8[4] + 6;
        (*nucleo.regs.registers8[0])++;
        nucleo.regs.flags.set(Flags::id::AF, true);
        nucleo.regs.flags.set(Flags::id::CF, true);
    }
    else
    {
        nucleo.regs.flags.set(Flags::id::AF, false);
        nucleo.regs.flags.set(Flags::id::CF, false);
    }
}
void Nucleo::daa(Nucleo &nucleo)
{
    if (nucleo.regs.registers8[4]->number() > 9 || nucleo.regs.flags.get(Flags::id::AF))
    {
        nucleo.regs.registers8[4] += 6;
        nucleo.regs.flags.set(Flags::id::AF, true);
    }
    if (nucleo.regs.registers8[4]->number() > 9 || nucleo.regs.flags.get(Flags::id::CF))
    {
        nucleo.regs.registers8[4] += 6;
        nucleo.regs.flags.set(Flags::id::CF, true);
    }
}
void Nucleo::das(Nucleo &nucleo)
{
    if (nucleo.regs.registers8[4]->number() > 9 || nucleo.regs.flags.get(Flags::id::AF))
    {
        nucleo.regs.registers8[4] -= 6;
        nucleo.regs.flags.set(Flags::id::AF, true);
    }
    if (nucleo.regs.registers8[4]->number() > 9 || nucleo.regs.flags.get(Flags::id::CF))
    {
        nucleo.regs.registers8[4] -= 6;
        nucleo.regs.flags.set(Flags::id::CF, true);
    }
}
void Nucleo::cbw(Nucleo &nucleo)
{
    if (nucleo.regs.registers8[4]->number() == 1)
        *nucleo.regs.registers8[0] = 255;
    else
        *nucleo.regs.registers8[0] = 0;
}
void Nucleo::cwd(Nucleo &nucleo)
{
    if (nucleo.regs.ax.number() == 1)
        nucleo.regs.dx = 65535;
    else
        nucleo.regs.dx = 0;
}
void Nucleo::cmc(Nucleo &nucleo)
{
    nucleo.regs.flags.set(Flags::id::CF, !nucleo.regs.flags.get(Flags::id::CF));
}
void Nucleo::jmpn(Nucleo &nucleo)
{
    nucleo.regs.pc = nucleo.fecht16();
}
void Nucleo::jmpf(Nucleo &nucleo)
{
    nucleo.regs.pc = nucleo.regs.cs * 16 + nucleo.fecht16();
}
void Nucleo::intn(Nucleo &nucleo)
{
    size_t stackpointer = nucleo.regs.registers16[4]->number();
    nucleo._memory->push(stackpointer, nucleo.regs.flags.reserve);
    nucleo._memory->push(stackpointer, nucleo.regs.cs);
    nucleo._memory->push(stackpointer, nucleo.regs.pc);
    *nucleo.regs.registers16[4] = stackpointer;
    nucleo.regs.pc = nucleo._memory->get16(nucleo.fecht16().number() * 2);
    nucleo.regs.int_signal = true;
}
void Nucleo::iretn(Nucleo &nucleo)
{
    size_t stackpointer = nucleo.regs.registers16[4]->number();
    nucleo.regs.pc = nucleo._memory->pop16(stackpointer);
    nucleo.regs.cs = nucleo._memory->pop16(stackpointer);
    nucleo.regs.flags.reserve = nucleo._memory->pop16(stackpointer);
    *nucleo.regs.registers16[4] = stackpointer;
    nucleo.regs.int_signal = false;
}
void Nucleo::intf(Nucleo &nucleo)
{
}
void Nucleo::iretf(Nucleo &nucleo)
{
}
void Nucleo::calln(Nucleo &nucleo)
{
    numbers::word pc = 0;
    size_t stackpointer = nucleo.regs.registers16[4]->number();
    pc = nucleo.fecht16();
    nucleo._memory->push(stackpointer, nucleo.regs.pc);
    *nucleo.regs.registers16[4] = stackpointer;
    nucleo.regs.pc = pc;
}
void Nucleo::retn(Nucleo &nucleo)
{
    size_t stackpointer = nucleo.regs.registers16[4]->number();
    nucleo.regs.pc = nucleo._memory->pop16(stackpointer);
    *nucleo.regs.registers16[4] = stackpointer;
}
void Nucleo::callf(Nucleo &nucleo)
{
    numbers::word pc = 0, cs = 0;
    size_t stackpointer = nucleo.regs.registers16[4]->number();
    pc = nucleo.fecht16();
    cs = nucleo.fecht16();
    nucleo._memory->push(stackpointer, nucleo.regs.cs);
    nucleo._memory->push(stackpointer, nucleo.regs.pc);
    *nucleo.regs.registers16[4] = stackpointer;
    nucleo.regs.pc = pc;
    nucleo.regs.cs = cs;
}
void Nucleo::retf(Nucleo &nucleo)
{
    size_t stackpointer = nucleo.regs.registers16[4]->number();
    nucleo.regs.pc = nucleo._memory->pop16(stackpointer);
    nucleo.regs.cs = nucleo._memory->pop16(stackpointer);
    *nucleo.regs.registers16[4] = stackpointer;
}
/////////////////////////////////////////////////
void Nucleo::jo(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::OF));
}
void Nucleo::jno(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, !nucleo.regs.flags.get(Flags::id::OF));
}
void Nucleo::jc(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::CF));
}
void Nucleo::jnc(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, !nucleo.regs.flags.get(Flags::id::CF));
}
void Nucleo::je(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::ZF));
}
void Nucleo::jne(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, !nucleo.regs.flags.get(Flags::id::ZF));
}
void Nucleo::jge(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::ZF) || !nucleo.regs.flags.get(Flags::id::SF));
}
void Nucleo::jle(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::ZF) || nucleo.regs.flags.get(Flags::id::SF));
}
void Nucleo::jg(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, !nucleo.regs.flags.get(Flags::id::SF) && !nucleo.regs.flags.get(Flags::id::ZF));
}
void Nucleo::jl(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::SF) && !nucleo.regs.flags.get(Flags::id::ZF));
}
void Nucleo::jp(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::PF));
}
void Nucleo::jnp(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, !nucleo.regs.flags.get(Flags::id::PF));
}
void Nucleo::jn(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::SF));
}
void Nucleo::jnn(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, !nucleo.regs.flags.get(Flags::id::SF));
}
void Nucleo::ja(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::AF));
}
void Nucleo::jna(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, !nucleo.regs.flags.get(Flags::id::AF));
}
void Nucleo::jf(Nucleo &nucleo)
{
    ctrl_jump_conditional(nucleo, nucleo.regs.flags.get(Flags::id::FF));
}
void Nucleo::ctrl_jump_conditional(Nucleo &nucleo, bool _vaule)
{
    if (_vaule)
        nucleo.regs.pc = nucleo.fecht16();
    else
        nucleo.regs.pc += 2;
}