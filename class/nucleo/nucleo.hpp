#include <ram/ram.hpp>
#include <io/io.hpp>

#ifndef NUCLEO
#define NUCLEO

//////////////////  MODO SIB  /////////////////////

class Flags
{
public:
    numbers::word reserve = 0;
    enum class id : u8
    {
        CF, // Carry flag
        ZF, // Cero flag
        IF, // Enamble/Disamble Interruption flag
        FF, // Enamble/Disamble Calculo Flotante flag
        AF, // Break flag
        PF, // Paridad flag
        OF, // Overflow flag
        SF, // Signo flag
        ///////////////////////////////////////////////
        AF1, // Auxiliar 1
        AF2, // Auxiliar 2
        AF3, // Auxiliar 3
        AF4, // Auxiliar 4
        AF5, // Auxiliar 5
        AF6, // Auxiliar 6
        AF7, // Auxiliar 7
        AF8, // Auxiliar 8
        ALL  // All
    };
    friend u8 operator<<(u8 __a, id __b)
    {
        return __a << static_cast<u8>(__b);
    }
    bool get(Flags::id _id);
    void set(Flags::id _id, bool _v);
    void check();
    void reset(Flags::id _id);
    void update(numbers::word value, bool isTest = false);
    Flags() {}
};
class Registers
{
public:
    Flags flags;
    enum class id : u8
    {
        AH, // Carry flag
        CH, // Cero flag
        DH, // Enamble/Disamble Interruption flag
        BH, // Enamble/Disamble Calculo Flotante flag
        AL, // Break flag
        CL, // Paridad flag
        DL, // Overflow flag
        BL, // Signo flag
        ///////////////////////////////////////////////
        AX, // Auxiliar 1
        CX, // Auxiliar 2
        DX, // Auxiliar 3
        BX, // Auxiliar 4
        SP, // Auxiliar 5
        BP, // Auxiliar 6
        SI, // Auxiliar 7
        DI, // Auxiliar 8
        ALL // All
    };
    // reg32 eax = {0, 0, 0, 0},
    //       ebx = {0, 0, 0, 0},
    //       ecx = {0, 0, 0, 0},
    //       edx = {0, 0, 0, 0},
    //       ees = {0, 0, 0, 0},
    //       ess = {0, 0, 0, 0},
    //       ecs = {0, 0, 0, 0},
    //       eds = {0, 0, 0, 0},
    //       esp = {0, 0, 0, 0},
    //       ebp = {0, 0, 0, 0},
    //       esi = {0, 0, 0, 0},
    //       edi = {0, 0, 0, 0};

    numbers::word ax = 0,
                  bx = 0,
                  cx = 0,
                  dx = 0,
                  sp = 0,
                  bp = 0,
                  si = 0,
                  di = 0;

    numbers::word cs = 0,
                  ds = 0,
                  ss = 0,
                  es = 0;

    numbers::word pc = 0;
    bool int_signal, end_signal;
    numbers::word *registersS[4];
    numbers::byte *registers8[8];
    numbers::word *registers16[8];
    Registers();
    Registers &operator=(const Registers &other)
    {
        if (this != &other)
        {
            this->ax = other.ax;
            this->bx = other.bx;
            this->cx = other.cx;
            this->dx = other.dx;
            this->sp = other.sp;
            this->bp = other.bp;
            this->si = other.si;
            this->di = other.di;
            this->cs = other.cs;
            this->ds = other.ds;
            this->ss = other.ss;
            this->es = other.es;
            this->pc = other.pc;

            algoritm::copy<numbers::word *>(this->registersS, other.registersS, 4, 4);
            algoritm::copy<numbers::byte *>(this->registers8, other.registers8, 8, 8);
            algoritm::copy<numbers::word *>(this->registers16, other.registers16, 8, 8);
        }
        return *this;
    }
    Registers &operator=(Registers &&other)
    {
        if (this != &other)
        {
            this->ax = other.ax;
            this->bx = other.bx;
            this->cx = other.cx;
            this->dx = other.dx;
            this->sp = other.sp;
            this->bp = other.bp;
            this->si = other.si;
            this->di = other.di;
            this->cs = other.cs;
            this->ds = other.ds;
            this->ss = other.ss;
            this->es = other.es;
            this->pc = other.pc;

            algoritm::copy<numbers::word *>(this->registersS, other.registersS, 4, 4);
            algoritm::copy<numbers::byte *>(this->registers8, other.registers8, 8, 8);
            algoritm::copy<numbers::word *>(this->registers16, other.registers16, 8, 8);
        }
        return *this;
    }
    void check();
};
///////////////////////////////////////

