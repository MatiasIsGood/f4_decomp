// src/f4staging/f4blk_142220000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422200d0
namespace f4m_1422200d0 {
// src: PC_PDB_2019 0x1422200d0
// Scaleform ConstructorMov<AS3::Instances::fl_events::EventDispatcher::Listener>::DestructArray: destroys count
// listeners (releasing their handler values), last first.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* V1;
    void* V2;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
    struct Listener
    {
        int Priority;
        bool UseWeakRef;
        Value mFunction;
    };
};
}
}
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<GFx::AS3::Instances::fl_events::EventDispatcher::Listener>::DestructArray(GFx::AS3::Instances::fl_events::EventDispatcher::Listener* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Listener();
}
}
}   // namespace f4m_1422200d0

// @f4 0x142220b70
namespace f4m_142220b70 {
extern void FUN_1420d1b30(uint64_t, uint64_t);
extern void FUN_1422213c0(uint64_t, uint64_t, uint64_t);

uint8_t FUN_142220b70(uint64_t argument1,int64_t argument2,uint64_t argument3)
{
  FUN_1420d1b30((uint64_t)(argument2 + 0x50), (uint64_t)(argument1));
  FUN_1422213c0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return ~(*(uint8_t *)(argument2 + 0x5c) >> 2) & 1;
}
}   // namespace f4m_142220b70
