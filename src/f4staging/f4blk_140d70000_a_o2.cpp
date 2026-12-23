// src/f4staging/f4blk_140d70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <algorithm>

// @f4 0x140d7a080
namespace f4m_140d7a080 {
extern "C" void* FUN_140e72d50(void* self);
extern "C" float FUN_141d99310(void* self);
extern "C" float FUN_140dccfe0(void* self, float a, float b);
extern "C" void FUN_140d79eb0(void* self, float a, uint32_t b);
extern "C" void FUN_140438760(float value);
extern "C" float DAT_142c5fdb0;
extern "C" void* DAT_1459d6fd0;

struct Cls_140d7a080 {
    uint8_t unk00[0x300];
    void* unk300;
};

extern "C" void FUN_140d7a080(Cls_140d7a080* self)
{
    void* p = self->unk300;
    if (p == nullptr) {
        return;
    }
    void* r = FUN_140e72d50(p);
    if (r == nullptr) {
        return;
    }
    float v = FUN_141d99310(r);
    float f = FUN_140dccfe0(self, v, DAT_142c5fdb0);
    if (f > 0.0f) {
        FUN_140d79eb0(self, f, 0);
        if (self == DAT_1459d6fd0) {
            FUN_140438760(f);
        }
    }
}
}   // namespace f4m_140d7a080

// @f4 0x140d7a370
namespace f4m_140d7a370 {
// Actor::RestoreFullHealthAndConditions: heals all health damage, the radiation of non-players and every
// damaged condition.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(data); return iterator(p); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

};

class ActorValueInfo;

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};

// src: PC_PDB_2019 (ActorValue: health at 0xd8, rads at 0x1d0, the conditions at 0x438)
class ActorValue
{
public:
    char cPad00[0xd8];
    ActorValueInfo* pHEALTH;                                    // 0d8
    char cPadE0[0x1d0 - 0xe0];
    ActorValueInfo* pRADS;                                      // 1d0
    char cPad1D8[0x438 - 0x1d8];
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionsA;   // 438
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValueOwner virtuals: GetModifier at 0x38, RestoreActorValue at 0x40)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);
};

// Stand-in for the bases before TESObjectREFR's ActorValueOwner (0x58 bytes).
class TESObjectREFRHead
{
public:
    virtual ~TESObjectREFRHead();
    char cPad08[0x58 - 8];
};

class Actor : public TESObjectREFRHead, public ActorValueOwner
{
public:
    void RestoreFullHealthAndConditions();
};

// src: PC_PDB_2019 (TESDataHandler: bClearingData at 0x100d)
class TESDataHandler
{
public:
    char cPad00[0x100d];
    bool bClearingData;     // 100d
};

extern TESDataHandler* DAT_1458cf080;   // the data handler
extern Actor* DAT_1459d6fd0;            // the player

// src: PC_PDB_2019 0x140d7a370
void Actor::RestoreFullHealthAndConditions()
{
    if (DAT_1458cf080->bClearingData)
        return;

    const ActorValueInfo& health = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
    float fdamage = GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, health);
    if (!(fdamage >= 0.0f))
    {
        const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH;
        RestoreActorValue(info, 1.0f - fdamage);
    }

    if (this != DAT_1459d6fd0)
    {
        const ActorValueInfo& rads = *BSTSingletonImplicit<ActorValue>::QInstance().pRADS;
        fdamage = GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, rads);
        if (fdamage > 0.0f)
        {
            const ActorValueInfo& info = *BSTSingletonImplicit<ActorValue>::QInstance().pRADS;
            RestoreActorValue(info, fdamage + 1.0f);
        }
    }

    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>& conditions = BSTSingletonImplicit<ActorValue>::QInstance().ConditionsA;
    // Q14: begin and end taken into locals first (as arguments MSVC evaluates end() before begin())
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::iterator itBegin = conditions.begin();
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>::iterator itEnd = conditions.end();
    std::for_each(itBegin, itEnd, [&](ActorValueInfo* apCondition)
    {
        if (apCondition)
        {
            fdamage = GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, *apCondition);
            if (!(fdamage >= 0.0f))
                RestoreActorValue(*apCondition, 1.0f - fdamage);
        }
    });
    // Q14: a loop that never runs; it compiles away, but its 16-byte aligned head stays as the padding before the shared epilogue
    for (int i = 0; i < 0; ++i)
    {
    }
}
}   // namespace f4m_140d7a370

// @f4 0x140d7a520
namespace f4m_140d7a520 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

unsigned char FUN_14014ca70(unsigned __int64);

unsigned int FUN_140d7a520(Object* apThis)
{
	unsigned char r0 = FUN_14014ca70(apThis->ue0 + 0xf8);
	return (unsigned char)r0;
}
}   // namespace f4m_140d7a520

// @f4 0x140d7a550
namespace f4m_140d7a550 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

unsigned char FUN_14014cbf0(unsigned __int64);

unsigned int FUN_140d7a550(Object* apThis)
{
	unsigned char r0 = FUN_14014cbf0(apThis->ue0 + 0xf8);
	return (unsigned char)r0;
}
}   // namespace f4m_140d7a550

// @f4 0x140d7a580
namespace f4m_140d7a580 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

unsigned char FUN_14014cc40(unsigned __int64);

unsigned int FUN_140d7a580(Object* apThis)
{
	unsigned char r0 = FUN_14014cc40(apThis->ue0 + 0xf8);
	return (unsigned char)r0;
}
}   // namespace f4m_140d7a580

// @f4 0x140d7a670
namespace f4m_140d7a670 {
struct Callable_140d7a670 {
    virtual void unk00();
    virtual float unk08(void* context);
};

struct Owner_140d7a670 {
    uint8_t unk00[0x58];
    Callable_140d7a670 callable;
};

struct Engine_140d7a670 {
    uint8_t unk00[0x100];
    void* context;
};

extern Owner_140d7a670* DAT_1459d6fd0;

Engine_140d7a670* FUN_14006b1f0();
int FUN_14065ddc0(int64_t value);

int FUN_140d7a670(Owner_140d7a670* owner)
{
    if (owner == DAT_1459d6fd0) {
        return 3;
    }
    Engine_140d7a670* engine = FUN_14006b1f0();
    return FUN_14065ddc0((int64_t)owner->callable.unk08(engine->context));
}
}   // namespace f4m_140d7a670