// template <typename >
class Nucleo
{
public:
    //////////////////  MODO MDR  /////////////////////
    enum class MDR : u8
    {
        // BX_SI,
        // BX_DI,
        // BP_SI,
        // BP_DI,
        // SI_S,
        // DI_S,
        // SIB,
        // BX_S,
        // /////////////////
        // BX_SI_DISP8,
        // BX_DI_DISP8,
        // BP_SI_DISP8,
        // BP_DI_DISP8,
        // SI_DISP8,
        // DI_DISP8,
        // BP_DISP8,
        // BX_DISP8,
        // /////////////////////
        // BX_SI_INMESIZE,
        // BX_DI_INMESIZE,
        // BP_SI_INMESIZE,
        // BP_DI_INMESIZE,
        // SI_INMESIZE,
        // DI_INMESIZE,
        // BP_INMESIZE,
        // BX_INMESIZE,
        // //////////////////////
        // AX_AL,
        // CX_CL,
        // DX_DL,
        // BX_BL,
        // SP_AH,
        // BP_CH,
        // SI_DH,
        // DI_BH,

        _memoria,
        _memoria_inm8,
        _memoria_inmS,
        _regsistes,
    };
    enum class Size : u8
    {
        _8bits,
        _16bits,
        _32bits,
        _64bits
    };
    enum class Opcodes : u8
    {
        /////////////////////////////////////
        addr8r8,
        addr8m8,
        addr8i8,
        addm8r8,
        addm8i8,
        /////////////////////////////////////
        pushr8,
        pushm8,
        pushi8,
        /////////////////////////////////////
        subr8r8,
        subr8m8,
        subr8i8,
        subm8r8,
        subm8i8,
        /////////////////////////////////////
        popr8,
        popm8,
        incr8,
        /////////////////////////////////////
        mulr8,
        mulm8,
        muli8,
        shiftlr8,
        shiftlm8,
        /////////////////////////////////////
        andr8r8,
        andr8m8,
        andr8i8,
        /////////////////////////////////////
        divr8,
        divm8,
        divi8,
        shiftrr8,
        shiftrm8,
        /////////////////////////////////////
        andm8r8,
        andm8i8,
        incm8,
        /////////////////////////////////////
        orr8r8,
        orr8m8,
        orr8i8,
        orm8r8,
        orm8i8,
        /////////////////////////////////////
        cmpr8r8,
        cmpr8m8,
        cmpr8i8,
        /////////////////////////////////////
        xorr8r8,
        xorr8m8,
        xorr8i8,
        xorm8r8,
        xorm8i8,
        /////////////////////////////////////
        cmpm8r8,
        cmpm8i8,
        decr8,
        /////////////////////////////////////
        movr8r8,
        movr8m8,
        movr8i8,
        movm8r8,
        movm8i8,
        /////////////////////////////////////
        notr8r8,
        notr8m8,
        grup16,
        /////////////////////////////////////
        testr8r8,
        testr8m8,
        testr8i8,
        testm8r8,
        testm8i8,
        /////////////////////////////////////
        grup32,
        grup64,
        decm8,
        /////////////////////////////////////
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
        /////////////////////////////////////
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
        /////////////////////////////////////////////////
        jnn,
        ja,
        jna,
        jf,
        ///////////////////////////////////////
        imulr8,
        imulm8,
        imuli8,
        null1,
        null2,
        hlt,
        nop,
        idivr8,
        idivm8,
        idivi8,
        null3,
        null4,
        ALL
    };
#define _u8I(n) static_cast<u8>(n)
    ///////////////////////////////////////
#define __BX_SI 0x00
#define __BX_DI 0x01
#define __BP_SI 0x02
#define __BP_DI 0x03
#define __SI_S 0x04
#define __DI_S 0x05
#define __SIB 0x06
#define __BX_S 0x07
/////////////////
#define __BX_SI_DISP8 0x40
#define __BX_DI_DISP8 0x41
#define __BP_SI_DISP8 0x42
#define __BP_DI_DISP8 0x43
#define __SI_DISP8 0x44
#define __DI_DISP8 0x45
#define __BP_DISP8 0x46
#define __BX_DISP8 0x47
/////////////////////
#define __BX_SI_INMESIZE 0x80
#define __BX_DI_INMESIZE 0x81
#define __BP_SI_INMESIZE 0x82
#define __BP_DI_INMESIZE 0x83
#define __SI_INMESIZE 0x88
#define __DI_INMESIZE 0x85
#define __BP_INMESIZE 0x86
#define __BX_INMESIZE 0x87
//////////////////////
#define __AX_AL 0xC0
#define __CX_CL 0xC1
#define __DX_DL 0xC2
#define __BX_BL 0xC3
#define __SP_AH 0xCC
#define __BP_CH 0xC5
#define __SI_DH 0xC6
#define __DI_BH 0xC7

