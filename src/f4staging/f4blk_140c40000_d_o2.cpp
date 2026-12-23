// src/f4staging/f4blk_140c40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x140c4d020
namespace f4m_140c4d020 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140c4d020(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c4d020

// @f4 0x140c4d030
namespace f4m_140c4d030 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4d030(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d030

// @f4 0x140c4d080
namespace f4m_140c4d080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4d080(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c4d080

// @f4 0x140c4d240
namespace f4m_140c4d240 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct AccumulatingEffectSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(AccumulatingEffectSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void AccumulatingEffectWrite(AccumulatingEffectSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVAccumulatingValueModifierEffect@@, a ValueModifierEffect); fields from this function
struct AccumulatingEffectSaveView {
    uint8_t unk00[0xa8];
    float unkA8;  // A8
    float unkAC;  // AC
    float unkB0;  // B0
};

void FUN_140c4f3d0(AccumulatingEffectSaveView* effect, AccumulatingEffectSaveBuffer* buffer);  // ActiveEffect's save

// src: RTTI (slot 11 of AccumulatingValueModifierEffect's vtable); the function's name is not known. Saves the base
// effect, then its three accumulator values.
void FUN_140c4d240(AccumulatingEffectSaveView* effect, AccumulatingEffectSaveBuffer* buffer)
{
    FUN_140c4f3d0(effect, buffer);
    AccumulatingEffectWrite(buffer, effect->unkA8);
    AccumulatingEffectWrite(buffer, effect->unkAC);
    AccumulatingEffectWrite(buffer, effect->unkB0);
}
}   // namespace f4m_140c4d240

// @f4 0x140c4d300
namespace f4m_140c4d300 {
class AccumulatingSaveBuffer;
void FUN_140d06e20(AccumulatingSaveBuffer* buffer, const void* data, uint32_t size, uint32_t writeSize);  // BGSSaveFormBuffer::WriteData-style write

// src: RTTI (.?AVAccumulatingValueModifierEffect@@, a ValueModifierEffect); fields from this function
struct AccumulatingValueModifierEffectView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    float unkA8;  // A8
    float unkAC;  // AC
    float unkB0;  // B0
};

void FUN_140c4f660(AccumulatingValueModifierEffectView* effect, AccumulatingSaveBuffer* buffer);  // the base effect's save

// src: RTTI (slot 12 of AccumulatingValueModifierEffect's vtable); the function's name is not known. Saves the base
// effect, then its three accumulator values.
void FUN_140c4d300(AccumulatingValueModifierEffectView* effect, AccumulatingSaveBuffer* buffer)
{
    FUN_140c4f660(effect, buffer);
    FUN_140d06e20(buffer, &effect->unkA8, 4, 4);
    FUN_140d06e20(buffer, &effect->unkAC, 4, 4);
    FUN_140d06e20(buffer, &effect->unkB0, 4, 4);
}
}   // namespace f4m_140c4d300

// @f4 0x140c4d370
namespace f4m_140c4d370 {
extern float DAT_14372e198;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c4d370(char* arg0)
{
    float value1 = DAT_14372e198;
    *reinterpret_cast<float*>((arg0 + 0xB0)) = value1;
}
}   // namespace f4m_140c4d370

// @f4 0x140c4d390
namespace f4m_140c4d390 {
// src: PC_PDB_2019 0x140c4d390

class Actor {
public:
    char pad[0x300];
};

class ActorValue {
public:
    char pad[0x270];
    void* pValue;
};

template <typename T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class EffectSetting {
public:
    char pad[0xd0];
    int eType;
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    char pad[0x98];
    void* pActorValue;
    char pad2[0xac - 0xa0];
    float fMagnitude;
};

struct ActiveEffectList {
    ActiveEffect** data;
    char pad[0x10 - 0x8];
    uint32_t count;
    char pad2[0x18 - 0x14];
    volatile unsigned char lockCount;
    ActiveEffect** begin() const { ActiveEffect** p = 0; if (count) p = data; return p; }
    ActiveEffect** end() const { ActiveEffect** p = 0; if (count) p = data + count; return p; }
};

class MagicTarget {
public:
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual ActiveEffectList* GetActiveEffects() = 0;
    Actor* GetTargetAsActor();
};

class ValueModifierEffect {
protected:
    virtual void Start();
    char pad0[0x50];
    MagicTarget* pTarget;
    char pad1[0x38];
    void* pActorValue;
};

extern "C" float DAT_142c4b1f0;
extern "C" void FUN_140e14c90(Actor* actor, float max);

class AccumulatingValueModifierEffect : public ValueModifierEffect {
public:
    void Start();
};

void AccumulatingValueModifierEffect::Start()
{
    ValueModifierEffect::Start();
    if (this->pTarget) {
        Actor* pActor = this->pTarget->GetTargetAsActor();
        if (pActor) {
            if (this->pActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pValue) {
                float fMax = DAT_142c4b1f0;
                ActiveEffectList* pList = this->pTarget->GetActiveEffects();
                if (pList) {
                    ++pList->lockCount;
                    uint32_t count = pList->count;
                    ActiveEffect** first = pList->begin();
                    ActiveEffect** last = pList->end();
                    if (first != last) {
                        for (; first != last; ++first) {
                            if (*first && (*first)->QEffectSetting()->eType == 0x20) {
                                ActiveEffect* pEffect = *first;
                                if (pEffect->pActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pValue) {
                                    float fLast = pEffect->fMagnitude;
                                    if (fLast > fMax) fMax = fLast;
                                }
                            }
                        }
                    }
                    --pList->lockCount;
                }
                FUN_140e14c90(pActor, fMax);
            }
        }
    }
}
}   // namespace f4m_140c4d390

// @f4 0x140c4d6d0
namespace f4m_140c4d6d0 {
// Modifies on start when the base test says so, unless bit 30 of the base effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the effect data after CommonLibF4 TESForms.h.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* FUN_140c4eb80();   // the effect's base object

    unsigned char unknown008[0x8];
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool FUN_140c8ac70();   // the value modifier's own test
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    bool FUN_140c4d6d0();
};

bool AccumulatingValueModifierEffect::FUN_140c4d6d0()
{
    return ValueModifierEffect::FUN_140c8ac70() && !FUN_140c4eb80()->data.IsFlagSet(30);
}
}   // namespace f4m_140c4d6d0

// @f4 0x140c4d710
namespace f4m_140c4d710 {
// Modifies on update when the base test says so, or when bit 30 of the base effect's flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the effect data after CommonLibF4 TESForms.h.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;
};

// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    unsigned char unknown000[0x70];
    EffectSettingData data;
};

