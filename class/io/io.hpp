#include <stda/system/files/url/url.hpp>
#include <stda/system/time/time.hpp>
#include <stda/system/logs/logs.hpp>
#include <stda/standart/numbers.hpp>
#include <stda/standart/utilitys.hpp>
#include <stda/algoritm/algoritm.hpp>

#ifndef IOS
#define IOS

class IOcontainer
{
public:
    numbers::word *_register;
    bool *signal;
    numbers::byte *operation;
    IOcontainer() : _register(nullptr), signal(nullptr), operation(nullptr) {}
    IOcontainer(numbers::word *__register, bool *_signal, numbers::byte *_operation) : _register(__register), signal(_signal), operation(_operation) {}
    ~IOcontainer() {}
};

typedef void (*controlermicrochips)(IOcontainer &container);

class IOManager
{
public:
    static controlermicrochips chips[8];
    static bool singals[8];
    IOManager() {}
    void conect(controlermicrochips controler, u8 id);
    void access(u8 id, IOcontainer& container);
    void disconect(u8 id);
    ~IOManager() {}
};

#endif