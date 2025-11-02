#include <nucleo/nucleo.hpp>
#include <io/io.hpp>
#include <ram/ram.hpp>
#include <thread>
#include <queue>

#define INI_SETUP 0xfc0
#define INI_SECTION_STACK 0xecf
#define INI_STACK_POINTER 0xecf

class initialize_ram
{
public:
    size_t pos;
    std::initializer_list<u8> list;
    initialize_ram(size_t _pos = 0, std::initializer_list<u8> _list = {}) : pos(_pos), list(_list) {}
    ~initialize_ram() {}
};

class initialize_regs
{
public:
    std::initializer_list<utilitys::pair<Registers::id, size_t>> list;
    initialize_regs(std::initializer_list<utilitys::pair<Registers::id, size_t>> _list = {}) : list(_list) {}
    ~initialize_regs() {}
};

class Cpu
{
private:
    static Ram *ram;
#define MAX 2
    static Nucleo *nucleos[MAX];
    static std::thread *activos[MAX];
    static IOManager inputoutput;
    static void handle(Nucleo &nucleo, bool &power);
    static bool pause(u8 id);
    static bool debug_, power, uselecturequeue;
    inline static size_t per;
    inline static bool repsCMD = true;
    inline static std::queue<u8> coladeejecucion;

public:
    static void configure(bool debug, size_t periodeofn, std::initializer_list<initialize_ram> bytesmemory = {}, std::initializer_list<initialize_regs> nregisters = {})
    {
        debug_ = debug;
        per = periodeofn;
        ram = new Ram(4096, 3);
        for (u8 i = 0; i < MAX; i++)
        {
            nucleos[i] = new Nucleo(ram, i, per);
            nucleos[i]->regs.pc = INI_SETUP;
            for (auto &&k : (nregisters.begin() + i)->list)
            {
                if (k.firts >= Registers::id::AX)
                    *nucleos[i]->regs.registers16[static_cast<u8>(k.firts) - 8] = k.second;
                else
                    *nucleos[i]->regs.registers8[static_cast<u8>(k.firts)] = (u8)k.second;
            }
            coladeejecucion.push(i);
        }
        for (auto &&i : bytesmemory)
        {
            size_t ptt = i.pos;
            for (auto &&k : i.list)
                ram->set8(ptt++, k);
        }
        nucleos[0]->regs.sp = INI_STACK_POINTER;
        nucleos[0]->regs.ss = INI_SECTION_STACK;
    }
    static void powerOn()
    {
        std::cout << "Encendiendo PC" << std::endl;
        std::cout << "Estabilizar voltajes..." << std::endl;
        std::cout << "Estabilizar cristales..." << std::endl;
        chrono::sleep<chrono::milliseconds>(5);
        std::cout << "Iniciando nucleo 0 principal..." << std::endl;
        std::cout << "Sinconizando relojes de RAM..." << std::endl;
        chrono::sleep<chrono::milliseconds>(10);
        power = 1;
    }
    static void update()
    {
        for (u8 i = 0; i < MAX; i++)
            activos[i] = new std::thread(handle, std::ref(*nucleos[i]), std::ref(power));
        while (power)
            ;
        // handle(*nucleos[0], power);
        powerOff();
    }
    static bool command(Nucleo *n = nullptr, size_t clock = 0)
    {
        std::string comand = "\0";
        std::cout << "?: ";
        std::getline(std::cin, comand);
        if (comand == "mem")
        {
            ram->view(0, ram->size());
            return true;
        }
        else if (comand == "reg")
        {
            if (n == nullptr)
            {
                u8 i;
                std::cout << "?Id Nucleo: ";
                std::cin >> i;
                std::cin.ignore(std::streamsize(-1), '\n');
                nucleos[i % 8]->check();
            }
            else
            {
                n->check();
            }
            return true;
        }
        else if (comand == "clk")
        {
            std::cout << clock << " ms" << std::endl;
            return true;
        }
        else if (comand == "off")
        {
            power = false;
            return true;
        }
        else if (comand == "exi")
        {
            return false;
        }
        else if (comand == "cls")
        {
            system("cls");
            return true;
        }
        else
        {
            std::cout << "Operacion invalida: " + comand << std::endl;
            return true;
        }
    }
    static void powerOff()
    {
        for (auto &&i : activos)
        {
            if (i != nullptr)
                if (i->joinable())
                    i->join();
        }
    }
};