// src: RTTI (ActiveEffect)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* FUN_140c4eb80();   // the effect's base object

    unsigned char unknown008[0x8];
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    bool FUN_140c8ae20();   // the value modifier's own test
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    bool FUN_140c4d710();
};

bool AccumulatingValueModifierEffect::FUN_140c4d710()
{
    return ValueModifierEffect::FUN_140c8ae20() || FUN_140c4eb80()->data.IsFlagSet(30);
}
}   // namespace f4m_140c4d710

// @f4 0x140c4d750
namespace f4m_140c4d750 {
class ActorValueInfo;
class PlayerCharacter;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
};

class Actor
{
public:
    uint8_t unk00[0x58];
    ActorValueOwner valueOwner;  // 58

    float FUN_140e14c70();
};

class MagicTarget
{
public:
    Actor* FUN_140c6cc60();
};

struct PlayerSingletonData
{
    uint8_t unk000[0x270];
    ActorValueInfo* trackedValue;  // 270
};

PlayerSingletonData* FUN_14006b1f0();

class AccumulatingValueModifierEffect
{
public:
    virtual ~AccumulatingValueModifierEffect();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void ModifyActorValue(Actor* actor, float value, ActorValueInfo* info);

    float FUN_140c4eb90();
    void FUN_140c4d750(float delta);

    uint8_t unk08[0x50];
    MagicTarget* target;  // 58
    uint8_t unk60[0x38];
    ActorValueInfo* actorValue;  // 98
    uint8_t unkA0[0x8];
    float accumulated;   // A8
    float maximum;       // AC
    float delayTimer;    // B0
};

void AccumulatingValueModifierEffect::FUN_140c4d750(float delta)
{
    if (delayTimer > 0.0f) {
        delayTimer -= delta;
        return;
    }
    if (!target)
        return;
    Actor* actor = target->FUN_140c6cc60();
    if (!actor)
        return;
    float amount = FUN_140c4eb90() * delta;
    float limit = maximum;
    if (actorValue == FUN_14006b1f0()->trackedValue && actor->FUN_140e14c70() > 0.0f)
        limit = actor->FUN_140e14c70();
    float current = actor->valueOwner.GetActorValue(*actorValue);
    if (current + amount > limit)
        amount = limit - current;
    ModifyActorValue(actor, amount, 0);
    accumulated += amount;
}
}   // namespace f4m_140c4d750

// @f4 0x140c4d870
namespace f4m_140c4d870 {
// Finishes modifying: the value at +0x80 takes the accumulated value at +0xA8, then the value modifier finishes with the effect's magnitude.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class Actor;

// src: RTTI (ActiveEffect); the fields are named by their offset
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    float FUN_140c4eb90() const;   // the effect's magnitude

    unsigned char unknown008[0x78];
    float unknown080;   // 080
};

