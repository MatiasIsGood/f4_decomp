#include "f4_common.h"

// src: PC_PDB_2019 0x142180430

// The global memory router; only the allocation slot this wrapper reaches is described.
class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void* Alloc(const void* p, unsigned __int64 size, const int* alignment);  // 0x70
};

extern MemoryRouter* DAT_146577eb0;

namespace Scaleform
{

template <int Alignment>
class AllocatorBaseLH
{
public:
    static void* Alloc(const void* p, unsigned __int64 size, const char* file, int line)
    {
        int alignment = Alignment;
        return DAT_146577eb0->Alloc(p, size, &alignment);
    }
};

}  // namespace Scaleform

template class Scaleform::AllocatorBaseLH<328>;
