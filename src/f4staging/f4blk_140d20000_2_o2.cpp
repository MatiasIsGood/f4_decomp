// src/f4staging/f4blk_140d20000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140d22040
namespace f4m_140d22040 {
struct BSTEventSinkBeamProjectileImpactEvent;  // BSTEventSink<BeamProjectileImpactEvent>

// BSTArray<BSTEventSink<BeamProjectileImpactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBeamProjectileImpactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBeamProjectileImpactEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBeamProjectileImpactEvent*));
}
}   // namespace f4m_140d22040

// @f4 0x140d220b0
namespace f4m_140d220b0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140d220b0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140d220b0

// @f4 0x140d22260
namespace f4m_140d22260 {
void FUN_140d22260(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140d22260

// @f4 0x140d22300
namespace f4m_140d22300 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140d22260(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140d22300(BSTEventSink* sink);
};

void BSTEventSource::FUN_140d22300(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140d22260(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140d22300

// @f4 0x140d22510
namespace f4m_140d22510 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d22510(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d22510

// @f4 0x140d22560
namespace f4m_140d22560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d22560(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d22560

// @f4 0x140d225c0
namespace f4m_140d225c0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140d225c0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140d225c0

// @f4 0x140d225f0
namespace f4m_140d225f0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140d225f0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140d225f0

// @f4 0x140d22630
namespace f4m_140d22630 {
extern "C" void* FUN_140e10f10(void* self, uint32_t id);

struct FUN_140d22630_Struct {
    uint8_t* unk00;
    uint64_t* unk08;
    uint8_t* unk10;
};

extern "C" bool FUN_140d22630(FUN_140d22630_Struct* self, void* param)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param) + 0x18);
    void* result = FUN_140e10f10(*reinterpret_cast<void**>(self->unk08), id);
    *self->unk00 = (result != nullptr);
    *self->unk10 = 1;
    return *self->unk00 != 0;
}
}   // namespace f4m_140d22630

// @f4 0x140d22690
namespace f4m_140d22690 {
// addr: 0x140d22690
// src: PC_PDB_2019 0x140d22690
// src: public symbol name, PC_PDB_2019 0x140d22690

// BGSEquipIndex
struct BGSEquipIndex_140d22690
{
    uint32_t uiIndex;
};

struct EnchantmentItem_140d22690;
struct MagicItem_140d22690;

// Actor
struct Actor_140d22690
{
    // GetCurrentWeaponEnchantment
    EnchantmentItem_140d22690* FUN_140e10f10(BGSEquipIndex_140d22690 aIndex) const throw();
    // SetCurrentWeaponEnchantment
    void FUN_140e10ea0(EnchantmentItem_140d22690* apEnchantment, BGSEquipIndex_140d22690 aIndex) throw();
    // SetSelectedSpell
    void FUN_140e13c90(int aeSource, MagicItem_140d22690* apSpell) throw();
};

int FUN_140e11740(Actor_140d22690* apActor, BGSEquipIndex_140d22690 aIndex) throw();

// BGSObjectInstanceT<TESObjectWEAP> equip data
struct EquippedWeapon_140d22690
{
    uint8_t pad00[0x18];
    BGSEquipIndex_140d22690 equipIndex;
};

// BSContainer::ForEachResult
enum ForEachResult_140d22690
{
    kStop_140d22690 = 0,
    kContinue_140d22690 = 1
};

// captured lambda state
struct Lambda_140d22690
{
    Actor_140d22690** ppActor;
    EnchantmentItem_140d22690** ppEnchantment;
    uint32_t* puiMask;
};

ForEachResult_140d22690 FUN_140d22690(Lambda_140d22690* self, const EquippedWeapon_140d22690& arEquippedWeapon) throw()
{
    if (!(*self->ppActor)->FUN_140e10f10(arEquippedWeapon.equipIndex))
    {
        (*self->ppActor)->FUN_140e10ea0(*self->ppEnchantment, arEquippedWeapon.equipIndex);
        (*self->ppActor)->FUN_140e13c90(FUN_140e11740(*self->ppActor, arEquippedWeapon.equipIndex),
            (MagicItem_140d22690*)*self->ppEnchantment);
    }
    *self->puiMask |= 1 << arEquippedWeapon.equipIndex.uiIndex;
    return kContinue_140d22690;
}
}   // namespace f4m_140d22690

// @f4 0x140d22740
namespace f4m_140d22740 {
extern "C" uint64_t FUN_140e10f10(void* self, uint32_t index);
extern "C" void FUN_140e10ea0(void* self, uint32_t a, uint32_t b);
extern "C" uint32_t FUN_140e11740(void* self, uint32_t index);
extern "C" void FUN_140e13c90(void* self, uint32_t a, uint32_t b);

struct FUN_140d22740_Inner {
    uint64_t unk00;
};

struct FUN_140d22740_Arg {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

struct FUN_140d22740_Self {
    FUN_140d22740_Inner** unk00;
    uint64_t* unk08;
};

extern "C" uint32_t FUN_140d22740(FUN_140d22740_Self* self, FUN_140d22740_Arg* arg)
{
    uint64_t result = FUN_140e10f10(self->unk00[0], arg->unk18);
    uint64_t* ptr = reinterpret_cast<uint64_t*>(self->unk08);
    if (result == *ptr) {
        FUN_140e10ea0(self->unk00[0], 0, arg->unk18);
        uint32_t value = FUN_140e11740(self->unk00[0], arg->unk18);
        FUN_140e13c90(self->unk00[0], value, 0);
    }
    return 1;
}
}   // namespace f4m_140d22740

// @f4 0x140d227b0
namespace f4m_140d227b0 {
// src: PC_PDB_2019 0x140d227b0

class Actor;

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

namespace ActiveEffectFactory {
struct CheckTargetArgs {
    MagicTarget* target;
};
}

class Actor {
public:
    virtual void vf_000(); virtual void vf_001(); virtual void vf_002(); virtual void vf_003();
    virtual void vf_004(); virtual void vf_005(); virtual void vf_006(); virtual void vf_007();
    virtual void vf_008(); virtual void vf_009(); virtual void vf_00A(); virtual void vf_00B();
    virtual void vf_00C(); virtual void vf_00D(); virtual void vf_00E(); virtual void vf_00F();
    virtual void vf_010(); virtual void vf_011(); virtual void vf_012(); virtual void vf_013();
    virtual void vf_014(); virtual void vf_015(); virtual void vf_016(); virtual void vf_017();
    virtual void vf_018(); virtual void vf_019(); virtual void vf_01A(); virtual void vf_01B();
    virtual void vf_01C(); virtual void vf_01D(); virtual void vf_01E(); virtual void vf_01F();
    virtual void vf_020(); virtual void vf_021(); virtual void vf_022(); virtual void vf_023();
    virtual void vf_024(); virtual void vf_025(); virtual void vf_026(); virtual void vf_027();
    virtual void vf_028(); virtual void vf_029(); virtual void vf_02A(); virtual void vf_02B();
    virtual void vf_02C(); virtual void vf_02D(); virtual void vf_02E(); virtual void vf_02F();
    virtual void vf_030(); virtual void vf_031(); virtual void vf_032(); virtual void vf_033();
    virtual void vf_034(); virtual void vf_035(); virtual void vf_036(); virtual void vf_037();
    virtual void vf_038(); virtual void vf_039(); virtual void vf_03A(); virtual void vf_03B();
    virtual void vf_03C(); virtual void vf_03D(); virtual void vf_03E(); virtual void vf_03F();
    virtual void vf_040(); virtual void vf_041(); virtual void vf_042(); virtual void vf_043();
    virtual void vf_044(); virtual void vf_045(); virtual void vf_046(); virtual void vf_047();
    virtual void vf_048(); virtual void vf_049(); virtual void vf_04A(); virtual void vf_04B();
    virtual void vf_04C(); virtual void vf_04D(); virtual void vf_04E(); virtual void vf_04F();
    virtual void vf_050(); virtual void vf_051(); virtual void vf_052(); virtual void vf_053();
    virtual void vf_054(); virtual void vf_055(); virtual void vf_056(); virtual void vf_057();
    virtual void vf_058(); virtual void vf_059(); virtual void vf_05A(); virtual void vf_05B();
    virtual void vf_05C(); virtual void vf_05D(); virtual void vf_05E(); virtual void vf_05F();
    virtual void vf_060(); virtual void vf_061(); virtual void vf_062(); virtual void vf_063();
    virtual void vf_064(); virtual void vf_065(); virtual void vf_066(); virtual void vf_067();
    virtual void vf_068(); virtual void vf_069(); virtual void vf_06A(); virtual void vf_06B();
    virtual void vf_06C(); virtual void vf_06D(); virtual void vf_06E(); virtual void vf_06F();
    virtual void vf_070(); virtual void vf_071(); virtual void vf_072(); virtual void vf_073();
    virtual void vf_074(); virtual void vf_075(); virtual void vf_076(); virtual void vf_077();
    virtual void vf_078(); virtual void vf_079(); virtual void vf_07A(); virtual void vf_07B();
    virtual void vf_07C(); virtual void vf_07D(); virtual void vf_07E(); virtual void vf_07F();
    virtual void vf_080(); virtual void vf_081(); virtual void vf_082(); virtual void vf_083();
    virtual void vf_084(); virtual void vf_085(); virtual void vf_086(); virtual void vf_087();
    virtual void vf_088(); virtual void vf_089(); virtual void vf_08A(); virtual void vf_08B();
    virtual void vf_08C(); virtual void vf_08D(); virtual void vf_08E(); virtual void vf_08F();
    virtual void vf_090(); virtual void vf_091(); virtual void vf_092(); virtual void vf_093();
    virtual void vf_094(); virtual void vf_095(); virtual void vf_096(); virtual void vf_097();
    virtual void vf_098(); virtual void vf_099(); virtual void vf_09A(); virtual void vf_09B();
    virtual void vf_09C(); virtual void vf_09D(); virtual void vf_09E(); virtual void vf_09F();
    virtual void vf_0A0(); virtual void vf_0A1(); virtual void vf_0A2(); virtual void vf_0A3();
    virtual void vf_0A4(); virtual void vf_0A5(); virtual void vf_0A6(); virtual void vf_0A7();
    virtual void vf_0A8(); virtual void vf_0A9(); virtual void vf_0AA(); virtual void vf_0AB();
    virtual void vf_0AC(); virtual void vf_0AD(); virtual void vf_0AE(); virtual void vf_0AF();
    virtual void vf_0B0(); virtual void vf_0B1(); virtual void vf_0B2(); virtual void vf_0B3();
    virtual void vf_0B4(); virtual void vf_0B5(); virtual void vf_0B6(); virtual void vf_0B7();
    virtual void vf_0B8(); virtual void vf_0B9(); virtual void vf_0BA(); virtual void vf_0BB();
    virtual void vf_0BC(); virtual void vf_0BD(); virtual void vf_0BE(); virtual void vf_0BF();
    virtual bool fn_600(bool b);
    int GetEnhanceSlot() { return (weaponInstance >> 1) & 7; }
    uint8_t pad_008[0x134 - 0x8];
    uint32_t weaponInstance;
    uint8_t pad_138[0x300 - 0x138];
    void* process;
};

struct lambda_76cad91b02cd94bdcb604ac7f6bb98ce {
    bool* bresult;
    Actor** pactor;
};

void FUN_140d23620(void* process, lambda_76cad91b02cd94bdcb604ac7f6bb98ce& lam);

// `anonymous namespace'::CheckEnhanceWeaponTarget
bool FUN_140d227b0(ActiveEffectFactory::CheckTargetArgs& arArgs) {
    bool bresult = false;
    MagicTarget* ptarget = arArgs.target;
    if (ptarget) {
        Actor* pactor = ptarget->GetTargetAsActor();
        if (pactor && !pactor->fn_600(false) && pactor->GetEnhanceSlot() >= 3) {
            lambda_76cad91b02cd94bdcb604ac7f6bb98ce lam;
            lam.bresult = &bresult;
            lam.pactor = &pactor;
            FUN_140d23620(pactor->process, lam);
        }
    }
    return bresult;
}
}   // namespace f4m_140d227b0

// @f4 0x140d22860
namespace f4m_140d22860 {
extern "C" void* FUN_140e10f10(void* self, uint32_t id);

struct Param_140d22860 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

struct FUN_140d22860_Struct {
    uint8_t* flag;
    void** container;
};

extern "C" bool FUN_140d22860(FUN_140d22860_Struct* self, Param_140d22860* param)
{
    void* result = FUN_140e10f10(*self->container, param->unk18);
    *self->flag = (result == nullptr);
    return *self->flag == 0;
}
}   // namespace f4m_140d22860

// @f4 0x140d228b0
namespace f4m_140d228b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d228b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d228b0

// @f4 0x140d22930
namespace f4m_140d22930 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d22930(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d22930

// @f4 0x140d229b0
namespace f4m_140d229b0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d229b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d229b0

// @f4 0x140d22a40
namespace f4m_140d22a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d22a40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d22a40

// @f4 0x140d22a90
namespace f4m_140d22a90 {
struct QueuedEntry {
    char pad0[0xc];
    volatile uint32_t flags;
};

struct PendingEntryQueue {
    void* head;
};

struct EntryQueueOwner {
    char pad0[0x100];
    PendingEntryQueue pendingQueue;
};

extern EntryQueueOwner* DAT_1438ccfd0;
void FUN_1400041b0(PendingEntryQueue* queue, QueuedEntry* entry);

// Queues the entry when its state bits read 1 or 2
// src: reasoned name
bool FUN_140d22a90(QueuedEntry** entryRef)
{
    EntryQueueOwner* owner = DAT_1438ccfd0;
    QueuedEntry* entry = *entryRef;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(&owner->pendingQueue, entry);
        state = entry->flags;
    }
    return true;
}
}   // namespace f4m_140d22a90

// @f4 0x140d22b10
namespace f4m_140d22b10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d22b10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d22b10

// @f4 0x140d22b30
namespace f4m_140d22b30 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d22b30(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d22b30

// @f4 0x140d22b80
namespace f4m_140d22b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d22b80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d22b80

// @f4 0x140d22bd0
namespace f4m_140d22bd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d22bd0(ManagedObject* const& object)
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
}   // namespace f4m_140d22bd0

// @f4 0x140d22c50
namespace f4m_140d22c50 {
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
int FUN_140d22c50(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d22c50

// @f4 0x140d22c90
namespace f4m_140d22c90 {
void FUN_1400115b0(void* apArg1);

int FUN_140d22c90(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140d22c90

// @f4 0x140d22cc0
namespace f4m_140d22cc0 {
struct ResultFlagsRef_140d22cc0
{
    uint8_t* found;
    uint8_t* unk08;
    uint8_t* done;
};

struct LookupContext_140d22cc0
{
    uint8_t* unk00;
    uint8_t* unk08;
};

struct LookupRequest_140d22cc0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t key;
};

void* FUN_140e10f10(void* table, uint32_t key);

struct ResultState_140d22cc0
{
    ResultFlagsRef_140d22cc0* refs;
};

bool FUN_140d22cc0(ResultState_140d22cc0* state, LookupRequest_140d22cc0* request)
{
    ResultFlagsRef_140d22cc0* refs = state->refs;
    uint8_t** tableSlot = (uint8_t**)refs->unk08;
    void* found = FUN_140e10f10(*tableSlot, request->key);
    *refs->found = found != 0;
    *refs->done = 1;
    return *refs->found != 0;
}
}   // namespace f4m_140d22cc0

// @f4 0x140d22d30
namespace f4m_140d22d30 {
uint64_t FUN_140e10f10(uint64_t, uint64_t);
void FUN_140e10ea0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_140e11740(uint64_t, uint64_t);
void FUN_140e13c90(uint64_t, uint64_t, uint64_t);

uint64_t FUN_140d22d30(int64_t *argument1,int64_t argument2)

{
  uint64_t *value1;
  uint32_t value2;
  int64_t value3;
  
  value1 = (uint64_t *)*argument1;
  value3 = FUN_140e10f10((uint64_t)(*(uint64_t *)*value1),(uint64_t)(*(uint32_t *)(argument2 + 0x18)));
  if (value3 == *(int64_t *)value1[1]) {
    FUN_140e10ea0((uint64_t)(*(uint64_t *)*value1),(uint64_t)(0),(uint64_t)(*(uint32_t *)(argument2 + 0x18)));
    value2 = (uint32_t)(FUN_140e11740((uint64_t)(*(uint64_t *)*value1),(uint64_t)(*(uint32_t *)(argument2 + 0x18))));
    FUN_140e13c90((uint64_t)(*(uint64_t *)*value1),(uint64_t)(value2),(uint64_t)(0));
  }
  return 1;
}
}   // namespace f4m_140d22d30

// @f4 0x140d22db0
namespace f4m_140d22db0 {
uint64_t FUN_140e10f10(uint64_t, uint64_t);

bool FUN_140d22db0(uint64_t *argument1,int64_t argument2)



{

  int64_t value1;

  

  argument1 = (uint64_t *)*argument1;

  value1 = FUN_140e10f10((uint64_t)(*(uint64_t *)argument1[1]),(uint64_t)(*(uint32_t *)(argument2 + 0x18)));

  *(bool *)*argument1 = value1 == 0;

  return *(char *)*argument1 == '\0';

}
}   // namespace f4m_140d22db0

// @f4 0x140d22e10
namespace f4m_140d22e10 {
struct Form_140d22e10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d22e10
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140d22e10** form);

struct Functor_140d22e10
{
    const uint8_t* formType;
    Collector_140d22e10** collector;

    uint32_t operator()(Form_140d22e10** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140d22e10(Functor_140d22e10* self, Form_140d22e10** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d22e10

// @f4 0x140d22e70
namespace f4m_140d22e70 {
extern uint64_t FUN_140e10f10(uint64_t, uint32_t);

int FUN_140d22e70(uint64_t *argument1,int64_t *argument2)
{
  uint64_t *value1;
  int64_t value2;

  if (*(char *)(*argument2 + 0x1a) == *(char *)*argument1) {
    value1 = *(uint64_t **)argument1[1];
    value2 = FUN_140e10f10((uint64_t)(*(uint64_t *)value1[1]), (uint32_t)((int)argument2[3]));
    *(bool *)*value1 = value2 != 0;
    *(uint8_t *)value1[2] = 1;
    return *(char *)*value1 != '\0';
  }
  return true;
}
}   // namespace f4m_140d22e70

// @f4 0x140d22fa0
namespace f4m_140d22fa0 {
struct Key22 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t kind1a;
};

struct Inner22 {
    void *ptr00;
};

struct Obj22 {
    uint8_t *flag00;
    Inner22 *inner08;
};

struct Slot22 {
    uint8_t *tag00;
    Obj22 **obj08;
};

struct Rec22 {
    Key22 *key00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t val18;
};

void *FUN_140e10f10(void *p, uint32_t v);

int FUN_140d22fa0(Slot22 *a, Rec22 *b)
{
    uint8_t tag = *a->tag00;
    if (b->key00->kind1a == tag) {
        Obj22 *o = *a->obj08;
        void *r = FUN_140e10f10(o->inner08->ptr00, b->val18);
        *o->flag00 = (r == nullptr);
        return *o->flag00 == 0;
    }
    return 1;
}
}   // namespace f4m_140d22fa0
