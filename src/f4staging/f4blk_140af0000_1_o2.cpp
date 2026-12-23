// src/f4staging/f4blk_140af0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140af1120
namespace f4m_140af1120 {
extern "C" void FUN_140af0410(void* self);
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct Cls_140af1120 {
    uint8_t unk00[0x98];
    uint64_t q98;
    uint64_t qa0;
    uint64_t qa8;
    uint8_t unkb0[0x100];
    uint64_t q1b0;
};

extern "C" Cls_140af1120* FUN_140af1120(Cls_140af1120* self)
{
    FUN_140af0410(self);
    self->q98 = 0;
    self->qa0 = 0;
    self->qa8 = 0;
    self->q1b0 = 0;
    FUN_142936d38(&self->unkb0[0], 0, 0x100);
    return self;
}
}   // namespace f4m_140af1120

// @f4 0x140af1170
namespace f4m_140af1170 {
struct InventoryUserUIInterfaceEntry;

struct Object
{
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1b[0x1c5];
    uint8_t bipedModel;
    uint8_t pad1e1[0xee];
    signed char weaponType;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned char vf7(int);
};

extern void* DAT_1458d4980;
Object* FUN_1401a3740(void*, void*);
void* FUN_140af1350(void*, void*, void*);

class TheBestFunctor
{
public:
    uint8_t pad0[0x98];
    const InventoryUserUIInterfaceEntry* pBestOneHanded;
    const InventoryUserUIInterfaceEntry* pBestTwoHanded;
    const InventoryUserUIInterfaceEntry* pBestBow;
    const InventoryUserUIInterfaceEntry* pBestArmorItemDataA[32];
    const InventoryUserUIInterfaceEntry* pBestAmmo;

    int FUN_140af1170(InventoryUserUIInterfaceEntry& arEntry);
};

int TheBestFunctor::FUN_140af1170(InventoryUserUIInterfaceEntry& arEntry)
{
    Object* object = FUN_1401a3740(DAT_1458d4980, &arEntry);
    if (object != 0)
    {
        switch (object->formType)
        {
        case 0x2c:
            FUN_140af1350(this, &pBestAmmo, &arEntry);
            return 1;
        case 0x2b:
        {
            const int weaponType = object->weaponType;
            switch (weaponType)
            {
            case 9:
                FUN_140af1350(this, &pBestOneHanded, &arEntry);
                return 1;
            case 7:
                FUN_140af1350(this, &pBestBow, &arEntry);
                return 1;
            case 5:
            case 6:
                FUN_140af1350(this, &pBestTwoHanded, &arEntry);
                return 1;
            }
            break;
        }
        case 0x1d:
        {
            int slot = 0;
            do
            {
                Object3* bipedModel = reinterpret_cast<Object3*>(&object->bipedModel);
                if (bipedModel->vf7(slot) != 0)
                    goto foundSlot;
                ++slot;
            } while (slot < 0x20);
            goto doneArmor;

        foundSlot:
            FUN_140af1350(this, (uint8_t*)this + (static_cast<int64_t>(slot) + 0x16) * 8, &arEntry);
        doneArmor:
            break;
        }
        }
    }
    return 1;
}
}   // namespace f4m_140af1170

