#include "ram.hpp"

void Ram::load(u8 __array[], size_t __size)
{
#if WAITTIME
    for (size_t i = 0; i < __size; i++)
        buffer[i] = __array[i];
    // algoritm::copy<u8>(this->__array__, __array, this->__size__, __size);
#endif
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
}
void Ram::set8(size_t direction, numbers::byte _byte)
{
    buffer[direction] = _byte.number();
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
}
void Ram::set16(size_t direction, numbers::word _word)
{
    buffer[direction] = _word.low.number();
    buffer[direction + 1] = _word.higth.number();
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
}
numbers::byte Ram::get8(size_t direction)
{
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
    return buffer[direction];
}
numbers::word Ram::get16(size_t direction)
{
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
    return numbers::word(numbers::word::union16(buffer[direction], buffer[direction + 1]));
}
void Ram::push(size_t &direction, numbers::byte _byte)
{
    buffer[direction] = _byte.number();
    direction++;
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
}
void Ram::push(size_t &direction, numbers::word _word)
{
    buffer[direction] = _word.higth.number();
    buffer[direction + 1] = _word.low.number();
    direction += 2;
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
}
numbers::byte Ram::pop8(size_t &direction)
{
    direction--;
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
    return buffer[direction];
}
numbers::word Ram::pop16(size_t &direction)
{
    direction -= 2;
#if WAITTIME
    if (periodo != 0)
        chrono::sleep<chrono::nanoseconds>(periodo);
#endif
    return numbers::word(buffer[direction + 1], buffer[direction]);
}