// src/f4staging/f4blk_140e00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140e0e060
namespace f4m_140e0e060 {
template <typename T>
class BSTEventSink;

template <typename T, typename Alloc>
class BSTArray {
public:
    Alloc alloc;
    BSTArrayBase base;

    uint32_t Find(const T& item) const {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xFFFFFFFFu) {
                break;
            }
            if (((const T*)alloc.data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Alloc> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            T* slot = (T*)alloc.data + idx;
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }

    void Remove(uint32_t idx, uint32_t count) {
        uint32_t avail = base.size - idx - 1;
        uint32_t moveCount = (avail < count) ? avail : count;
        base.MoveItems(alloc.data, idx, base.size - moveCount, moveCount, sizeof(T));
        base.size -= 1;
    }
};

namespace Bleedout {
struct Event;
}

template <typename T>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingAdd;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingRemove;
    uint8_t notifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<Bleedout::Event>::RegisterSink(BSTEventSink<Bleedout::Event>* sink) {
    if (!sink) {
        return;
    }
    lock.Lock();
    if (notifying > 0) {
        if (pendingAdd.Find(sink) == 0xFFFFFFFFu) {
            pendingAdd.Add(sink);
        }
    } else {
        if (sinks.Find(sink) == 0xFFFFFFFFu) {
            sinks.Add(sink);
        }
    }
    uint32_t remIdx = pendingRemove.Find(sink);
    if (remIdx != 0xFFFFFFFFu) {
        pendingRemove.Remove(remIdx, 1);
    }
    lock.Unlock();
}
}   // namespace f4m_140e0e060

// @f4 0x140e0e210
namespace f4m_140e0e210 {
template <typename T>
class BSTEventSink;

template <typename T, typename Alloc>
class BSTArray {
public:
    Alloc alloc;
    BSTArrayBase base;

    uint32_t Find(const T& item) const {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xFFFFFFFFu) {
                break;
            }
            if (((const T*)alloc.data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Alloc> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            T* slot = (T*)alloc.data + idx;
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }

    void Remove(uint32_t idx, uint32_t count) {
        uint32_t avail = base.size - idx - 1;
        uint32_t moveCount = (avail < count) ? avail : count;
        base.MoveItems(alloc.data, idx, base.size - moveCount, moveCount, sizeof(T));
        base.size -= 1;
    }
};

namespace ContractedDisease {
struct Event;
}

template <typename T>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingAdd;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingRemove;
    uint8_t notifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<ContractedDisease::Event>::RegisterSink(BSTEventSink<ContractedDisease::Event>* sink) {
    if (!sink) {
        return;
    }
    lock.Lock();
    if (notifying > 0) {
        if (pendingAdd.Find(sink) == 0xFFFFFFFFu) {
            pendingAdd.Add(sink);
        }
    } else {
        if (sinks.Find(sink) == 0xFFFFFFFFu) {
            sinks.Add(sink);
        }
    }
    uint32_t remIdx = pendingRemove.Find(sink);
    if (remIdx != 0xFFFFFFFFu) {
        pendingRemove.Remove(remIdx, 1);
    }
    lock.Unlock();
}
}   // namespace f4m_140e0e210

// @f4 0x140e0e3c0
namespace f4m_140e0e3c0 {
namespace Bleedout
{
    struct Event;
}

template <class T>
class BSTEventSink;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140e0e3c0
template <>
void BSTArray<BSTEventSink<Bleedout::Event>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int tailCount = size - aiIndex - aiHowMany;
    unsigned int moveCount = tailCount < aiHowMany ? tailCount : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSink<Bleedout::Event>*));
    size -= aiHowMany;
}
}   // namespace f4m_140e0e3c0

// @f4 0x140e0e420
namespace f4m_140e0e420 {
namespace ContractedDisease
{
    struct Event;
}

template <class T>
class BSTEventSink;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140e0e420
template <>
void BSTArray<BSTEventSink<ContractedDisease::Event>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int tailCount = size - aiIndex - aiHowMany;
    unsigned int moveCount = tailCount < aiHowMany ? tailCount : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSink<ContractedDisease::Event>*));
    size -= aiHowMany;
}
}   // namespace f4m_140e0e420

