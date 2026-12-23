// src/f4staging/f4blk_140200000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14020cc70
namespace f4m_14020cc70 {
class RefObject_14020cc70
{
public:
    virtual void v0();
    virtual void Destroy();

    uint32_t refCount;      // 0x08
};

struct Entry_14020cc70
{
    char pad[0x20];
    RefObject_14020cc70 object;     // 0x20
};

extern char DAT_1458df96c;
extern uint8_t DAT_1458df5ef;

void FUN_14000ab60(void* table, Entry_14020cc70** result) throw();

struct Ptr_14020cc70
{
    Ptr_14020cc70() throw() : entry(0) {}
    ~Ptr_14020cc70() throw()
    {
        if (entry)
        {
            RefObject_14020cc70* object = &entry->object;
            if (((_InterlockedExchangeAdd((long*)&object->refCount, -1) - 1) & 0x3ff) == 0)
                object->Destroy();
        }
    }
    Entry_14020cc70* entry;
};

bool FUN_14020cc70()
{
    Ptr_14020cc70 p;
    FUN_14000ab60(&DAT_1458df96c, &p.entry);
    bool result = false;
    if (p.entry)
        result = DAT_1458df5ef == 1;
    return result;
}
}   // namespace f4m_14020cc70

// @f4 0x14020cce0
namespace f4m_14020cce0 {
extern "C" void FUN_140241160(void* self);
extern "C" void FUN_1401e82a0(char flag);
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void FUN_140212fb0(void* self);
extern "C" void FUN_140207b10(void* self, void* a, uint8_t b, uint32_t c, uint8_t d);
extern "C" uint32_t DAT_1438cce04;
extern "C" uint32_t DAT_1458df96c;
extern "C" uint8_t DAT_1458dfe60;

struct RefCounted_14020cce0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14020cce0(void* self, uint8_t flag)
{
    FUN_140241160(&DAT_1458dfe60);
    if (DAT_1458df96c != DAT_1438cce04) {
        FUN_1401e82a0(1);
        void* result = nullptr;
        FUN_14000ab60(&DAT_1458df96c, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            FUN_140212fb0(ptr);
            FUN_140207b10(self, &result, flag, 0, 0);
            DAT_1458df96c = DAT_1438cce04;
            RefCounted_14020cce0* rc = reinterpret_cast<RefCounted_14020cce0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace f4m_14020cce0
