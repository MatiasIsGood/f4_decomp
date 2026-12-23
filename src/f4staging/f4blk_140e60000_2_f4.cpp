// src/f4staging/f4blk_140e60000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e62ae0
namespace f4m_140e62ae0 {
extern uint32_t DAT_142d1076c;

class Ref_140e62ae0
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T>
class NiPointer_140e62ae0
{
public:
    NiPointer_140e62ae0(T* p) : object(p) { if (object) _InterlockedIncrement(&object->refCount); }
    ~NiPointer_140e62ae0() { T* p = object; if (p && _InterlockedDecrement(&p->refCount) == 0) p->DeleteThis(); }
    T* object;
};

struct Owner_140e62ae0
{
    char pad[0x26c];
    uint32_t id;    // 0x26c
};

void FUN_140e62960(Owner_140e62ae0* self, void* a, Ref_140e62ae0* b);
// Out-parameter filled by the lookup; the handle is passed in and may be replaced.
struct Lookup_140e62ae0
{
    Lookup_140e62ae0(Ref_140e62ae0* r) : ref(r) {}
    NiPointer_140e62ae0<Ref_140e62ae0> ref;   // 0x00
    uint32_t flags;                           // 0x08
};

void FUN_1409bfff0(uint32_t id, Lookup_140e62ae0* result);

void FUN_140e62ae0(Owner_140e62ae0* self, void* a, Ref_140e62ae0* b)
{
    if (self->id == DAT_142d1076c)
    {
        FUN_140e62960(self, a, b);
    }
    else
    {
        Lookup_140e62ae0 result(b);
        FUN_1409bfff0(self->id, &result);
    }
}
}   // namespace f4m_140e62ae0
