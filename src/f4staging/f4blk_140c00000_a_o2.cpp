// src/f4staging/f4blk_140c00000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"

// @f4 0x140c0a000
namespace f4m_140c0a000 {
// Does nothing (an empty override or callback).
void FUN_140c0a000()
{
}
}   // namespace f4m_140c0a000

// @f4 0x140c0a010
namespace f4m_140c0a010 {
// Does nothing (an empty override or callback).
void FUN_140c0a010()
{
}
}   // namespace f4m_140c0a010

// @f4 0x140c0a020
namespace f4m_140c0a020 {
// Does nothing (an empty override or callback).
void FUN_140c0a020()
{
}
}   // namespace f4m_140c0a020

// @f4 0x140c0a030
namespace f4m_140c0a030 {
// Returns the object pointer it is given.
void* FUN_140c0a030(void* object)
{
    return object;
}
}   // namespace f4m_140c0a030

// @f4 0x140c0a040
namespace f4m_140c0a040 {
// Returns the object pointer it is given.
void* FUN_140c0a040(void* object)
{
    return object;
}
}   // namespace f4m_140c0a040

// @f4 0x140c0a050
namespace f4m_140c0a050 {
// Returns the object pointer it is given.
void* FUN_140c0a050(void* object)
{
    return object;
}
}   // namespace f4m_140c0a050

// @f4 0x140c0a060
namespace f4m_140c0a060 {
// Returns the object pointer it is given.
void* FUN_140c0a060(void* object)
{
    return object;
}
}   // namespace f4m_140c0a060

// @f4 0x140c0a070
namespace f4m_140c0a070 {
// Returns the object pointer it is given.
void* FUN_140c0a070(void* object)
{
    return object;
}
}   // namespace f4m_140c0a070

// @f4 0x140c0a080
namespace f4m_140c0a080 {
// Returns the object pointer it is given.
void* FUN_140c0a080(void* object)
{
    return object;
}
}   // namespace f4m_140c0a080

// @f4 0x140c0a090
namespace f4m_140c0a090 {
// Returns the object pointer it is given.
void* FUN_140c0a090(void* object)
{
    return object;
}
}   // namespace f4m_140c0a090

