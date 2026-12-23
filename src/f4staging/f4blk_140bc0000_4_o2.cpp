// src/f4staging/f4blk_140bc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x140bc41e0
namespace f4m_140bc41e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140bc41e0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bc41e0

// @f4 0x140bc4260
namespace f4m_140bc4260 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc4260(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc4260

// @f4 0x140bc42f0
namespace f4m_140bc42f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bc42f0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bc42f0

// @f4 0x140bc4310
namespace f4m_140bc4310 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bc4310(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bc4310

// @f4 0x140bc4360
namespace f4m_140bc4360 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc4360(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bc4360

// @f4 0x140bc43b0
namespace f4m_140bc43b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc43b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bc43b0

// @f4 0x140bc4430
namespace f4m_140bc4430 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140bc44b0(void* context, void* item);

void FUN_140bc4430(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140bc44b0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bc4430

// @f4 0x140bc47e0
namespace f4m_140bc47e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bc47e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc47e0

// @f4 0x140bc4830
namespace f4m_140bc4830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bc4830(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bc4830

// @f4 0x140bc4b40
namespace f4m_140bc4b40 {
struct Value
{
    uint32_t component1;
    uint32_t component2;
};

bool FUN_140bc4b40(const Value& left, const Value& right)
{
    return (left.component1 == right.component1)
        && (left.component2 == right.component2);
}
}   // namespace f4m_140bc4b40

// @f4 0x140bc4ba0
namespace f4m_140bc4ba0 {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& actorValue) const;
};

class PlayerCharacter {
public:
    const ActorValueOwner& GetActorValueOwner() const
    {
        return *reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

class ActorValue {
public:
    const ActorValueInfo& GetRads() const
    {
        return **reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const char*>(this) + 0x1D0);
    }
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern PlayerCharacter* DAT_145aa4388;
extern SettingT<GameSettingCollection> fLethalRads;

namespace nsStatsMenuUtils {
    // src: PC_PDB_2019 0x140bc4ba0
    bool ShowConditionBoyIrradiated()
    {
        const PlayerCharacter* player = DAT_145aa4388;
        const float lethalRads = fLethalRads.uValue.f;
        const float currentRads = player->GetActorValueOwner().GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetRads());
        return currentRads >= lethalRads * 0.6f;
    }
}
}   // namespace f4m_140bc4ba0

// @f4 0x140bc4f60
namespace f4m_140bc4f60 {
// <lambda_c70783ff1bf9097540d4719b1f9a7c76>::operator()
// src: PC_PDB_2019 0x140bc4f60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class EffectSetting
{
public:
    char pad00[0x70];
    unsigned int uiFlagsLo : 15;
    unsigned int bFlag15 : 1; // +0x70 bit 15
    unsigned int uiFlagsHi : 16;
};

struct Target_140bc4f60
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1a0();
    virtual void v1a8();
    virtual void v1b0();
    virtual void v1b8();
    virtual void v1c0();
    virtual void v1c8();
    virtual void v1d0();
    virtual void v1d8();
    virtual void v1e0();
    virtual void v1e8();
    virtual void v1f0();
    virtual void v1f8();
    virtual void v200();
    virtual void v208();
    virtual void v210();
    virtual void v218();
    virtual void v220();
    virtual void v228();
    virtual void v230();
    virtual void v238();
    virtual void v240();
    virtual void v248();
    virtual void v250();
    virtual void v258();
    virtual void v260();
    virtual void v268();
    virtual void v270();
    virtual void v278();
    virtual void v280();
    virtual void v288();
    virtual void v290();
    virtual void v298();
    virtual void v2a0();
    virtual void v2a8();
    virtual void v2b0();
    virtual void v2b8();
    virtual void v2c0();
    virtual void v2c8();
    virtual void v2d0();
    virtual void v2d8();
    virtual void v2e0();
    virtual void v2e8();
    virtual void v2f0();
    virtual void v2f8();
    virtual void v300();
    virtual void v308();
    virtual void v310();
    virtual void v318();
    virtual void v320();
    virtual void v328();
    virtual void v330();
    virtual int GetType_140bc4f60(); // slot 103 (+0x338)
    char pad08[0x1a8];
    void* p1b0; // +0x1b0
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    char pad00[0x48];
    struct Target_140bc4f60* pTarget; // +0x48
    char pad50[0x34];
    unsigned int uiFlagsLo : 15;
    unsigned int bInactive : 1;       // +0x84 bit 15
    unsigned int uiFlagsHi : 16;
};

struct Lambda_140bc4f60
{
    bool* pbFirst;
    bool* pbSecond;
    BSContainer::ForEachResult FUN_140bc4f60(ActiveEffect* const& arpEffect) const;
};

BSContainer::ForEachResult Lambda_140bc4f60::FUN_140bc4f60(ActiveEffect* const& arpEffect) const
{
    if (arpEffect && (unsigned char)(arpEffect->bInactive ^ 1) & 1 && !(unsigned char)arpEffect->QEffectSetting()->bFlag15)
    {
        Target_140bc4f60* pTarget = arpEffect->pTarget;
        *pbFirst = *pbFirst || (pTarget->GetType_140bc4f60() == 7 && pTarget->p1b0 != 0);
        *pbSecond = *pbSecond || pTarget->GetType_140bc4f60() == 10;
    }
    return (*pbFirst && *pbSecond) ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140bc4f60