// @f4 0x140af12c0
namespace f4m_140af12c0 {
// addr: 0x140af12c0
// src: PC_PDB_2019 0x140af12c0
// src: public symbol name, PC_PDB_2019 0x140af12c0

extern "C" {
    // lambda body called for each entry
    int FUN_140af2f80(void* ctx, const void* entry);
}

// InventoryUserUIInterfaceEntry, opaque 32 byte element
struct InvEntry_140af12c0 { char data[32]; };

// array iterator
struct EntryIter_140af12c0 {
    InvEntry_140af12c0* p;
    bool operator==(const EntryIter_140af12c0& o) const { return p == o.p; }
    bool operator!=(const EntryIter_140af12c0& o) const { return !(*this == o); }
    void operator++() { ++p; }
};

// InventoryUserUIInterface, partial layout
struct InventoryUserUIInterface_140af12c0 {
    char pad[0x60];
    InvEntry_140af12c0* StackEntries_data;   // +0x60
    char pad2[0x8];
    uint32_t entriesCount;                   // +0x70
    char pad3[0x4];
    bool bEntriesInvalid;                    // +0x78
};

// Scaleform::GFx::Value, partial layout
struct SFValue_140af12c0 {
    void* pObjectInterface;
    uint32_t Type;                           // +0x08
};

// lambda closure
struct LambdaCtx_140af12c0 {
    void* pThis;
    void* pList;
    uint32_t* pUiIndex;
};

// InventoryUserUIUtils::TheBestFunctor::UpdateItems
void FUN_140af12c0(void* self, InventoryUserUIInterface_140af12c0& arInvInterface, SFValue_140af12c0& arListArray)
{
    if ((arListArray.Type & 0x8f) != 9)
        return;

    uint32_t uiindex = 0;
    LambdaCtx_140af12c0 ctx;
    ctx.pThis = self;
    ctx.pList = &arListArray;
    ctx.pUiIndex = &uiindex;

    uint32_t count = arInvInterface.entriesCount;
    InvEntry_140af12c0* en = 0;
    InvEntry_140af12c0* b = 0;
    if (count) { b = arInvInterface.StackEntries_data; en = b + count; }
    EntryIter_140af12c0 e = { en };
    EntryIter_140af12c0 it = { b };
    for (; it != e; ++it)
    {
        if (arInvInterface.bEntriesInvalid)
            break;
        if (!FUN_140af2f80(&ctx, it.p))
            break;
    }
}
}   // namespace f4m_140af12c0