    typedef numbers::word (*funtionmdr)(Nucleo &, Size mode);
    typedef void (*operationsNucleo)(Nucleo &nucleo);
    static funtionmdr mdrs[32];
    Ram *_memory;
    Registers regs;
    u8 id;
    size_t periode;
    struct MdR
    {
        u8 rm : 2;
        u8 reg : 3;
        u8 mod : 3;
    };
    static u8 mdrcobtructor(MDR rm, Registers::id reg, Registers::id mod)
    {
        return (static_cast<u8>(rm) << 6) + ((reg >= Registers::id::AX ? (static_cast<u8>(reg) - 8) : static_cast<u8>(reg)) << 3) + (mod >= Registers::id::AX ? (static_cast<u8>(mod) - 8) : static_cast<u8>(mod));
    }

private:
    u16 sib(u8 sib) { return 0; }
    MdR mdr(u8 _mdr);
    numbers::byte fecht8();
    numbers::word fecht16();
    void incrementPC() { regs.pc++; }
    static operationsNucleo operations[_u8I(Opcodes::ALL)];
    template <typename T, typename C>
    static void add(Nucleo& nucleo, T a, T b, T& result) {
        result = a + b;
        if ((C)(result) < (a > b ? a : b)) nucleo.regs.flags.set(Flags::id::CF, true);
        if (result == 0) nucleo.regs.flags.set(Flags::id::ZF, true);
        if (result % 2 == 0) nucleo.regs.flags.set(Flags::id::PF, true);
        if ((a > 0 && b > 0 && result < 0) || (a < 0 && b < 0 && result > 0)) nucleo.regs.flags.set(Flags::id::OF, true);
        if (result & (0x80 << ((sizeof(T) - 1) * 8))) nucleo.regs.flags.set(Flags::id::SF, true);
    }
    template <typename T, typename C>
    static void sub(Nucleo& nucleo, T a, T b, T& result) {
        result = a - b;
        if ((C)(result) > (a > b ? a : b)) nucleo.regs.flags.set(Flags::id::CF, true);
        if (result == 0) nucleo.regs.flags.set(Flags::id::ZF, true);
        if (result % 2 == 0) nucleo.regs.flags.set(Flags::id::PF, true);
        if ((a > 0 && b < 0 && result < 0) || (a < 0 && b > 0 && result > 0)) nucleo.regs.flags.set(Flags::id::OF, true);
        if (result & (0x80 << (sizeof(T) - 1) * 8)) nucleo.regs.flags.set(Flags::id::SF, true);
    }
    template <typename T, typename C>
    static void mul(Nucleo& nucleo, T a, T b, C& result) {
        result = (C)(a) * (C)(b);
        if ((result >> ((sizeof(T) - 1) * 8)) != 0) nucleo.regs.flags.set(Flags::id::CF, true);
        if (result == 0) nucleo.regs.flags.set(Flags::id::ZF, true);
        if (result % 2 == 0) nucleo.regs.flags.set(Flags::id::PF, true);
        if (a != 0 && (result / a )!= 0) nucleo.regs.flags.set(Flags::id::OF, true);
        if (result & (0x80 << ((sizeof(T) - 1) * 8))) nucleo.regs.flags.set(Flags::id::SF, true);
    }
    template <typename T>
    static void div(Nucleo& nucleo, T a, T b, T& result) {
        result = a / b;
        // if ((C)(result) < (a > b ? a : b)) nucleo.regs.flags.set(Flags::id::CF, true);
        if (result == 0) nucleo.regs.flags.set(Flags::id::ZF, true);
        if (result % 2 == 0) nucleo.regs.flags.set(Flags::id::PF, true);
        // if (a != 0 && (result / a )!= 0) nucleo.regs.flags.set(Flags::id::OF, true);
        if (result & (0x80 << sizeof(T) * 8)) nucleo.regs.flags.set(Flags::id::SF, true);
    }
public:
    // /////////////////////////////////////
    // opcodes.emplace(0x20, mov_sreg_reg8);
    // opcodes.emplace(0x21, mov_reg_sreg8);
    // opcodes.emplace(0x22, mov_sreg_mem8);
    // opcodes.emplace(0x23, mov_mem_sreg8);
    // // opcodes.emplace(0x28, out_r8);
    // // opcodes.emplace(0x29, out_m8);
    // // opcodes.emplace(0x2a, out_i8);
    // // opcodes.emplace(0x2b, out_r16);
    // // opcodes.emplace(0x2c, out_m16);
    // // opcodes.emplace(0x2d, out_i16);
    // // opcodes.emplace(0x2e, in_r8);
    // // opcodes.emplace(0x2f, in_m8);
    // // ////////////////////////////////////
    // // opcodes.emplace(0x30, out_r32);
    // // opcodes.emplace(0x31, out_m32);
    // // opcodes.emplace(0x32, out_i32);
    // // opcodes.emplace(0x33, in_r16);
    // // opcodes.emplace(0x34, in_m16);
    // // opcodes.emplace(0x35, in_r32);
    // // opcodes.emplace(0x36, in_m32);
    // opcodes.emplace(0x38, nop);
    Nucleo() : id(0), periode(0), _memory(nullptr) {}
    Nucleo(Ram *_ram) : id(0), periode(4), _memory(_ram) {}
    Nucleo &operator=(const Nucleo &other)
    {
        if (this != &other)
        {
            this->_memory = other._memory;
            this->regs = other.regs;
            this->id = other.id;
            this->periode = other.periode;
        }
        return *this;
    }
    Nucleo &operator=(Nucleo &&other)
    {
        if (this != &other)
        {
            this->_memory = other._memory;
            this->regs = other.regs;
            this->id = other.id;
            this->periode = other.periode;
        }
        return *this;
    }
    Nucleo(Ram *_ram, u8 _id, size_t _periode) : id(_id), periode(_periode), _memory(_ram) {}
    void next()
    {
        operations[this->fecht8().value](*this);
    }
    void check() { regs.check(); }