// @f4 0x140e0e4a0
namespace f4m_140e0e4a0 {
struct Functor {
    void* vt;
    void* arr;
};

struct Arr {
    void** items;
    uint32_t m08;
    uint32_t m0C;
    uint32_t count;
};

struct Obj {
    BSSpinLock lock;
    Arr arr08;
    Arr arr20;
    Arr arr38;
    uint8_t flag50;
};

extern "C" void* DAT_142c4a948;
extern "C" uint32_t FUN_141b10d80(uint32_t* count, Functor* f, uint32_t cap, uint32_t elemSize);
extern "C" void FUN_140e0e3c0(Arr* arr, uint32_t idx, uint32_t n);
extern "C" void FUN_141b10d10(uint32_t* count, void** items, uint32_t idx, uint32_t newCount, uint32_t cnt, uint32_t elemSize);

void FUN_140e0e4a0(Obj* self, void* arg2) {
    if (!arg2) {
        return;
    }
    self->lock.Lock();
    if (self->flag50 > 0) {
        Arr* a = &self->arr38;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                goto found_or_remove;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            goto found_or_remove;
        }
        Functor f;
        f.vt = &DAT_142c4a948;
        f.arr = a;
        uint32_t pos = FUN_141b10d80(&a->count, &f, a->m08, 8);
        if (pos != (uint32_t)-1) {
            void** slot = &a->items[pos];
            if (slot) {
                *slot = arg2;
            }
        }
    } else {
        Arr* a = &self->arr08;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                break;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            FUN_140e0e3c0(a, idx, 1);
        }
    }
found_or_remove:
    uint32_t n2 = self->arr20.count;
    uint32_t idx2 = (uint32_t)-1;
    for (uint32_t i = 0; i < n2; ++i) {
        if (idx2 != (uint32_t)-1) {
            break;
        }
        if (self->arr20.items[i] == arg2) {
            idx2 = i;
        }
    }
    if (idx2 != (uint32_t)-1) {
        uint32_t rem = n2 - idx2 - 1;
        uint32_t cnt = rem < 1 ? rem : 1;
        FUN_141b10d10(&self->arr20.count, self->arr20.items, idx2, n2 - cnt, cnt, 8);
        --self->arr20.count;
    }
    self->lock.Unlock();
}
}   // namespace f4m_140e0e4a0

// @f4 0x140e0e640
namespace f4m_140e0e640 {
struct Functor {
    void* vt;
    void* arr;
};

struct Arr {
    void** items;
    uint32_t m08;
    uint32_t m0C;
    uint32_t count;
};

struct Obj {
    BSSpinLock lock;
    Arr arr08;
    Arr arr20;
    Arr arr38;
    uint8_t flag50;
};

extern "C" void* DAT_142c4a948;
extern "C" uint32_t FUN_141b10d80(uint32_t* count, Functor* f, uint32_t cap, uint32_t elemSize);
extern "C" void FUN_140e0e420(Arr* arr, uint32_t idx, uint32_t n);
extern "C" void FUN_141b10d10(uint32_t* count, void** items, uint32_t idx, uint32_t newCount, uint32_t cnt, uint32_t elemSize);

void FUN_140e0e640(Obj* self, void* arg2) {
    if (!arg2) {
        return;
    }
    self->lock.Lock();
    if (self->flag50 > 0) {
        Arr* a = &self->arr38;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                goto found_or_remove;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            goto found_or_remove;
        }
        Functor f;
        f.vt = &DAT_142c4a948;
        f.arr = a;
        uint32_t pos = FUN_141b10d80(&a->count, &f, a->m08, 8);
        if (pos != (uint32_t)-1) {
            void** slot = &a->items[pos];
            if (slot) {
                *slot = arg2;
            }
        }
    } else {
        Arr* a = &self->arr08;
        uint32_t n = a->count;
        uint32_t idx = (uint32_t)-1;
        for (uint32_t i = 0; i < n; ++i) {
            if (idx != (uint32_t)-1) {
                break;
            }
            if (a->items[i] == arg2) {
                idx = i;
            }
        }
        if (idx != (uint32_t)-1) {
            FUN_140e0e420(a, idx, 1);
        }
    }
found_or_remove:
    uint32_t n2 = self->arr20.count;
    uint32_t idx2 = (uint32_t)-1;
    for (uint32_t i = 0; i < n2; ++i) {
        if (idx2 != (uint32_t)-1) {
            break;
        }
        if (self->arr20.items[i] == arg2) {
            idx2 = i;
        }
    }
    if (idx2 != (uint32_t)-1) {
        uint32_t rem = n2 - idx2 - 1;
        uint32_t cnt = rem < 1 ? rem : 1;
        FUN_141b10d10(&self->arr20.count, self->arr20.items, idx2, n2 - cnt, cnt, 8);
        --self->arr20.count;
    }
    self->lock.Unlock();
}
}   // namespace f4m_140e0e640