// src: RTTI (ValueModifierEffect)
class ValueModifierEffect : public ActiveEffect
{
public:
    void FUN_140c8af50(Actor* caster, Actor* target, float value);   // the value modifier's own finish
};

// src: RTTI (AccumulatingValueModifierEffect)
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    void FUN_140c4d870(Actor* caster, Actor* target, float value);

    unsigned char unknown088[0x20];
    float unknown0A8;   // 0A8
};

void AccumulatingValueModifierEffect::FUN_140c4d870(Actor* caster, Actor* target, float value)
{
    unknown080 = unknown0A8;
    ValueModifierEffect::FUN_140c8af50(caster, target, FUN_140c4eb90());
}
}   // namespace f4m_140c4d870

// @f4 0x140c4d8d0
namespace f4m_140c4d8d0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4d8d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d8d0

// @f4 0x140c4d950
namespace f4m_140c4d950 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4d950(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d950

// @f4 0x140c4d9d0
namespace f4m_140c4d9d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c4d9d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c4d9d0

// @f4 0x140c4da60
namespace f4m_140c4da60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c4da60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c4da60

// @f4 0x140c4da80
namespace f4m_140c4da80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c4da80(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c4da80

// @f4 0x140c4dad0
namespace f4m_140c4dad0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c4dad0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c4dad0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c4dad0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c4dad0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c4dad0(void* context, Entry140c4dad0** item)
{
    EntryManager140c4dad0* manager = DAT_1438ccfd0;
    Entry140c4dad0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c4dad0

// @f4 0x140c4db20
namespace f4m_140c4db20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4db20(ManagedObject* const& object)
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
}   // namespace f4m_140c4db20

// @f4 0x140c4db80
namespace f4m_140c4db80 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c4db80 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c4db80 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c4db80* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c4db80* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c4db80(void* context, Entry140c4db80** item)
{
    EntryManager140c4db80* manager = DAT_1458cd0a0;
    Entry140c4db80* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c4db80

// @f4 0x140c4dbd0
namespace f4m_140c4dbd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c4dbd0(ManagedObject* const& object)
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
}   // namespace f4m_140c4dbd0

// @f4 0x140c4dc60
namespace f4m_140c4dc60 {
// src: PC_PDB_2019 0x140c4dc60
// BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<FindMaxMagnitudeVisitor> (Game/Magic/AccumulatingValueModifierEffect.cpp):
// finds the largest magnitude among the other accumulating effects on the same actor value.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class ActorValueInfo;

// src: PC_PDB_2019 (EffectSetting, only what this function uses)
class EffectSetting
{
public:
    char pad000[0xd0];
    unsigned int eArchetype;           // 0d0
};

// src: PC_PDB_2019 (ActiveEffect, only what this function uses)
class ActiveEffect
{
public:
    enum
    {
        kArchetypeAccumulateMagnitude = 0x20
    };

    EffectSetting* QEffectSetting() const;

    char pad000[0x98];
    ActorValueInfo* pModifiedAV;       // 098
    char pad0A0[0xc];
    float fMagnitude;                  // 0ac
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, only what this function uses)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (ActorValue singleton, only what this function uses)
class ActorValue
{
public:
    char pad000[0x270];
    ActorValueInfo* pTargetAV;         // 270
};

// src: PC_PDB_2019
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019
class FindMaxMagnitudeVisitor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& aEffect)
    {
        if (aEffect.get() && aEffect.get() != spIgnoreEffect.get()
            && aEffect->QEffectSetting()->eArchetype == ActiveEffect::kArchetypeAccumulateMagnitude) {
            ActiveEffect* pEffect = aEffect.get();
            if (pEffect->pModifiedAV == BSTSingletonImplicit<ActorValue>::QInstance().pTargetAV
                && pEffect->fMagnitude > fMaxMagnitude)
                fMaxMagnitude = pEffect->fMagnitude;
        }
        return BSContainer::kContinue;
    }

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spIgnoreEffect;  // 00
    float fMaxMagnitude;                                                              // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, only what this function uses)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data;
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data + this->size;
        return p;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor)
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            if (aFunctor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>,
    BSTArrayHeapAllocator>::ForEach<FindMaxMagnitudeVisitor>(FindMaxMagnitudeVisitor& aFunctor);
}   // namespace f4m_140c4dc60

// @f4 0x140c4dd00
namespace f4m_140c4dd00 {
class TESObjectREFR;

void FUN_140c4dc60(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c4dd00();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c4dd00()
{
    unk18++;
    FUN_140c4dc60(this);
    unk18--;
}
}   // namespace f4m_140c4dd00

// @f4 0x140c4dd20
namespace f4m_140c4dd20 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
namespace EffectArchetypes {enum ArchetypeID {};}
class EffectSetting {public:EffectArchetypes::ArchetypeID Archetype()const{return *reinterpret_cast<const EffectArchetypes::ArchetypeID*>(reinterpret_cast<const char*>(this)+208);}};
class ActiveEffect {public:EffectSetting* QEffectSetting()const;};
class ActorValueInfo;
class ValueModifierEffect:public ActiveEffect {
public:const ActorValueInfo* WhichActorValue()const{return *reinterpret_cast<const ActorValueInfo*const*>(reinterpret_cast<const char*>(this)+152);}
};struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {T* pPtr;public:T* get()const{return pPtr;}};
template<class T>class BSTArrayConstIterator {
 const T* item;
public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T* p):item(p){}
 const T& operator*()const{return *item;}bool operator!=(const T* end)const{return item!=end;}
 BSTArrayConstIterator& operator++(){++item;return *this;}
};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}
 const T* end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
 template<class F>BSContainer::ForEachResult ForEach(F&);
};
class FinishActiveEffectVisitor {
public:
 BSTSmartPointer<ActiveEffect> spEndingEffect;bool bFound;
 BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& entry) {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(entry.get()&&spEndingEffect.get()&&entry.get()!=spEndingEffect.get()){
   EffectArchetypes::ArchetypeID currentArchetype=entry.get()->QEffectSetting()->Archetype();
   EffectArchetypes::ArchetypeID endingArchetype=spEndingEffect.get()->QEffectSetting()->Archetype();
   if(currentArchetype==endingArchetype){
    bFound=static_cast<ValueModifierEffect*>(spEndingEffect.get())->WhichActorValue()==static_cast<ValueModifierEffect*>(entry.get())->WhichActorValue();
    if(bFound)result=BSContainer::Stop;
   }
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140c4dd20
template<>
template<>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect>,BSTArrayHeapAllocator>::ForEach<FinishActiveEffectVisitor>(FinishActiveEffectVisitor& functor) {
 BSTArrayConstIterator<BSTSmartPointer<ActiveEffect> > current=begin();const BSTSmartPointer<ActiveEffect>* finish=end();
 BSContainer::ForEachResult result=BSContainer::Continue;
 for(;current!=finish;++current){result=functor(*current);if(result!=BSContainer::Continue)break;}
 return result;
}

}   // namespace f4m_140c4dd20

// @f4 0x140c4de00
namespace f4m_140c4de00 {
class TESObjectREFR;

void FUN_140c4dd20(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c4de00();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c4de00()
{
    unk18++;
    FUN_140c4dd20(this);
    unk18--;
}
}   // namespace f4m_140c4de00

// @f4 0x140c4de20
namespace f4m_140c4de20 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c4dc60(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c4de20(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c4dc60(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c4de20

// @f4 0x140c4de60
namespace f4m_140c4de60 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c4dd20(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c4de60(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c4dd20(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c4de60

// @f4 0x140c4df30
namespace f4m_140c4df30 {
uint64_t FUN_140c4eb80(uint64_t);
uint64_t FUN_14006b1f0();

uint32_t FUN_140c4df30(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        if (!(value1 == value2)) {
            const uint64_t callResult1 = FUN_140c4eb80(value1);
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(callResult1 + 0xd0);
            if (!(value4 != 0x20)) {
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
                const uint64_t callResult2 = FUN_14006b1f0();
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult2 + 0x270);
                const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5 + 0x98);
                if (!(value8 != value7)) {
                    const float value9 = *reinterpret_cast<const float*>(value5 + 0xac);
                    const float value10 = *reinterpret_cast<const float*>(arg1 + 0x8);
                    if (!(!(value9 > value10))) {
                        *reinterpret_cast<float*>(arg1 + 0x8) = value9;
                        return 1;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140c4df30

// @f4 0x140c4dfb0
namespace f4m_140c4dfb0 {
struct Info_140c4dfb0
{
    char pad00[0xd0];
    uint32_t kind;
};

struct Node_140c4dfb0
{
    char pad00[0x98];
    uint64_t value;
};

Info_140c4dfb0* FUN_140c4eb80(Node_140c4dfb0* node);

struct Ref_140c4dfb0
{
    Node_140c4dfb0* node;
    uint8_t matched;

    int FUN_140c4dfb0(Ref_140c4dfb0* other);
};

int Ref_140c4dfb0::FUN_140c4dfb0(Ref_140c4dfb0* other)
{
    int result = 1;
    if (other->node && node && other->node != node)
    {
        uint32_t kind = FUN_140c4eb80(other->node)->kind;
        if (kind == FUN_140c4eb80(node)->kind)
        {
            bool same = node->value == other->node->value;
            matched = same;
            if (same)
                result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140c4dfb0
