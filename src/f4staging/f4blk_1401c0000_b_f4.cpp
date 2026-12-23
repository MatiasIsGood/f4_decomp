// src/f4staging/f4blk_1401c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401cb9d0
namespace f4m_1401cb9d0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long DAT_145c08e70;   // live NiRefObject count
extern void* DAT_1458d4bf0;           // clone pool

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1401ca410(void* pool, void* object, uint32_t count) throw();

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    volatile long refCount;   // 0x08
};

struct NiPointer_1401cb9d0
{
    NiRefObject* object;
};

// src: RTTI (BSCloneReserver, virtual slot 0: deleting destructor)
class BSCloneReserver : public NiRefObject
{
public:
    virtual ~BSCloneReserver()
    {
        if (object.object && count && DAT_1458d4bf0)
            FUN_1401ca410(DAT_1458d4bf0, object.object, count);
        NiRefObject* held = object.object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    void* FUN_1401cb9d0(uint32_t flags);

    NiPointer_1401cb9d0 object;   // 0x10
    uint32_t count;               // 0x18
};

// Destroys the reserver (returning its reserved clones to the pool) and frees it when bit 0 is set.
void* BSCloneReserver::FUN_1401cb9d0(uint32_t flags)
{
    this->BSCloneReserver::~BSCloneReserver();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1401cb9d0
