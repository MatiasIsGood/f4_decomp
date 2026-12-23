#include "f4_common.h"

void FUN_1414d7200(void* allocator, void* array, int elemSize);

struct PlacementTag_14080bcb0;
inline void* operator new(size_t, PlacementTag_14080bcb0* p) { return p; }
inline void operator delete(void*, PlacementTag_14080bcb0*) {}

struct Elem_FUN_14171d840
{
    char data[24];
    Elem_FUN_14171d840(const Elem_FUN_14171d840* src);
};

struct Array_14080bcb0
{
    Elem_FUN_14171d840* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void FUN_14080bcb0(void* allocator, const Elem_FUN_14171d840* value);
};


void Array_14080bcb0::FUN_14080bcb0(void* allocator, const Elem_FUN_14171d840* value)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, this, 24);
    new ((PlacementTag_14080bcb0*)&data[size]) Elem_FUN_14171d840(value);
    ++size;
}