// @f4 0x140c0a0a0
namespace f4m_140c0a0a0 {
// Returns the object it is given, unchanged.
void* FUN_140c0a0a0(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0a0

// @f4 0x140c0a0b0
namespace f4m_140c0a0b0 {
// Returns the object it is given, unchanged.
void* FUN_140c0a0b0(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0b0

// @f4 0x140c0a0c0
namespace f4m_140c0a0c0 {
// Returns the object pointer it is given.
void* FUN_140c0a0c0(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0c0

// @f4 0x140c0a0d0
namespace f4m_140c0a0d0 {
// Returns the object it is given, unchanged.
void* FUN_140c0a0d0(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0d0

// @f4 0x140c0a0e0
namespace f4m_140c0a0e0 {
// Returns the object it is given, unchanged.
void* FUN_140c0a0e0(void* object)
{
    return object;
}
}   // namespace f4m_140c0a0e0

// @f4 0x140c0a0f0
namespace f4m_140c0a0f0 {
// src: reasoned name: returns the identical pointer value.
void *IdentityValue(void *value) { return value; }
}   // namespace f4m_140c0a0f0

// @f4 0x140c0a100
namespace f4m_140c0a100 {
// Returns the object it is given, unchanged.
void* FUN_140c0a100(void* object)
{
    return object;
}
}   // namespace f4m_140c0a100

// @f4 0x140c0a110
namespace f4m_140c0a110 {
// Returns the object it is given, unchanged.
void* FUN_140c0a110(void* object)
{
    return object;
}
}   // namespace f4m_140c0a110

// @f4 0x140c0a120
namespace f4m_140c0a120 {
// Returns the object it was given; no other state is read.
void* FUN_140c0a120(void* object)
{
    return object;
}
}   // namespace f4m_140c0a120

// @f4 0x140c0a130
namespace f4m_140c0a130 {
// Returns its argument unchanged.
void *FUN_140c0a130(void *value)
{
    return value;
}
}   // namespace f4m_140c0a130

// @f4 0x140c0a140
namespace f4m_140c0a140 {
// Returns its argument unchanged.
void *FUN_140c0a140(void *value)
{
    return value;
}
}   // namespace f4m_140c0a140

// @f4 0x140c0a150
namespace f4m_140c0a150 {
// Returns its argument unchanged.
void *FUN_140c0a150(void *value)
{
    return value;
}
}   // namespace f4m_140c0a150

// @f4 0x140c0a160
namespace f4m_140c0a160 {
// Returns its argument unchanged.
void *FUN_140c0a160(void *value)
{
    return value;
}
}   // namespace f4m_140c0a160

// @f4 0x140c0a170
namespace f4m_140c0a170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a170(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a170

// @f4 0x140c0a180
namespace f4m_140c0a180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a180(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a180

// @f4 0x140c0a190
namespace f4m_140c0a190 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a190(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a190

// @f4 0x140c0a1a0
namespace f4m_140c0a1a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a1a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1a0

// @f4 0x140c0a1b0
namespace f4m_140c0a1b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140c0a1b0(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c0a1b0

// @f4 0x140c0a1c0
namespace f4m_140c0a1c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a1c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1c0

// @f4 0x140c0a1d0
namespace f4m_140c0a1d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a1d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1d0

// @f4 0x140c0a1e0
namespace f4m_140c0a1e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a1e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1e0

// @f4 0x140c0a1f0
namespace f4m_140c0a1f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a1f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a1f0

// @f4 0x140c0a200
namespace f4m_140c0a200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a200(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a200

// @f4 0x140c0a210
namespace f4m_140c0a210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a210(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a210

// @f4 0x140c0a220
namespace f4m_140c0a220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a220(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a220

// @f4 0x140c0a230
namespace f4m_140c0a230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a230(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a230

// @f4 0x140c0a240
namespace f4m_140c0a240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140c0a240(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140c0a240

// @f4 0x140c0a250
namespace f4m_140c0a250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a250

// @f4 0x140c0a260
namespace f4m_140c0a260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a260(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a260

// @f4 0x140c0a270
namespace f4m_140c0a270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a270(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a270

// @f4 0x140c0a280
namespace f4m_140c0a280 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c0a280(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c0a280

// @f4 0x140c0a290
namespace f4m_140c0a290 {
// Returns its argument unchanged.
void *FUN_140c0a290(void *value)
{
    return value;
}
}   // namespace f4m_140c0a290

// @f4 0x140c0a2a0
namespace f4m_140c0a2a0 {
// Returns its argument unchanged.
void *FUN_140c0a2a0(void *value)
{
    return value;
}
}   // namespace f4m_140c0a2a0

// @f4 0x140c0a2b0
namespace f4m_140c0a2b0 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140c0a2b0(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace f4m_140c0a2b0

// @f4 0x140c0a460
namespace f4m_140c0a460 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140c059c0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140c0a460(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140c059c0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140c0a460

// @f4 0x140c0a670
namespace f4m_140c0a670 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c0a670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c0a670

// @f4 0x140c0a6c0
namespace f4m_140c0a6c0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c0a6c0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c0a6c0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c0a6c0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c0a6c0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c0a6c0(void* context, Entry140c0a6c0** item)
{
    EntryManager140c0a6c0* manager = DAT_1458cd0a0;
    Entry140c0a6c0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c0a6c0

// @f4 0x140c0a730
namespace f4m_140c0a730 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140c0a730(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140c0a730

// @f4 0x140c0a790
namespace f4m_140c0a790 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140c0a790(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140c0a790

// @f4 0x140c0a7d0
namespace f4m_140c0a7d0 {
class BGSKeyword;   // src: PDB 1.10.155

// src: reasoned - the keyword interface subobject the armor carries at 0x210.
class KeywordFormInterface
{
public:
    virtual void Destroy();                                                     // slot 0 (+0x0)
    virtual bool HasKeyword(BGSKeyword const* apKeyword, void* apOwner) const;   // slot 1 (+0x8)
    virtual void UnresolvedSlot2();                                             // slot 2 (+0x10)
};

// src: PDB 1.10.155 - the armor, up to the keyword form; size 0x2E0.
class TESObjectARMO : public TESForm
{
public:
    char pad_0020[0x1E8];              // the base classes between TESForm and BGSKeywordForm
    void* keywordFormVtbl;             // 0x208, BGSKeywordForm's own vtable pointer
    KeywordFormInterface keywordForm;  // 0x210
};

BGSKeyword* FUN_1401e2a30();   // PowerArmor::GetFrameKeyword

namespace PipboyInventoryUtils
{
// src: PC_PDB_2019 0x140c0a7d0
bool MatchesSlot(TESObjectARMO const* apArmor, unsigned int aSlot)
{
    unsigned int filledSlots = apArmor != nullptr ? apArmor->GetFilledSlots() : 0;
    bool result = false;

    if (aSlot < 9)
    {
        switch (aSlot)
        {
        case 0:
            if ((filledSlots & 0x7C0) == 0)
            {
                if (apArmor == nullptr || !apArmor->keywordForm.HasKeyword(FUN_1401e2a30(), nullptr))
                    return false;
            }
            return true;
        case 1:
            result = (filledSlots & 0x4000) != 0;
            break;
        case 2:
            result = (filledSlots & 0x8000) != 0;
            break;
        case 3:
            result = (filledSlots & 0x1000) != 0;
            break;
        case 4:
            result = (filledSlots & 0x2000) != 0;
            break;
        case 5:
            result = (filledSlots & 0x800) != 0;
            break;
        case 6:
            result = (filledSlots & 0x10001) != 0;
            break;
        case 7:
            result = (filledSlots & 0x20000) != 0;
            break;
        case 8:
            result = (filledSlots & 0xC0000) == 0xC0000;
            break;
        default:
            result = false;
            break;
        }
    }
    return result;
}
}   // namespace PipboyInventoryUtils
}   // namespace f4m_140c0a7d0

// @f4 0x140c0a960
namespace f4m_140c0a960 {
class BGSKeyword;
class TBO_InstanceData;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** keywords;
    unsigned keywordCount;

public:
    bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const override;
};
class ArmorFormComponents {
    struct VirtualFunctions {
        void* formOperations[0x238 / sizeof(void*)];
        unsigned (*getSlotMask)(const ArmorFormComponents*);
    };
    unsigned char formComponents[0x208 - sizeof(void*)];

public:
    virtual ~ArmorFormComponents();
    unsigned GetSlotMask() const
    {
        return (*reinterpret_cast<const VirtualFunctions* const*>(this))->getSlotMask(this);
    }
};
class TESObjectARMO : public ArmorFormComponents, public BGSKeywordForm {};

extern "C" const BGSKeyword* FUN_1401e2a30();

namespace PipboyInventoryUtils {
inline bool MatchesSlot(const TESObjectARMO* armor, unsigned slot)
{
    const unsigned mask = armor ? armor->GetSlotMask() : 0;
    if (slot >= 9)
        return false;
    switch (slot) {
    case 0:
        if ((mask & 0x7c0) != 0 ||
            (armor && static_cast<const IKeywordFormBase*>(armor)->HasKeyword(FUN_1401e2a30(), nullptr)))
            return true;
        break;
    case 1: return (static_cast<unsigned char>(mask >> 14) & 1) != 0;
    case 2: return (static_cast<unsigned char>(mask >> 15) & 1) != 0;
    case 3: return (static_cast<unsigned char>(mask >> 12) & 1) != 0;
    case 4: return (static_cast<unsigned char>(mask >> 13) & 1) != 0;
    case 5: return (static_cast<unsigned char>(mask >> 11) & 1) != 0;
    case 6: return (mask & 0x10001) != 0;
    case 7: return (static_cast<unsigned char>(mask >> 17) & 1) != 0;
    case 8: return (mask & 0xc0000) == 0xc0000;
    }
    return false;
}
// src: PC_PDB_2019 0x140c0a960
unsigned GetNumSlotMatches(const TESObjectARMO* armor)
{
    unsigned count = 0;
    if (MatchesSlot(armor, 0)) {
        count = 5;
    } else {
        if (MatchesSlot(armor, 5))
            ++count;
        if (MatchesSlot(armor, 3))
            ++count;
        if (MatchesSlot(armor, 4))
            ++count;
        if (MatchesSlot(armor, 1))
            ++count;
        if (MatchesSlot(armor, 2))
            ++count;
    }
    bool coversHead = MatchesSlot(armor, 6);
    if (!coversHead)
        coversHead = MatchesSlot(armor, 7);
    if (!coversHead)
        coversHead = MatchesSlot(armor, 8);
    if (coversHead)
        ++count;
    return count;
}
}
}   // namespace f4m_140c0a960

// @f4 0x140c0aae0
namespace f4m_140c0aae0 {
struct Obj;
struct VTable
{
    uint8_t pad[0x238];
    unsigned (*GetFlag)(Obj* self);
};
struct Obj { VTable* vtbl; };

// src: PC_PDB_2019 0x140c0aae0
bool FUN_140c0aae0(Obj* a, Obj* b)
{
    bool result;
    result = false;
    if (a && b)
    {
        result = 0 != (((&a->vtbl)[0]->GetFlag(a)) & ((&b->vtbl)[0]->GetFlag(b)));
    }
    return result;
}
}   // namespace f4m_140c0aae0

// @f4 0x140c0ab30
namespace f4m_140c0ab30 {
class Form_140c0ab30
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual uint32_t GetFlags();
    char pad[0x1a - 8];
    uint8_t formType;
};

bool FUN_140c0ab30(Form_140c0ab30* form)
{
    if (form && form->formType == 0x1d && (form->GetFlags() & 0x7c0) != 0)
        return true;
    return false;
}
}   // namespace f4m_140c0ab30

// @f4 0x140c0ab70
namespace f4m_140c0ab70 {
char* FUN_1401414e0();
extern char* DAT_1459dd8d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c0ab70()
{
    char* result1 = FUN_1401414e0();
    if (result1 != 0) {
        char* value2 = DAT_1459dd8d0;
        char* value3 = *reinterpret_cast<char**>((result1 + 0x8));
        (*reinterpret_cast<void (***)(char*, char*, uint32_t)>((result1 + 0x8)))[1]((result1 + 0x8), value2, 0);
    }
}
}   // namespace f4m_140c0ab70

// @f4 0x140c0abb0
namespace f4m_140c0abb0 {
// A lock that many readers or one writer can hold.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void FUN_141b10930() throw();
    void FUN_141b10bf0() throw();

    uint32_t unk00;
    uint32_t unk04;
};

// Holds a lock for reading for as long as it lives.
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* toLock) throw() : lock(toLock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TESBoundObject;
struct InventoryStack;

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool FUN_1401a6c20(uint32_t unk) const throw();

    TESBoundObject* object;
    InventoryStack* stackData;
};

// Counts the items it is shown.
struct CountItems {
    uint32_t FUN_140c11f00(BGSInventoryItem& item) throw();
    uint32_t operator()(BGSInventoryItem& item) throw() { return FUN_140c11f00(item); }

    uint32_t* count;
};

// The items of an inventory, laid out as the engine's dynamic array.
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
};

// An inventory: its items and the lock that guards them.  src: modding community (BGSInventoryList layout)
struct BGSInventoryList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    InventoryItemArray items;
    uint64_t unk70;
    BSReadWriteLock lock;
};

// The player, as far as this function needs it.
struct PlayerCharacter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    BGSInventoryList* inventoryList;
};

extern PlayerCharacter* DAT_145aa4388;

namespace PipboyInventoryUtils {

// Counts the items in the player's inventory that the counting functor accepts.
uint32_t GetPlayerUnderwearType()  // src: PC_PDB_2019 0x140c0abb0
{
    uint32_t count = 0;
    CountItems functor;
    functor.count = &count;
    BGSInventoryList* list = DAT_145aa4388->inventoryList;
    if (list) {
        BSAutoReadLock locker(&list->lock);
        struct Cursor { BGSInventoryItem* item; } cursor = { list->items.begin() };
        BGSInventoryItem* last = list->items.end();
        for (; cursor.item != last; ++cursor.item) {
            if (cursor.item->FUN_1401a6c20(0) && functor(*cursor.item) != 1) {
                break;
            }
        }
    }
    return count;
}

}  // namespace PipboyInventoryUtils
}   // namespace f4m_140c0abb0
