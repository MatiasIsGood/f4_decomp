#include "f4_common.h"
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
#include <deque>

void* FUN_1400030d0(size_t size);
void FUN_140003110(void* memory);

struct DequeElement {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

inline void* operator new(size_t size)
{
    return FUN_1400030d0(size);
}

inline void operator delete(void* memory)
{
    FUN_140003110(memory);
}

// src: string in the executable ("deque<T> too long")
template void std::deque<DequeElement>::_Growmap(size_t);
