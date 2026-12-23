// src/f4staging/f4blk_141110000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141118140
namespace f4m_141118140 {
extern "C" void FUN_14108bbf0(void* self, void* value);

struct FUN_141118140_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_141118140(FUN_141118140_Struct* self, void* out)
{
    FUN_14108bbf0(out, self->unk00);
    FUN_14108bbf0(out, self->unk08);
    FUN_14108bbf0(out, self->unk10);
    FUN_14108bbf0(out, self->unk18);
}
}   // namespace f4m_141118140

// @f4 0x141118190
namespace f4m_141118190 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

class RefObj_141118190 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

// CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Load
extern RefObj_141118190* FUN_14108b190(void* apLoadGameBuffer) throw();

// src: PC_PDB_2019 0x141118190
class CombatBehaviorFlank {
public:
    RefObj_141118190* spPath;                       // 0x00
    RefObj_141118190* spAimController;              // 0x08
    RefObj_141118190* spTargetLocationSearch;       // 0x10
    RefObj_141118190* spTargetLocationSearchResult; // 0x18
    void LoadGame(void* apLoadGameBuffer);
};

void CombatBehaviorFlank::LoadGame(void* apLoadGameBuffer)
{
    RefObj_141118190* n = FUN_14108b190(apLoadGameBuffer);
    RefObj_141118190* old = spPath;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spPath = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = FUN_14108b190(apLoadGameBuffer);
    old = spAimController;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spAimController = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = FUN_14108b190(apLoadGameBuffer);
    old = spTargetLocationSearch;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spTargetLocationSearch = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
    n = FUN_14108b190(apLoadGameBuffer);
    old = spTargetLocationSearchResult;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->ref);
        spTargetLocationSearchResult = n;
        if (old && AtomicDecrement(&old->ref) == 0) old->FUN_Destroy();
    }
}
}   // namespace f4m_141118190

// @f4 0x141118ad0
namespace f4m_141118ad0 {
// The receiver of the collected values.  src: reasoned name
struct Collector;

// A node with four collected pointers.  src: reasoned name
struct CollectSource {
    void* first;   // +0x00
    void* second;  // +0x08
    void* third;   // +0x10
    void* fourth;  // +0x18
};

// Forwards one value to the collector.  src: reasoned name
extern "C" void FUN_14108bbf0(Collector* collector, void* value);

// Collects the node's four values in the engine's order.  src: reasoned name
void CollectValues(CollectSource* self, Collector* collector)
{
    FUN_14108bbf0(collector, self->first);
    FUN_14108bbf0(collector, self->fourth);
    FUN_14108bbf0(collector, self->second);
    FUN_14108bbf0(collector, self->third);
}
}   // namespace f4m_141118ad0

// @f4 0x141118b20
namespace f4m_141118b20 {
extern "C" void* FUN_14108b190(void* self);

struct Cls_141118b20 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct RefCounted_141118b20 {
    uint8_t unk00[8];
    volatile long refCount;
};

static inline void Assign_141118b20(void** slot, void* value)
{
    void* old = *slot;
    if (old != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_141118b20*>(value)->refCount);
        }
        *slot = value;
        if (old != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_141118b20*>(old)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
}

extern "C" void FUN_141118b20(Cls_141118b20* self, void* arg)
{
    void* r = FUN_14108b190(arg);
    Assign_141118b20(&self->unk00, r);

    r = FUN_14108b190(arg);
    Assign_141118b20(&self->unk18, r);

    r = FUN_14108b190(arg);
    Assign_141118b20(&self->unk08, r);

    r = FUN_14108b190(arg);
    Assign_141118b20(&self->unk10, r);
}
}   // namespace f4m_141118b20
