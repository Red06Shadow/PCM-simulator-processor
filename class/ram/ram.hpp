#include <stda/system/memory/memory.hpp>
#include <stda/standart/numbers.hpp>
#include <stda/standart/utilitys.hpp>
#include <stda/algoritm/algoritm.hpp>
#include <stda/system/time/time.hpp>

#ifndef RAM
#define RAM

#define WAITTIME true

class Ram
{
private:
#if WAITTIME
    size_t periodo;
#endif
    trails<u8> buffer;
    void fill(u8 value = 0) {
        for (auto &&i : buffer)
            i = value;
    }
public:
    Ram() : buffer(64 * 64) {fill();}
    Ram(size_t _size) : buffer(_size) {fill();}
#if WAITTIME
    Ram(size_t _size, size_t _periodo) : buffer(_size), periodo(_periodo) {fill();}
#endif
    void load(u8 __array[], size_t __size);
    void set8(size_t direction, numbers::byte _byte);
    void set16(size_t direction, numbers::word _word);
    /////////////////////////////////////////////////
    size_t size() {return buffer.size();}
    numbers::byte get8(size_t direction);
    numbers::word get16(size_t direction);
    void push(size_t& direction, numbers::byte _byte);
    void push(size_t& direction, numbers::word _word);
    numbers::byte pop8(size_t& direction);
    numbers::word pop16(size_t& direction);
    void view(size_t _begin, size_t _end) {
        memory::vmemory((*buffer) + _begin, _end);
    }
    ~Ram() {}
};
#endif