// @f4 0x140e0e7e0
namespace f4m_140e0e7e0 {
// Layouts below carry only what addHit needs; offsets are real, names marked "Unknown" are unidentified.

struct hknpBodyId
{
    int32_t m_serialAndIndex;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint32_t m_shapeKey;
        uint16_t m_shapeMaterialId;
        uint32_t m_shapeCollisionFilterInfo;
        uint64_t m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;  // hknpCollisionQueryType::Enum
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    hknpBodyId m_id;
    uint32_t uiUnknown64;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // Scoped read access; the helper name is a guess (inlined, no out-of-line copy found).
    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadScope() { m_check.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpBSWorld
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;
    hknpBody* m_bodies;
    uint64_t uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50;
    uint64_t uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80;
    uint64_t uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0;
    uint64_t uiUnknownB8, uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0;
    uint64_t uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110;
    uint64_t uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140;
    uint64_t uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170;
    uint64_t uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    uint64_t uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0;
    uint64_t uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200;
    uint64_t uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230;
    uint64_t uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260;
    uint64_t uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290;
    uint64_t uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0;
    uint64_t uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0;
    uint64_t uiUnknown2F8, uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320;
    uint64_t uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350;
    uint64_t uiUnknown358, uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380;
    uint64_t uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0;
    uint64_t uiUnknown3B8, uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0;
    uint64_t uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410;
    uint64_t uiUnknown418, uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440;
    uint64_t uiUnknown448, uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470;
    uint64_t uiUnknown478, uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0;
    uint64_t uiUnknown4A8, uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0;
    uint64_t uiUnknown4D8, uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500;
    uint64_t uiUnknown508, uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530;
    uint64_t uiUnknown538, uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560;
    uint64_t uiUnknown568, uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590;
    uint64_t uiUnknown598, uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0;
    uint64_t uiUnknown5C8, uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0;
    uint64_t uiUnknown5F8, uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620;
    uint64_t uiUnknown628, uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650;
    uint64_t uiUnknown658, uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680;
    uint64_t uiUnknown688;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    // Inlined body lookup under the world's read-access check (name is a guess).
    const hknpBody& getBody(hknpBodyId id)
    {
        hknpThreadSafetyCheck::ReadScope kScope(m_threadSafetyCheck);
        return m_bodies[id.m_serialAndIndex];
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t uiUnknown08, uiUnknown10;
    uint16_t uiUnknown18;
    uint8_t cFormType;
    uint8_t ucUnknown1B;
    uint32_t uiUnknown1C;
};

class TESObjectREFR : public TESForm
{
public:
    uint64_t uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8, uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8;
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08, uiUnknown10;
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0  // enumerator name guessed
};

class ActorState
{
public:
    // Slots 0x00-0x110 are not identified here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE eState);  // +118, ActorState::SetSitSleepState forwards here
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;      // +120, Actor::DoGetSitSleepState

public:
    uint64_t uiUnknown08;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& body);
};

class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint64_t uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190;
    uint64_t uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0;
    uint64_t uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250;
    uint64_t uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0;
    uint64_t uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    void* pEditorLocation;
    AIProcess* pCurrentProcess;
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId id);
}

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void __first_virtual_table_function__();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    uint64_t uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30;
    uint64_t uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60;
    uint64_t uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    hknpBSWorld* m_world;
};

namespace {

class hknpBSIgnorePoseBoundForActorsInFurnitureCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
};

// src: PC_PDB_2019 0x140e0e7e0
void hknpBSIgnorePoseBoundForActorsInFurnitureCollector::addHit(const hknpCollisionResult& hit)
{
    if ((hit.m_hitBodyInfo.m_shapeCollisionFilterInfo & 0x7f) == 8)
    {
        const hknpBody& body = m_world->getBody(hit.m_hitBodyInfo.m_bodyId);
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*m_world, body.m_id);
        if (pRef)
        {
            Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
            if (pActor)
            {
                bhkNPCollisionObject* pPoseBound = pActor->pCurrentProcess ? pActor->pCurrentProcess->GetPoseBound() : 0;
                bhkNPCollisionObject* pHitObject = bhkNPCollisionObject::Getbhk(body);
                if (pHitObject && pHitObject == pPoseBound && pActor->GetSitSleepState() != SIT_SLEEP_STATE_NORMAL)
                    return;
            }
        }
    }
    hknpClosestHitCollector::addHit(hit);
}

}
}   // namespace f4m_140e0e7e0

// @f4 0x140e0ea00
namespace f4m_140e0ea00 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e0ea00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e0ea00

// @f4 0x140e0ea50
namespace f4m_140e0ea50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e0ea50(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e0ea50
