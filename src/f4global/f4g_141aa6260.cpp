#include "f4_common.h"

struct ReserveResult_141aa6260
{
    int m_enum;
    ReserveResult_141aa6260() {}
    ReserveResult_141aa6260(const ReserveResult_141aa6260& o) : m_enum(o.m_enum) {}
};

class hkMemoryAllocator;
extern char DAT_14382a4d8[];

ReserveResult_141aa6260 FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
void FUN_1414d7200(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct PlacementTag {};
inline void* operator new(size_t, void* p, PlacementTag) { return p; }
inline void operator delete(void*, void*, PlacementTag) {}

struct Indenter_141aa6260
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void reserve(int n)
    {
        FUN_1414d7140(*reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d8), this, n, 1);
    }
    __forceinline void pushBack(char c)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(*reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d8), this, 1);
        char* p = m_data + m_size; __assume(p != 0); new (p, PlacementTag()) char(c);
        m_size++;
    }
};

// src: PC_PDB_2019 0x141aa6260
Indenter_141aa6260* FUN_141aa6260(Indenter_141aa6260* self)
{
    self->m_data = 0;
    self->m_size = 0;
    self->m_capacityAndFlags = 0x80000000;
    self->reserve(64);
    self->pushBack(0);
    return self;
}
