// src/f4staging/f4blk_140be0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>

// @f4 0x140be2300
namespace f4m_140be2300 {
// src: PDB 1.10.155 - ActorValueOwner virtual interface
class ActorValueOwner {
public:
    virtual void unk00();
    virtual float GetActorValue(void* pResistance);
};

// src: reasoned - actor layout around its value owner
struct Actor {
    uint64_t pad[0x58 / 8];
    ActorValueOwner actorValueOwner;
};

// src: PDB 1.10.155 - BGSDefaultObject::pForm
struct BGSDefaultObject {
    uint64_t pad[4];
    void* pForm;                 // +0x20
};

// src: PDB 1.10.155 - resistance accumulator slot
struct ResistanceEntry {
    float value;                 // +0x00
    uint8_t flag;                // +0x04
};

// src: reasoned - owner of the resistance accumulator buffer
struct ResistanceBuffer {
    uint64_t pad;
    ResistanceEntry* entries;    // +0x08
};

// src: PDB 1.10.155 - resistance lookup entry
struct ResistanceLookup {
    void* pResistance;           // +0x00
    BGSDefaultObject* pImmunityPerk; // +0x08
    uint32_t uiPosition;         // +0x10
};

// src: reasoned - the lambda captured by InventoryUserUIUtils::ForEachResistance
struct ResistanceFunctor {
    void* resistanceOrderToType; // +0x00
    ResistanceBuffer* resistances; // +0x08
    Actor** ptargetActor;        // +0x10
};

extern "C" uint32_t FUN_140af0400();
extern "C" ResistanceLookup* FUN_140af03e0(uint32_t index);
extern "C" void FUN_14011f6f0(void* array, uint32_t* value);
extern "C" uint8_t FUN_140da6600(Actor* actor, void* perk);

// src: PC_PDB_2019 0x140be2300
void FUN_140be2300(ResistanceFunctor* functor)
{
    for (uint32_t index = 0; index < FUN_140af0400(); ++index) {
        ResistanceLookup* resistance = FUN_140af03e0(index);
        if (resistance == nullptr || resistance->pResistance == nullptr)
            continue;

        FUN_14011f6f0(functor->resistanceOrderToType, &resistance->uiPosition);

        uint64_t slot = resistance->uiPosition;
        ResistanceEntry* entries = functor->resistances->entries;
        entries[slot].value += (*functor->ptargetActor)->actorValueOwner.GetActorValue(resistance->pResistance);

        BGSDefaultObject* immunityPerk = resistance->pImmunityPerk;
        if (immunityPerk != nullptr && immunityPerk->pForm != nullptr) {
            uint64_t flagSlot = resistance->uiPosition;
            ResistanceEntry* flagEntries = functor->resistances->entries;
            flagEntries[flagSlot].flag = FUN_140da6600(*functor->ptargetActor, immunityPerk->pForm) != 0;
        }
    }
}
}   // namespace f4m_140be2300

// @f4 0x140be23e0
namespace f4m_140be23e0 {
struct Object
{
    uint8_t unknown000[0x40];
    uint32_t* items;
    uint8_t unknown048[0x8];
    uint32_t count;
};

bool FUN_140bd4740(const uint32_t* item, bool flag);

void FUN_140be23e0(Object* object, uint8_t** result)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
    {
        uint32_t item = object->items[index];
        **result = FUN_140bd4740(&item, true);
        keepGoing = **result == 0;
    }
}
}   // namespace f4m_140be23e0

// @f4 0x140be24d0
namespace f4m_140be24d0 {
// Allocator block at the front of a scrap-backed BSTArray.
struct VatsScrapAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// One VATS target entry: the referring object and its body part.
struct VatsTarget {
    void* referrer;
    void* bodyPart;
};

// Scrap-backed array of VATS targets; the shared base supplies the element count.
struct VatsTargetArray : VatsScrapAllocator, BSTArrayBase {
};

// IsInArray<VatsTarget>  // src: PDB 1.10.155
bool FUN_140be24d0(VatsTargetArray* arArray, VatsTarget* arValue, void* arFunctor)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    (void)arFunctor;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(void**)((char*)arArray->pBuffer + byteOffset) == arValue->referrer &&
        *(void**)((char*)arArray->pBuffer + byteOffset + 8) == arValue->bodyPart)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(VatsTarget);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace f4m_140be24d0