    static void add_reg8_reg8(Nucleo &nucleo);
    static void add_reg8_mem8(Nucleo &nucleo);
    static void add_reg8_inm8(Nucleo &nucleo);
    static void add_mem8_reg8(Nucleo &nucleo);
    static void add_mem8_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void sub_reg8_reg8(Nucleo &nucleo);
    static void sub_reg8_mem8(Nucleo &nucleo);
    static void sub_reg8_inm8(Nucleo &nucleo);
    static void sub_mem8_reg8(Nucleo &nucleo);
    static void sub_mem8_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void mov_reg8_reg8(Nucleo &nucleo);
    static void mov_reg8_mem8(Nucleo &nucleo);
    static void mov_reg8_inm8(Nucleo &nucleo);
    static void mov_mem8_reg8(Nucleo &nucleo);
    static void mov_mem8_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void imul_reg8(Nucleo &nucleo);
    static void imul_mem8(Nucleo &nucleo);
    static void imul_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void idiv_reg8(Nucleo &nucleo);
    static void idiv_mem8(Nucleo &nucleo);
    static void idiv_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void mul_reg8(Nucleo &nucleo);
    static void mul_mem8(Nucleo &nucleo);
    static void mul_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void div_reg8(Nucleo &nucleo);
    static void div_mem8(Nucleo &nucleo);
    static void div_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void push_reg8(Nucleo &nucleo);
    static void push_mem8(Nucleo &nucleo);
    static void push_inm8(Nucleo &nucleo);
    //////////////////////////////////////////
    static void pop_reg8(Nucleo &nucleo);
    static void pop_mem8(Nucleo &nucleo);
    //////////////////////////////////////////

