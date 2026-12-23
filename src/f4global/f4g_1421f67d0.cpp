#include "f4_common.h"

// src: PC_PDB_2019 0x1421f67d0

class MemoryAllocator
{
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void* Allocate(void const* ptr, unsigned long long size, unsigned int* align);
};

extern MemoryAllocator* DAT_146577eb0;

namespace Scaleform
{
    template<int N>
    class AllocatorBaseLH
    {
    public:
        static void* Alloc(void const* ptr, unsigned long long size, char const* file,
            unsigned int line);
    };

    template<int N>
    void* AllocatorBaseLH<N>::Alloc(void const* ptr, unsigned long long size, char const* file,
        unsigned int line)
    {
        unsigned int alignment = N;
        return DAT_146577eb0->Allocate(ptr, size, &alignment);
    }

    template class AllocatorBaseLH<264>;
}