// @f4 0x140be2530
namespace f4m_140be2530 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool FUN_140be2530(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_140be2530

// @f4 0x140be2590
namespace f4m_140be2590 {
// Private type for FUN_140be2590 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140be2590(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140be2590

// @f4 0x140be25f0
namespace f4m_140be25f0 {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140be25f0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140be25f0

// @f4 0x140be2650
namespace f4m_140be2650 {
struct Manager140be2650 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140be2650 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140be2650* DAT_145a65378;
extern Source140be2650* DAT_1458cec18;
extern char DAT_145a65410[];
Manager140be2650* FUN_140a7cea0(void* storage, void* source);
void FUN_140be6d30(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140be2650(void* item)
{
    Manager140be2650* manager = DAT_145a65378;
    if (manager == NULL)
    {
        manager = FUN_140a7cea0(DAT_145a65410, DAT_1458cec18->data);
        DAT_145a65378 = manager;
    }
    FUN_140be6d30(manager->items, item);
}
}   // namespace f4m_140be2650

// @f4 0x140be26a0
namespace f4m_140be26a0 {
struct Manager140be26a0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140be26a0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140be26a0* DAT_145a64320;
extern Source140be26a0* DAT_1458cec18;
extern char DAT_145a64630[];
Manager140be26a0* FUN_140a57900(void* storage, void* source);
void FUN_140be7030(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140be26a0(void* item)
{
    Manager140be26a0* manager = DAT_145a64320;
    if (manager == NULL)
    {
        manager = FUN_140a57900(DAT_145a64630, DAT_1458cec18->data);
        DAT_145a64320 = manager;
    }
    FUN_140be7030(manager->items, item);
}
}   // namespace f4m_140be26a0

// @f4 0x140be26f0
namespace f4m_140be26f0 {
struct Manager140be26f0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140be26f0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140be26f0* DAT_145a64348;
extern Source140be26f0* DAT_1458cec18;
extern char DAT_145a64860[];
Manager140be26f0* FUN_140a579b0(void* storage, void* source);
void FUN_140be7330(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140be26f0(void* item)
{
    Manager140be26f0* manager = DAT_145a64348;
    if (manager == NULL)
    {
        manager = FUN_140a579b0(DAT_145a64860, DAT_1458cec18->data);
        DAT_145a64348 = manager;
    }
    FUN_140be7330(manager->items, item);
}
}   // namespace f4m_140be26f0

// @f4 0x140be2760
namespace f4m_140be2760 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_140be0800(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_140be09c0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_140be2760(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_140be0800(list, context, 0, last);
            if (pivot != 0)
                FUN_140be09c0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_140be09c0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140be2760

// @f4 0x140be27e0
namespace f4m_140be27e0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140be08f0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140be0a50(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140be27e0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140be08f0(list, key, 0, last);
            if (found != 0) {
                FUN_140be0a50(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140be0a50(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140be27e0

// @f4 0x140be28b0
namespace f4m_140be28b0 {
struct UpdateTarget;

// A small array of pointers: sixteen kept inline (flag bit 31), more on the heap.
struct SmallPointerArray
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		UpdateTarget** m_heap;
		UpdateTarget* m_inline[16];
	};
	unsigned int m_size;

	UpdateTarget** data() { return (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap; }
	UpdateTarget** begin() { return m_size == 0 ? 0 : data(); }
	UpdateTarget** end() { return m_size ? data() + m_size : 0; }
};

// A visitor built on the stack for each element.
struct TargetUpdater
{
	unsigned long long m_state[58];

	void FUN_14210dbe0(UpdateTarget* a_target);
	void FUN_14210def0(float a_delta);
	void FUN_14210dd70();
};

struct TargetList
{
	SmallPointerArray m_targets;

	void FUN_140be28b0(float a_delta);
};

void TargetList::FUN_140be28b0(float a_delta)
{
	for (UpdateTarget* target : m_targets)
	{
		TargetUpdater updater;
		updater.FUN_14210dbe0(target);
		updater.FUN_14210def0(a_delta);
		updater.FUN_14210dd70();
	}
}
}   // namespace f4m_140be28b0

// @f4 0x140be2a90
namespace f4m_140be2a90 {
void FUN_140be2b50(void* apThis);

void* FUN_140be2a90(void* apThis)
{
	FUN_140be2b50(apThis);
	return apThis;
}
}   // namespace f4m_140be2a90

// @f4 0x140be2ab0
namespace f4m_140be2ab0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>>: a BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>.
class BSTTupleTESObjectREFRBGSBodyPartScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleTESObjectREFRBGSBodyPartScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleTESObjectREFRBGSBodyPartScrapArray* BSTTupleTESObjectREFRBGSBodyPartScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<TESObjectREFR*,BGSBodyPart*>) */);
    return this;
}
}   // namespace f4m_140be2ab0

// @f4 0x140be2b20
namespace f4m_140be2b20 {
void FUN_141b10d00(void*);

void* FUN_140be2b20(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140be2b20

// @f4 0x140be2b50
namespace f4m_140be2b50 {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* FUN_140be2b50(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::FUN_140be2b50(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (FUN_141b10d50(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_140be2b50

// @f4 0x140be2be0
namespace f4m_140be2be0 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be2be0(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((arg0 + 0x18) - 0x8)) = 0;
    FUN_141b10d00((arg0 + 0x18));
    out1.f0 = DAT_142c49db8;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x18), &out1, arg1, 0x10);
    return arg0;
}
}   // namespace f4m_140be2be0

// @f4 0x140be2c50
namespace f4m_140be2c50 {
namespace ActionPoints {  // src: PDB 1.10.155
    enum Action {
        kActionNone = 0
    };
}

// NiPointer<T>: the engine's reference-counted pointer; copying one takes a reference.
// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther)
    {
        m_pObject = arOther.m_pObject;
        T* pObject = arOther.m_pObject;
        if (pObject != nullptr)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class BGSBodyPart;

namespace VATSMenuPrivate {
    // One entry of the VATS action list.  // src: PDB 1.10.155
    struct ActionInfo
    {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned int uiNumRoundsToFire;
        unsigned int uiLoadedAmmoCount;
        float fActionPointCost;
        float fChanceToHit;
        float fDamageMult;
        bool bAttackSuccess;
        bool bCritical;
    };

    // BSTSmallArrayHeapAllocator<168>: room for three ActionInfo entries.  // src: PDB 1.10.155
    struct ActionInfoArrayAllocator
    {
        struct {
            unsigned __int32 uiAllocSize : 31;
            unsigned __int32 uiUsingInternalBuffer : 1;
        } core;
        union {
            unsigned __int8 internalBytes[168];
            ActionInfo* pExternal;
        } buffer;
    };

    // BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>  // src: PDB 1.10.155
    struct ActionInfoArray : ActionInfoArrayAllocator, BSTArrayBase
    {
    };

    // The allocator callback the shared array logic grows through.  // src: PDB 1.10.155
    struct ActionInfoArrayFunctor
    {
        const void* vftable;
        ActionInfoArray* allocator;
    };
}  // namespace VATSMenuPrivate

extern const unsigned char DAT_142d28040[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>> vftable
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable

extern "C" void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase::BSTArrayBase
extern "C" void FUN_141b10d50(BSTArrayBase* base, VATSMenuPrivate::ActionInfoArrayFunctor* functor, uint32_t count, uint32_t itemSize);  // BSTArrayBase::InitialReserve
extern "C" uint32_t FUN_141b10d80(BSTArrayBase* base, VATSMenuPrivate::ActionInfoArrayFunctor* functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized

// The copy constructor of the VATS action list.  // src: reasoned
VATSMenuPrivate::ActionInfoArray* FUN_140be2c50(VATSMenuPrivate::ActionInfoArray* self, const VATSMenuPrivate::ActionInfoArray* aCopy)
{
    self->core.uiAllocSize = 0;
    self->core.uiUsingInternalBuffer = 1;
    FUN_141b10d00(static_cast<BSTArrayBase*>(self));

    VATSMenuPrivate::ActionInfoArrayFunctor functor;
    functor.vftable = DAT_142d28040;
    functor.allocator = self;
    FUN_141b10d50(static_cast<BSTArrayBase*>(self), &functor, aCopy->size, sizeof(VATSMenuPrivate::ActionInfo));

    const VATSMenuPrivate::ActionInfo* p = aCopy->size == 0 ? nullptr : (aCopy->core.uiUsingInternalBuffer ? reinterpret_cast<const VATSMenuPrivate::ActionInfo*>(aCopy->buffer.internalBytes) : aCopy->buffer.pExternal);
    const VATSMenuPrivate::ActionInfo* pEnd = aCopy->size == 0 ? nullptr : (aCopy->core.uiUsingInternalBuffer ? reinterpret_cast<const VATSMenuPrivate::ActionInfo*>(aCopy->buffer.internalBytes) : aCopy->buffer.pExternal) + aCopy->size;

    const void* pBaseVftable = DAT_142c496c8;
    while (p != pEnd) {
        VATSMenuPrivate::ActionInfoArrayFunctor addFunctor;
        addFunctor.vftable = DAT_142d28040;
        addFunctor.allocator = self;
        uint32_t index = FUN_141b10d80(static_cast<BSTArrayBase*>(self), &addFunctor, self->core.uiAllocSize, sizeof(VATSMenuPrivate::ActionInfo));
        addFunctor.vftable = pBaseVftable;

        if (index != 0xFFFFFFFF) {
            VATSMenuPrivate::ActionInfo* entry = (self->core.uiUsingInternalBuffer ? reinterpret_cast<VATSMenuPrivate::ActionInfo*>(self->buffer.internalBytes) : self->buffer.pExternal) + index;
            if (entry != nullptr)
                new (entry) VATSMenuPrivate::ActionInfo(*p);
        }
        ++p;
    }
    return self;
}
}   // namespace f4m_140be2c50

// @f4 0x140be2e00
namespace f4m_140be2e00 {
void FUN_141b10d00(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140be2e00(char* arg0)
{
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0xB0));
    return arg0;
}
}   // namespace f4m_140be2e00

// @f4 0x140be2e30
namespace f4m_140be2e30 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140be2e30(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140be2e30

// @f4 0x140be2e50
namespace f4m_140be2e50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140be2e50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140be2e50

// @f4 0x140be2e70
namespace f4m_140be2e70 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28068[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be2e70(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0xB88));
    out1.f0 = DAT_142d28068;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0xB88), &out1, arg1, 0xB8);
    return arg0;
}
}   // namespace f4m_140be2e70

// @f4 0x140be2ee0
namespace f4m_140be2ee0 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d19240[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be2ee0(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0x88));
    out1.f0 = DAT_142d19240;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x88), &out1, arg1, 8);
    return arg0;
}
}   // namespace f4m_140be2ee0

// @f4 0x140be2f50
namespace f4m_140be2f50 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28018[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be2f50(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0x388));
    out1.f0 = DAT_142d28018;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x388), &out1, arg1, 0x38);
    return arg0;
}
}   // namespace f4m_140be2f50

// @f4 0x140be2fc0
namespace f4m_140be2fc0 {
void FUN_141b10d00(char*);
void FUN_141b10d50(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28090[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140be2fc0(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    FUN_141b10d00((arg0 + 0x28));
    out1.f0 = DAT_142d28090;
    out1.f8 = arg0;
    FUN_141b10d50((arg0 + 0x28), &out1, arg1, 1);
    return arg0;
}
}   // namespace f4m_140be2fc0