    static void hlt(Nucleo &nucleo);
    static void nop(Nucleo &nucleo);

    static void clc(Nucleo &nucleo);
    static void stc(Nucleo &nucleo);
    static void aad(Nucleo &nucleo);
    static void aaa(Nucleo &nucleo);
    static void daa(Nucleo &nucleo);
    static void das(Nucleo &nucleo);
    static void cbw(Nucleo &nucleo);
    static void cwd(Nucleo &nucleo);
    static void cmc(Nucleo &nucleo);
    static void jmpn(Nucleo &nucleo);
    static void jmpf(Nucleo &nucleo);
    static void intn(Nucleo &nucleo);
    static void iretn(Nucleo &nucleo);
    static void intf(Nucleo &nucleo);
    static void iretf(Nucleo &nucleo);
    static void calln(Nucleo &nucleo);
    static void retn(Nucleo &nucleo);
    static void callf(Nucleo &nucleo);
    static void retf(Nucleo &nucleo);
    /////////////////////////////////////////////////
    static void jo(Nucleo &nucleo);
    static void jno(Nucleo &nucleo);
    static void jc(Nucleo &nucleo);
    static void jnc(Nucleo &nucleo);
    static void je(Nucleo &nucleo);
    static void jne(Nucleo &nucleo);
    static void jge(Nucleo &nucleo);
    static void jle(Nucleo &nucleo);
    static void jg(Nucleo &nucleo);
    static void jl(Nucleo &nucleo);
    static void jp(Nucleo &nucleo);
    static void jnp(Nucleo &nucleo);
    static void jn(Nucleo &nucleo);
    static void jnn(Nucleo &nucleo);
    static void ja(Nucleo &nucleo);
    static void jna(Nucleo &nucleo);
    static void jf(Nucleo &nucleo);
    static void ctrl_jump_conditional(Nucleo &nucleo, bool _vaule);
    // void inc_reg8()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = regs.registers8[byte_reg % 8]->get() + 1;
    // }
    // /////////////////////////////////////////////////////////////////////////////////////////
    // void and_reg8_reg8()
    // {
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_regs / 8] = regs.registers8[byte_regs / 8]->get() & regs.registers8[byte_regs % 8]->get();
    // }
    // void and_reg8_mem()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     *regs.registers8[mdr__.second] = regs.registers8[mdr__.second]->get() & mem.load8(mdr__.first);
    // }
    // void and_reg8_inm()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = regs.registers8[byte_reg % 8]->get() & mem.fetch8(regs.pc);
    // }
    // void and_mem_inm8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(mem.fetch8(regs.pc) & mem.load8(mdr__.first), mdr__.first);
    // }
    // void and_mem_reg8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(regs.registers8[mdr__.second]->get() & mem.load8(mdr__.first), mdr__.first);
    // }
    // void inc_mem8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(mem.load8(mdr__.first) + 1, mdr__.first);
    // }
    // //////////////////////////////////////////////////////////////////////////////////
    // void or_reg8_reg8()
    // {
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_regs / 8] = regs.registers8[byte_regs / 8]->get() | regs.registers8[byte_regs % 8]->get();
    // }
    // void or_reg8_mem()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     *regs.registers8[mdr__.second] = regs.registers8[mdr__.second]->get() | mem.load8(mdr__.first);
    // }
    // void or_reg8_inm()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = regs.registers8[byte_reg % 8]->get() | mem.fetch8(regs.pc);
    // }
    // void or_mem_inm8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(mem.fetch8(regs.pc) | mem.load8(mdr__.first), mdr__.first);
    // }
    // void or_mem_reg8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(regs.registers8[mdr__.second]->get() | mem.load8(mdr__.first), mdr__.first);
    // }
    // /////////////////////////////////////////////////////////////////////////////////////////
    // void xor_reg8_reg8()
    // {
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_regs / 8] = regs.registers8[byte_regs / 8]->get() ^ regs.registers8[byte_regs % 8]->get();
    // }
    // void xor_reg8_mem()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     *regs.registers8[mdr__.second] = regs.registers8[mdr__.second]->get() ^ mem.load8(mdr__.first);
    // }
    // void xor_reg8_inm()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = regs.registers8[byte_reg % 8]->get() ^ mem.fetch8(regs.pc);
    // }
    // void xor_mem_inm8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(mem.fetch8(regs.pc) ^ mem.load8(mdr__.first), mdr__.first);
    // }
    // void xor_mem_reg8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(regs.registers8[mdr__.second]->get() ^ mem.load8(mdr__.first), mdr__.first);
    // }
    // /////////////////////////////////////////////////////////////////////////////////////////
    // void cmp_reg8_reg8()
    // {
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     regs.flags.update(regs.registers8[byte_regs / 8]->get() - regs.registers8[byte_regs % 8]->get());
    // }
    // void cmp_reg8_mem()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     regs.flags.update(regs.registers8[mdr__.second]->get() - mem.load8(mdr__.first));
    // }
    // void cmp_reg8_inm()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     regs.flags.update(regs.registers8[byte_reg % 8]->get() - mem.fetch8(regs.pc));
    // }
    // void cmp_mem_inm8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     regs.flags.update(mem.fetch8(regs.pc) - mem.load8(mdr__.first));
    // }
    // void cmp_mem_reg8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     regs.flags.update(regs.registers8[mdr__.second]->get() - mem.load8(mdr__.first));
    // }
    // void dec_reg8()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = regs.registers8[byte_reg % 8]->get() - 1;
    // }
    // /////////////////////////////////////////////////////////////////////////////////////////
    // void mov_reg8_reg8()
    // {
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_regs / 8] = regs.registers8[byte_regs % 8]->get();
    // }
    // void mov_reg8_mem()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     *regs.registers8[mdr__.second] = mem.load8(mdr__.first);
    // }
    // void mov_reg8_inm()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = mem.fetch8(regs.pc);
    // }
    // void mov_mem_inm8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(mem.fetch8(regs.pc), mdr__.first);
    // }
    // void mov_mem_reg8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(regs.registers8[mdr__.second]->get(), mdr__.first);
    // }
    // void mov_sreg_reg8()
    // {
    //     std::cout << "Working" << std::endl;
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     *regs.sregisters[byte_regs / 8] = regs.registers32[byte_regs % 8]->get();
    // }
    // void mov_reg_sreg8()
    // {
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     *regs.registers32[byte_regs / 8] = regs.sregisters[byte_regs % 8]->get();
    // }
    // void mov_sreg_mem8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     *regs.sregisters[mdr__.second % 4] = mem.load32(mdr__.first);
    // }
    // void mov_mem_sreg8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set32(regs.sregisters[mdr__.second % 4]->get(), mdr__.first);
    // }
    // void dec_mem8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     mem.set8(mem.load8(mdr__.first) - 1, mdr__.first);
    // }
    // /////////////////////////////////////////////////////////////////////////////////////////
    // void test_reg8_reg8()
    // {
    //     u8 byte_regs = mem.fetch8(regs.pc);
    //     regs.flags.update(regs.registers8[byte_regs / 8]->get() - regs.registers8[byte_regs % 8]->get(), true);
    // }
    // void test_reg8_mem()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     regs.flags.update(regs.registers8[mdr__.second]->get() - mem.load8(mdr__.first), true);
    // }
    // void test_reg8_inm()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     regs.flags.update(regs.registers8[byte_reg % 8]->get() - mem.fetch8(regs.pc), true);
    // }
    // void test_mem_inm8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     regs.flags.update(mem.fetch8(regs.pc) - mem.load8(mdr__.first), true);
    // }
    // void test_mem_reg8()
    // {
    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     regs.flags.update(regs.registers8[mdr__.second]->get() - mem.load8(mdr__.first), true);
    // }
    // void not_reg8()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = !regs.registers8[byte_reg % 8]->get();
    // }
    // void not_mem8()
    // {
    //     u8 byte_reg = mem.fetch8(regs.pc);
    //     *regs.registers8[byte_reg % 8] = !regs.registers8[byte_reg % 8]->get();

    //     u8 byte_mdr = mem.fetch8(regs.pc);
    //     std::pair<u32, u8> mdr__ = mdr(byte_mdr, 0x00);
    //     *regs.registers8[mdr__.second % 8] = !mem.load8(mdr__.first);
    // }
};

#endif