// @f4 0x140af15e0
namespace f4m_140af15e0 {
struct TableEntry_140af15e0 {
    uint64_t key;
    uint64_t pad;
    int32_t value;
    int32_t pad2;
};

extern TableEntry_140af15e0 DAT_145a66bf0[];

int FUN_140af15e0(uint64_t key)
{
    int result = -1;
    for (TableEntry_140af15e0* p = DAT_145a66bf0; p != DAT_145a66bf0 + 9; ++p) {
        if (key == p->key) {
            result = p->value;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140af15e0

// @f4 0x140af1610
namespace f4m_140af1610 {
class ActorValueInfo;

class BGSDamageType {
private:
    char baseForm[0x20];

public:
    const ActorValueInfo* GetResistanceActorValue() const { return resistanceActorValue; }

private:
    const ActorValueInfo* resistanceActorValue;
};

namespace InventoryUserUIUtils {
struct ResistancePositionMap {
    const ActorValueInfo* actorValue;
    const void* displayData;
    unsigned int position;
};
} // namespace InventoryUserUIUtils

extern "C" const InventoryUserUIUtils::ResistancePositionMap DAT_145a66bf0[9];

namespace InventoryUserUIUtils {
// src: PC_PDB_2019 0x140af1610
unsigned int GetDamageTypePosition(const BGSDamageType* damageType) {
    const ActorValueInfo* resistance = damageType ? damageType->GetResistanceActorValue() : nullptr;
    if (resistance) {
        unsigned int position = static_cast<unsigned int>(-1);
        for (const ResistancePositionMap& entry : DAT_145a66bf0) {
            if (resistance == entry.actorValue) {
                position = entry.position;
                break;
            }
        }
        return position;
    }
    return static_cast<unsigned int>(-1);
}
} // namespace InventoryUserUIUtils
}   // namespace f4m_140af1610

// @f4 0x140af1660
namespace f4m_140af1660 {
// Returns the fixed value 0x6; what the value means is not known yet.
int FUN_140af1660()
{
    return 0x6;
}
}   // namespace f4m_140af1660

// @f4 0x140af1670
namespace f4m_140af1670 {
void* FUN_140af1670(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140af1670

// @f4 0x140af1680
namespace f4m_140af1680 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140af1680(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140af1680

// @f4 0x140af16b0
namespace f4m_140af16b0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140af16b0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140af16b0

// @f4 0x140af1700
namespace f4m_140af1700 {
extern uint64_t DAT_145a66bf0;
extern uint64_t DAT_145a66c08;
extern uint64_t DAT_145a66c20;
extern uint64_t DAT_145a66c38;
extern uint64_t DAT_145a66c50;
extern uint64_t DAT_145a66c68;
extern uint64_t DAT_145a66c80;
extern uint64_t DAT_145a66c98;
extern uint64_t DAT_145a66cb0;
uint64_t FUN_14006b1f0();

void FUN_140af1700(void)



{

  int64_t value1;

  

  value1 = FUN_14006b1f0();

  DAT_145a66bf0 = *(uint64_t *)(value1 + 0xa8);

  value1 = FUN_14006b1f0();

  DAT_145a66c08 = *(uint64_t *)(value1 + 0x2e8);

  value1 = FUN_14006b1f0();

  DAT_145a66c20 = *(uint64_t *)(value1 + 0x2f8);

  value1 = FUN_14006b1f0();

  DAT_145a66c38 = *(uint64_t *)(value1 + 0x318);

  value1 = FUN_14006b1f0();

  DAT_145a66c50 = *(uint64_t *)(value1 + 0x300);

  value1 = FUN_14006b1f0();

  DAT_145a66c68 = *(uint64_t *)(value1 + 0x308);

  value1 = FUN_14006b1f0();

  DAT_145a66c80 = *(uint64_t *)(value1 + 0x2e0);

  value1 = FUN_14006b1f0();

  DAT_145a66c98 = *(uint64_t *)(value1 + 0x2f0);

  value1 = FUN_14006b1f0();

  DAT_145a66cb0 = *(uint64_t *)(value1 + 0x188);

  return;

}
}   // namespace f4m_140af1700

// @f4 0x140af1aa0
namespace f4m_140af1aa0 {
class TESForm {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class TESObjectREFR;

struct ActivateContext {
    TESForm** form;
    bool* blocked;
    uint32_t* count;
};

struct ActivateEvent {
    uint8_t unk00[0x18];
    void* handle;
};

extern void* DAT_145aa4388;
TESForm* FUN_14008afa0(void* handle);
TESForm* FUN_14047ed20(TESForm* form);
bool FUN_140eb7620(void* player, TESForm* target, uint32_t count);

// Resolves the activation target and records whether the player may activate it; returns 1 to keep notifying.
inline TESForm* AsReference(TESForm* form) {
    return form->formType == 0x41 ? form : 0;
}

uint32_t FUN_140af1aa0(ActivateContext* context, ActivateEvent* event) {
    TESForm* target = FUN_14008afa0(event->handle);
    if (!target) {
        target = *context->form;
        if (!AsReference(target)) {
            target = FUN_14047ed20(target);
        }
    }
    *context->blocked = !FUN_140eb7620(DAT_145aa4388, target, *context->count);
    return *context->blocked == false;
}
}   // namespace f4m_140af1aa0

// @f4 0x140af1b30
namespace f4m_140af1b30 {
// The block of a BSTSmallArray: elements stored inline, else on the heap.
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    uint32_t reserved;
    union
    {
        void* heap;
        char local[N];
    };
};

struct IntArray_140af1b30 : public BSTSmallArrayHeapAllocator<0x10>
{
    BSTArrayBase base;

    uint32_t* Buffer() { return (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap; }
};

struct IntArrayOwner_140af1b30
{
    IntArray_140af1b30* array;

    int FUN_140af1b30(uint32_t unused, uint32_t value);
};

int IntArrayOwner_140af1b30::FUN_140af1b30(uint32_t unused, uint32_t value)
{
    IntArray_140af1b30* a = array;
    uint32_t capacity = a->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(a);
    uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != 0xffffffff) {
        uint32_t* slot = &a->Buffer()[index];
        if (slot)
            *slot = value;
    }
    return 1;
}
}   // namespace f4m_140af1b30

// @f4 0x140af1be0
namespace f4m_140af1be0 {
extern void* DAT_1458d4980;  // the target

void FUN_1401a3e50(void* target, void* first, void* second, uint8_t value);  // the call

// src: reasoned name. A functor holding the first argument and a pointer to the byte passed on.
struct CallFunctorBE0 {
    void* first;            // 00
    const uint8_t* value;   // 08
};

// src: reasoned name (one instance of a functor template). Calls 0x1401a3e50 on the global target with the stored
// first argument, the item and the byte; asks to continue.
uint32_t FUN_140af1be0(CallFunctorBE0* functor, void* unused, void* item)
{
    FUN_1401a3e50(DAT_1458d4980, functor->first, item, *functor->value);
    return 1;
}
}   // namespace f4m_140af1be0

// @f4 0x140af1c10
namespace f4m_140af1c10 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* FUN_1401a7c70(PairCheckObject* object, uint32_t which);  // the value for the object
bool FUN_140aed570(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template; the first parameter is the unused owner). True when both
// pointers are set and the object passes 0x140aed570 with its value for the index.
bool FUN_140af1c10(void* owner, PairCheckObject* object, uint32_t which)
{
    if (object->first && object->second && FUN_140aed570(object, FUN_1401a7c70(object, which))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140af1c10

// @f4 0x140af1c60
namespace f4m_140af1c60 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* FUN_1401a7c70(PairCheckObject* object);                 // the value for the object
bool FUN_140aed570(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template). True when both pointers are set and the object passes
// 0x140aed570 with its value.
bool FUN_140af1c60(PairCheckObject* object)
{
    if (object->first && object->second && FUN_140aed570(object, FUN_1401a7c70(object))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140af1c60

// @f4 0x140af1cd0
namespace f4m_140af1cd0 {
class FilterSet;
class FilterArg;

// src: reasoned name. An item whose key at +0x18 is tested.
struct FilteredItem {
    char unk00[0x18];
    void* key;  // 18
};

bool FUN_140af0250(FilterSet* set, void* key, FilterArg* arg);  // whether the set holds the key

// src: reasoned name. A visitor that goes on while its set does not hold the items' keys.
struct NotInSetVisitor {
    uint32_t FUN_140af1cd0(const FilteredItem* item);

    FilterSet* set;  // 00
    FilterArg* arg;  // 08
};

// Asks for the next item while the set does not hold this item's key (1), stops otherwise (0).
uint32_t NotInSetVisitor::FUN_140af1cd0(const FilteredItem* item)
{
    return !FUN_140af0250(set, item->key, arg);
}
}   // namespace f4m_140af1cd0

// @f4 0x140af1d00
namespace f4m_140af1d00 {
class PairCheckValue;

// src: reasoned name. An object with two pointers that must both be set.
struct PairCheckObject {
    void* first;   // 00
    void* second;  // 08
};

PairCheckValue* FUN_1401a7c70(PairCheckObject* object, uint32_t which);  // the value for the object
bool FUN_140aed570(PairCheckObject* object, PairCheckValue* value);    // the test

// src: reasoned name (one instance of a test template; the first parameter is the unused owner). True when both
// pointers are set and the object passes 0x140aed570 with its value for the index.
bool FUN_140af1d00(void* owner, PairCheckObject* object, uint32_t which)
{
    if (object->first && object->second && FUN_140aed570(object, FUN_1401a7c70(object, which))) {
        return true;
    }
    return false;
}
}   // namespace f4m_140af1d00

// @f4 0x140af1d50
namespace f4m_140af1d50 {
class CheckedValue;

CheckedValue* FUN_1401a7c70(void* pair);  // the value the pair stands for

// src: reasoned name. A pair of required pointers checked against a value.
class CheckedPair {
public:
    bool FUN_140aed570(CheckedValue* value);  // whether the pair accepts the value
    bool FUN_140af1d50();

    void* first;   // 00
    void* second;  // 08
};

// Whether both pointers are set and the pair accepts its own value.
bool CheckedPair::FUN_140af1d50()
{
    return first && second && FUN_140aed570(FUN_1401a7c70(this));
}
}   // namespace f4m_140af1d50

// @f4 0x140af1da0
namespace f4m_140af1da0 {
struct Form;
struct FormMatch;
struct InventoryEntries;
struct FormIndex;
struct MatchAllocator;

struct FormMatches
{
    void* heap;
    FormMatch* entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;
};

struct FormMatchVisitor
{
    Form* const& form;
    FormMatches* matches;
};

struct IndexedFormVisitor
{
    MatchAllocator* allocator;
    FormMatchVisitor* visitor;
};

struct InventoryReadLock;
void FUN_141b10930(InventoryReadLock* lock);
void FUN_141b10bf0(InventoryReadLock* lock);

struct InventoryReadScope
{
    InventoryReadLock* lock;

    void Enter(InventoryReadLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
        {
            FUN_141b10bf0(lock);
        }
    }
};

struct LoadedInventory
{
    InventoryEntries* Entries()
    {
        const size_t entriesOffset = 0x58;
        return reinterpret_cast<InventoryEntries*>(reinterpret_cast<uint8_t*>(this) + entriesOffset);
    }

    InventoryReadLock* Lock()
    {
        const size_t lockOffset = 0x78;
        return reinterpret_cast<InventoryReadLock*>(reinterpret_cast<uint8_t*>(this) + lockOffset);
    }
};

struct InventoryState
{
    LoadedInventory* LoadedEntries() const
    {
        const size_t inventoryOffset = 0xf8;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<LoadedInventory* const*>(fields + inventoryOffset);
    }
};

extern InventoryState* DAT_145aa4388;
void FUN_141b114b0(FormMatches* matches);
FormIndex* FUN_1404011f0(InventoryState* state);
MatchAllocator* FUN_1401a5f80();
void FUN_140af5590(InventoryEntries* entries, FormMatchVisitor* visitor);
void FUN_140af5ac0(FormIndex* index, IndexedFormVisitor* visitor);

void FUN_140af1da0(Form* form, FormMatches& matches)
{
    if (!form)
    {
        return;
    }

    if (matches.entries)
    {
        FUN_141b114b0(&matches);
        matches.count = 0;
    }

    FormMatchVisitor visitor = { form, &matches };
    InventoryState* state = DAT_145aa4388;
    LoadedInventory* inventory = state->LoadedEntries();
    if (inventory)
    {
        InventoryReadScope lock;
        lock.Enter(inventory->Lock());
        FUN_140af5590(inventory->Entries(), &visitor);
        lock.Leave();
    }
    else
    {
        FormIndex* index = FUN_1404011f0(state);
        if (index)
        {
            IndexedFormVisitor indexedVisitor = { FUN_1401a5f80(), &visitor };
            FUN_140af5ac0(index, &indexedVisitor);
        }
    }
}
}   // namespace f4m_140af1da0

// @f4 0x140af1e90
namespace f4m_140af1e90 {
uint64_t FUN_1401a6c20(uint64_t, uint32_t, uint64_t, uint64_t);
uint64_t FUN_1401a6cd0(uint64_t);
uint64_t FUN_140af4960(uint64_t, uint64_t, uint32_t);

uint32_t FUN_140af1e90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value3 + 0x1a);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value2 + 0x1a);
    if (value5 != static_cast<uint8_t>(static_cast<uint32_t>(value4))) {
        return 1;
    }
    const uint64_t callResult1 = FUN_1401a6c20(arg2, 0, value3, value2);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    const uint64_t callResult2 = FUN_1401a6cd0(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_140af4960(value8, arg2, static_cast<uint32_t>(callResult2));
    return 1;
}
}   // namespace f4m_140af1e90

// @f4 0x140af1ef0
namespace f4m_140af1ef0 {
// FUN_140af1ef0: evaluates a value for the actor and an object: the item's base object when
// one is given and resolves, otherwise the actor's default (slot 87). Returns the default
// constant when there is no actor.

struct ValueObject;

class ValueActor
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual ValueObject* GetDefaultObject();
};

struct ValueItem
{
    unsigned char pad00[0x18];
    void* base;
};

extern float DAT_142c48d60;

ValueObject* FUN_14008a430(void* a_base);
float FUN_140661e80(ValueActor* a_actor, ValueObject* a_object);

struct ValueEvaluator
{
    float FUN_140af1ef0(ValueActor** a_actor, ValueItem* a_item);
};

float ValueEvaluator::FUN_140af1ef0(ValueActor** a_actor, ValueItem* a_item)
{
    ValueActor* actor = *a_actor;
    if (actor) {
        ValueObject* object = 0;
        if (a_item) {
            object = FUN_14008a430(a_item->base);
        }
        if (!object) {
            object = actor->GetDefaultObject();
        }
        return FUN_140661e80(actor, object);
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140af1ef0

// @f4 0x140af1f50
namespace f4m_140af1f50 {
// The default value.  src: reasoned name
extern "C" float DAT_142c48d60;

// The object's vtable, with the entry this function uses.  src: reasoned name
struct VTable
{
    char pad000[0x2b8];
    void* (*m_pVf2b8)(void* aObj);   // 0x2b8
};

// The object.  src: reasoned name
struct Obj
{
    VTable* m_pVtable;   // 0x00
};

// The optional source.  src: reasoned name
struct Some
{
    char pad000[0x18];
    void* m_p18;   // 0x18
};

// The owner.  src: reasoned name
struct Self
{
    Obj* m_p0;   // 0x00
};

// Resolves the source.  src: reasoned name
extern "C" void* FUN_14008a430(void* a1);

// Applies the value.  src: reasoned name
extern "C" float FUN_140661e80(void* a1, void* a2);

// Resolves the value and applies it.
// src: reasoned name
float FUN_140af1f50(Self* self, Some* a2)
{
    Obj* p = self->m_p0;
    if (p != NULL)
    {
        void* r = NULL;
        if (a2 != NULL)
            r = FUN_14008a430(a2->m_p18);
        if (r == NULL)
            r = p->m_pVtable->m_pVf2b8(p);

        return FUN_140661e80(p, r);
    }
    return DAT_142c48d60;
}
}   // namespace f4m_140af1f50

// @f4 0x140af1fe0
namespace f4m_140af1fe0 {
struct RefObj_140af1fe0
{
    virtual ~RefObj_140af1fe0() throw();
    long refCount;      // 0x8
};

struct Holder_140af1fe0
{
    void* first;                // 0x0
    RefObj_140af1fe0* obj;      // 0x8
};

struct Target_140af1fe0;

void* FUN_1401a61f0(Target_140af1fe0** src, int arg) throw();
Holder_140af1fe0* FUN_1402f7b50(Holder_140af1fe0* out, void* a, void* b) throw();

struct Lambda_140af1fe0
{
    Target_140af1fe0*** src;    // 0x0
    uint32_t* index;            // 0x8

    Holder_140af1fe0* FUN_140af1fe0(Holder_140af1fe0* out);
};

Holder_140af1fe0* Lambda_140af1fe0::FUN_140af1fe0(Holder_140af1fe0* out)
{
    Holder_140af1fe0 tmp;
    Target_140af1fe0* t = **src;
    Holder_140af1fe0* h = FUN_1402f7b50(&tmp, t, FUN_1401a61f0(*src, *index));
    FUN_1402f7b50(out, h->first, h->obj);
    RefObj_140af1fe0* o = tmp.obj;
    if (o && _InterlockedDecrement(&o->refCount) == 0)
        delete o;
    return out;
}
}   // namespace f4m_140af1fe0
