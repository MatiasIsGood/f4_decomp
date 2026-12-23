// src/f4staging/f4blk_140fc0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140fc2030
namespace f4m_140fc2030 {
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0xd8];
    ActorValueInfo* avA;            // 0xd8
    char padE0[0x1d0 - 0xe0];
    ActorValueInfo* avB;            // 0x1d0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class EffectSetting
{
public:
    char pad00[0x70];
    uint32_t flags;                 // 0x70
    char pad74[0xd0 - 0x74];
    int archetype;                  // 0xd0
    char padD4[4];
    ActorValueInfo* primaryAV;      // 0xd8

    bool HasFlag() const { return (flags >> 2) & 1; }
};

class EffectItem
{
public:
    char pad00[0x10];
    EffectSetting* pEffectSetting;  // 0x10

    float GetMagnitude() const;
    int GetDuration() const;
};

struct Lambda_140fc2030
{
    float* total;

    int operator()(EffectItem* apEffect) const;
};

int Lambda_140fc2030::operator()(EffectItem* apEffect) const
{
    if (apEffect)
    {
        EffectSetting* setting = apEffect->pEffectSetting;
        if (setting->archetype == 0 && setting->HasFlag())
        {
            ActorValueInfo* av = setting->primaryAV;
            if (av == BSTSingletonImplicit<ActorValue>::QInstance().avA ||
                (av = apEffect->pEffectSetting->primaryAV) == BSTSingletonImplicit<ActorValue>::QInstance().avB)
            {
                int duration = apEffect->GetDuration();
                float* sum = total;
                int count = duration > 1 ? duration : 1;
                *sum += apEffect->GetMagnitude() * (float)count;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fc2030

// @f4 0x140fc24c0
namespace f4m_140fc24c0 {
uint64_t FUN_140d592a0(uint64_t, uint64_t, float, uint64_t, uint8_t);

extern uint64_t DAT_145ac64f0;

uint32_t FUN_140fc24c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint32_t>(arg3) == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
            if (!(value1 != 12)) {
                const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value4 = DAT_145ac64f0;
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
                const float value6 = *reinterpret_cast<const float*>(value2);
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
                FUN_140d592a0(value4, value5, (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(arg3)))) * value6), value7, 0);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_140fc24c0

// @f4 0x140fc2530
namespace f4m_140fc2530 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140fc2530(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140fc2530

// @f4 0x140fc25b0
namespace f4m_140fc25b0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc25b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc25b0

// @f4 0x140fc2630
namespace f4m_140fc2630 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140fc2630(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140fc2630

// @f4 0x140fc26c0
namespace f4m_140fc26c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc26c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fc26c0

// @f4 0x140fc2710
namespace f4m_140fc2710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc2710(ManagedObject* const& object)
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
}   // namespace f4m_140fc2710

// @f4 0x140fc2790
namespace f4m_140fc2790 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140fc2790(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140fc2790

// @f4 0x140fc27b0
namespace f4m_140fc27b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140fc27b0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140fc27b0

// @f4 0x140fc2800
namespace f4m_140fc2800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc2800(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140fc2800

// @f4 0x140fc2850
namespace f4m_140fc2850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140fc2850(ManagedObject* const& object)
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
}   // namespace f4m_140fc2850

// @f4 0x140fc28d0
namespace f4m_140fc28d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140fc28d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140fc28d0

// @f4 0x140fc2910
namespace f4m_140fc2910 {
void FUN_1400115b0(void* apArg1);

int FUN_140fc2910(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140fc2910

// @f4 0x140fc2950
namespace f4m_140fc2950 {
struct Form_140fc2950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140fc2950
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140fc2950** form);

struct Functor_140fc2950
{
    const uint8_t* formType;
    Collector_140fc2950** collector;

    uint32_t operator()(Form_140fc2950** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140fc2950(Functor_140fc2950* self, Form_140fc2950** form)
{
    return (*self)(form);
}
}   // namespace f4m_140fc2950

// @f4 0x140fc2980
namespace f4m_140fc2980 {
struct Item;
struct Context;

uint32_t FUN_140fc2030(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140fc2980(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140fc2030(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140fc2980

// @f4 0x140fc29f0
namespace f4m_140fc29f0 {
struct Item;
struct Context;

uint32_t FUN_140fc1ed0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140fc29f0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140fc1ed0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140fc29f0

// @f4 0x140fc2ab0
namespace f4m_140fc2ab0 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140fc29f0(void* target, Output* output);
void FUN_140fc1ed0(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140fc2ab0(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140fc29f0(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140fc1ed0(output, value);
    }
}
}   // namespace f4m_140fc2ab0

// @f4 0x140fc2b60
namespace f4m_140fc2b60 {
// BGSTypedFormValuePair::ForEachPair<lambda>: src: PC_PDB_2019 0x140fc2b60. The lambda (Game/AI/Combat/HitData.cpp)
// queues destructible-object damage on the hit reference for each damage type of the hit, scaled by its value; it is
// written here as a named functor with the same by-reference captures.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data;
        return p;
    }

    const T* end() const
    {
        const T* p = 0;
        if (this->size)
            p = (const T*)this->data + this->size;
        return p;
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class ActorValueInfo;
class TESObjectREFR;
class SpellItem;

enum { kFormType_DMGT = 0x0C };

// src: RTTI (BGSDamageType: the resisting actor value and an optional spell)
class BGSDamageType : public TESForm
{
public:
    struct Data
    {
        ActorValueInfo* pResistance;   // 20
        SpellItem* pSpell;             // 28
    };

    Data data;
};

class TaskQueueInterface
{
public:
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRef, float afDamage, const ActorValueInfo* apDamageAV, bool abUnused);
};

extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface singleton

class BGSTypedFormValuePair
{
public:
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    template <class F>
    static void ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
};

template <class F>
void BGSTypedFormValuePair::ForEachPair(const F& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs) {
        for (const BSTTuple<TESForm*, SharedVal>* it = apPairs->begin(), *last = apPairs->end(); it != last; ++it)
            arFunc(it->first, it->second.i);
    }
}

// src: reasoned (stand-in for the HitData.cpp lambda)
struct QueueDestructibleDamageFunctor
{
    void operator()(TESForm* apForm, uint32_t auiValue) const
    {
        if (apForm && auiValue && apForm->cFormType == kFormType_DMGT) {
            const BGSDamageType* pDamageType = static_cast<const BGSDamageType*>(apForm);
            DAT_145ac64f0->QueueUpdateDestructibleObject(rpTarget, (float)auiValue * rfScale, pDamageType->data.pResistance, false);
        }
    }

    TESObjectREFR* const& rpTarget;
    const float& rfScale;
};

template void BGSTypedFormValuePair::ForEachPair<QueueDestructibleDamageFunctor>(const QueueDestructibleDamageFunctor&,
    const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*);
}   // namespace f4m_140fc2b60

// @f4 0x140fc2c00
namespace f4m_140fc2c00 {
extern "C" int FUN_140fc2110(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void FUN_140fc2c00(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!FUN_140fc2110(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140fc2c00

// @f4 0x140fc2d60
namespace f4m_140fc2d60 {
class Actor;
class BGSBodyPartData;

struct BGSBodyPart_140fc2d60
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    float fDamageMult;
    uint32_t unk84, unk88, unk8c, unk90, unk94, unk98, unk9c;
    uint64_t unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    uint64_t unke0, unke8, unkf0, unkf8, unk100, unk108;
    uint32_t unk110;
    uint8_t unk114;
    uint8_t flags115;
};

struct HandleRefObject_140fc2d60
{
    void* vtable;
    long uiRefCount;
};

struct Actor_140fc2d60
{
    uint64_t unk00, unk08, unk10, unk18;
    HandleRefObject_140fc2d60 refObject;
};

struct NiPointerActor_140fc2d60
{
    Actor_140fc2d60* pObject;
};

bool FUN_140023870(const uint32_t* a_handle, NiPointerActor_140fc2d60* a_pointer);
BGSBodyPartData* FUN_140d6fdc0(const Actor_140fc2d60* a_actor);
BGSBodyPart_140fc2d60* FUN_14055f600(const BGSBodyPartData* a_data, uint32_t a_limb);

extern Actor_140fc2d60* DAT_1459d6fd0;
extern float DAT_142c48d60;
extern float DAT_1437283b8;

class HitData
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t hAggressor;
    uint32_t hTarget;
    uint32_t hSourceRef;
    void* spAttackData;
    uint64_t Weapon0, Weapon1;
    void* pCriticalEffect;
    void* pHitEffect;
    void* spVATSCommand;
    void* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    uint32_t eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    uint32_t uiFlags;
    uint32_t EquipIndex;
    uint32_t uiMaterial;
    uint32_t eDamageLimb;

    void MultLimbDamage();
};

// src: PC_PDB_2019 0x140fc2d60
void HitData::MultLimbDamage()
{
    NiPointerActor_140fc2d60 spTarget = { 0 };
    uint32_t handle = hTarget;
    FUN_140023870(&handle, &spTarget);
    NiPointerActor_140fc2d60 target = spTarget;
    if (target.pObject)
    {
        if (eDamageLimb != 0xFFFFFFFFu)
        {
            BGSBodyPartData* data = FUN_140d6fdc0(target.pObject);
            if (data)
            {
                BGSBodyPart_140fc2d60* part = FUN_14055f600(data, eDamageLimb);
                if (part)
                {
                    float mult = part->fDamageMult;
                    if (target.pObject == DAT_1459d6fd0)
                    {
                        if (part->flags115 == 1)
                            mult = DAT_142c48d60;
                        mult *= DAT_1437283b8;
                    }
                    fHealthDamage *= mult;
                    fTargetedLimbDamage *= mult;
                }
            }
        }
        HandleRefObject_140fc2d60* ref = &target.pObject->refObject;
        long count = _InterlockedExchangeAdd(&ref->uiRefCount, -1) - 1;
        if ((count & 0x3FF) == 0)
            (*reinterpret_cast<void (**)(HandleRefObject_140fc2d60*)>(reinterpret_cast<void**>(ref->vtable) + 1))(ref);
    }
}
}   // namespace f4m_140fc2d60

// @f4 0x140fc2e40
namespace f4m_140fc2e40 {
extern "C" uint32_t FUN_141b12c80(uint32_t selector);

// Object holding a table of entries and the run length of each entry.
struct EntryTable {
    void* entries[26];       // 0x000
    uint32_t runs[26];       // 0x0d0
    uint32_t selector;       // 0x138
    uint32_t runCount;       // 0x13c
};

// src: reasoned name - resolves an entry by walking the run-length table.
void* FUN_140fc2e40(EntryTable* table) {
    uint32_t selector = table->selector;
    uint32_t index = FUN_141b12c80(selector);
    uint32_t count = table->runCount;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t run = table->runs[i];
        if (index < run)
            return table->entries[i];
        index -= run;
    }
    return nullptr;
}
}   // namespace f4m_140fc2e40

// @f4 0x140fc2f10
namespace f4m_140fc2f10 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot1E8() {
    return FUN_14006b1f0()[61];
}
}   // namespace f4m_140fc2f10

// @f4 0x140fc2f30
namespace f4m_140fc2f30 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot218() {
    return FUN_14006b1f0()[67];
}
}   // namespace f4m_140fc2f30
