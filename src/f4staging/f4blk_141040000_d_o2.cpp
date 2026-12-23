// src/f4staging/f4blk_141040000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <stddef.h>

// @f4 0x14104d080
namespace f4m_14104d080 {
struct ScatterEntry_14104d080 {
    uint8_t payload[0x10];
    ScatterEntry_14104d080* next;
};

struct ScatterTable_14104d080;
extern ScatterEntry_14104d080* FUN_14104bc30(ScatterTable_14104d080* table, ScatterEntry_14104d080* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_14104d080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14104d080* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_14104d080* entries, uint32_t hash, const ScatterEntry_14104d080* entry);
};

bool ScatterTable_14104d080::InsertEntry(ScatterEntry_14104d080* entries, uint32_t hash, const ScatterEntry_14104d080* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_14104d080* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_14104d080), entry, sizeof(ScatterEntry_14104d080));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_14104d080* freeSlot = FUN_14104bc30(this, entries);
            uint32_t existingHash;
            FUN_141b10740(&existingHash, bucket, 0x10, 0);
            ScatterEntry_14104d080* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_14104d080), entry, sizeof(ScatterEntry_14104d080));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_14104d080), bucket, sizeof(ScatterEntry_14104d080));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_14104d080), entry, sizeof(ScatterEntry_14104d080));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_14104d080

// @f4 0x14104d1e0
namespace f4m_14104d1e0 {
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void FUN_141b10740(uint32_t* result, void* key, uint32_t size, void* extra);
extern void FUN_14104c630(Owner* owner);
extern bool FUN_141049040(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// The transform fills a local checksum; the discarded out-value is a byte.
bool FUN_14104d1e0(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    FUN_141b10740(&checksum, key, 16, 0);
    const uint32_t value = checksum;
    uint8_t result;
    bool done = FUN_141049040(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        FUN_14104c630(owner);
        done = FUN_141049040(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_14104d1e0

// @f4 0x14104d270
namespace f4m_14104d270 {
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void FUN_141b10740(uint32_t* result, void* key, uint32_t size, void* extra);
extern void FUN_14104c750(Owner* owner);
extern bool FUN_1410491b0(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// The transform fills a local checksum; the discarded out-value is a byte.
bool FUN_14104d270(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    FUN_141b10740(&checksum, key, 16, 0);
    const uint32_t value = checksum;
    uint8_t result;
    bool done = FUN_1410491b0(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        FUN_14104c750(owner);
        done = FUN_1410491b0(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace f4m_14104d270

// @f4 0x14104d310
namespace f4m_14104d310 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

unsigned char FUN_141049040(Object2*, void*, int, void*, void*, void*);
void FUN_14104c630(Object2*);
void FUN_141b10740(void*, void*, int, int);

void FUN_14104d310(Object* apArg1, void* apArg2, int apArg3)
{
    int tmp;
    char tmp2;
    Object2* sub = (Object2*)&apArg1->m8;
    FUN_141b10740(&tmp, apArg2, 0 + 0x10, 0);
    int value2 = tmp;
    if ((FUN_141049040(sub, sub->m20, tmp, apArg2, &apArg3, &tmp2)) == 0)
    {
        do
        {
            FUN_14104c630(sub);
        } while ((FUN_141049040(sub, sub->m20, value2, apArg2, &apArg3, &tmp2)) == 0);
    }
}
}   // namespace f4m_14104d310

// @f4 0x14104d3d0
namespace f4m_14104d3d0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatInventoryItem : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x14104d3d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatInventoryItem> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_14104d3d0

// @f4 0x14104d500
namespace f4m_14104d500 {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class CombatInventoryItem : public NiRefObject {
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the item and its cached rating (unset = lowest float).
class CombatEquippedItem {
public:
    CombatEquippedItem() : fRating(-3.402823466e+38f) {}

    NiPointer<CombatInventoryItem> spItem;
    float fRating;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x14104d500
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = FUN_141b10ff0(this, aiNewSize, sizeof(T));
        } else {
            bResult = FUN_141b11070(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace f4m_14104d500

// @f4 0x14104d810
namespace f4m_14104d810 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14104d810(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14104d810

// @f4 0x14104d860
namespace f4m_14104d860 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14104d860 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14104d860 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14104d860* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14104d860* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14104d860(void* context, Entry14104d860** item)
{
    EntryManager14104d860* manager = DAT_1458cd0a0;
    Entry14104d860* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14104d860

// @f4 0x14104d8b0
namespace f4m_14104d8b0 {
struct FUN_14104d8b0_Object;
uint32_t FUN_140564240(FUN_14104d8b0_Object* object);

// Reasoned: FUN_140564240 of the held object, or 0.
struct FUN_14104d8b0_Ref
{
    FUN_14104d8b0_Object* object;
    uint32_t FUN_14104d8b0() const;
};

uint32_t FUN_14104d8b0_Ref::FUN_14104d8b0() const
{
    return object ? FUN_140564240(object) : 0;
}
}   // namespace f4m_14104d8b0

// @f4 0x14104d8d0
namespace f4m_14104d8d0 {
struct FUN_14104d8d0_Object;
uint32_t FUN_1405642f0(FUN_14104d8d0_Object* object, FUN_14104d8d0_Object* other);

// Reasoned: FUN_1405642f0 of the held object and another, unless they are the same (or there is none).
struct FUN_14104d8d0_Ref
{
    FUN_14104d8d0_Object* object;
    uint32_t FUN_14104d8d0(FUN_14104d8d0_Object* other) const;
};

uint32_t FUN_14104d8d0_Ref::FUN_14104d8d0(FUN_14104d8d0_Object* other) const
{
    FUN_14104d8d0_Object* o = object;
    if (o && o != other)
        return FUN_1405642f0(o, other);
    return 0;
}
}   // namespace f4m_14104d8d0

// @f4 0x14104d8f0
namespace f4m_14104d8f0 {
// Writes an item's used and required slot counts into the save buffer.
// 0x14104d8f0  CombatInventoryItemSlot::SaveGame  // src: PDB 1.10.155

struct BGSEquipSlot;  // src: PDB 1.10.155

struct BGSSaveLoadBuffer
{
  char* pBuffer;
};

struct BGSSaveGameBuffer
{
  void* __vftable;
  BGSSaveLoadBuffer Buffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

struct BGSSaveFormBuffer : BGSSaveGameBuffer
{
};

struct CombatInventoryItemSlot
{
  struct Slots
  {
    unsigned short usUsedSlots;
    unsigned short usRequiredSlots;
  };

  const BGSEquipSlot* pEquipSlot;
  Slots Slot;

  void __fastcall SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

void __fastcall FUN_140d09aa0(BGSSaveGameBuffer* apBuffer, const BGSEquipSlot* apEquipSlot, unsigned int uiFormID);
void __fastcall FUN_140d0a110(BGSSaveGameBuffer* apBuffer, unsigned int uiSize);

void __fastcall CombatInventoryItemSlot::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
  FUN_140d09aa0(apSaveGameBuffer, pEquipSlot, 0);

  unsigned short usUsedSlots = Slot.usUsedSlots;
  unsigned int uiUsedSlotsEnd = apSaveGameBuffer->iBufferPosition + 2;
  if (uiUsedSlotsEnd > apSaveGameBuffer->iBufferSize)
    FUN_140d0a110(apSaveGameBuffer, uiUsedSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usUsedSlots;
  apSaveGameBuffer->iBufferPosition = uiUsedSlotsEnd;

  unsigned short usRequiredSlots = Slot.usRequiredSlots;
  unsigned int uiRequiredSlotsEnd = uiUsedSlotsEnd + 2;
  if (uiRequiredSlotsEnd > apSaveGameBuffer->iBufferSize)
    FUN_140d0a110(apSaveGameBuffer, uiRequiredSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usRequiredSlots;
  apSaveGameBuffer->iBufferPosition = uiRequiredSlotsEnd;
}
}   // namespace f4m_14104d8f0

// @f4 0x14104d980
namespace f4m_14104d980 {
class BGSEquipSlot : public TESForm
{
};

class BGSLoadFormBuffer;

void FUN_140d06bc0(BGSLoadFormBuffer* buffer, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);
void FUN_140d06e20(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);


struct EquipSlotData
{
    BGSEquipSlot* slot;  // 00
    uint16_t unk08;      // 08
    uint16_t unk0A;      // 0A

    void FUN_14104d980(BGSLoadFormBuffer* buffer);
};

// Reads the equip slot form id and the two 16-bit values from the save buffer.
void EquipSlotData::FUN_14104d980(BGSLoadFormBuffer* buffer)
{
    {
        uint32_t formID = 0;
        FUN_140d06bc0(buffer, &formID);
        slot = dynamic_cast<BGSEquipSlot*>(FUN_140152c90(formID));
    }
    FUN_140d06e20(buffer, &unk08, 2, 2);
    FUN_140d06e20(buffer, &unk0A, 2, 2);
}
}   // namespace f4m_14104d980

// @f4 0x14104da80
namespace f4m_14104da80 {
extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d5c048[];
extern uint32_t DAT_145c08e70;
void FUN_1402f7b50(uint64_t, uint64_t, uint64_t);
void FUN_1402f7c20(uint64_t, uint64_t);

uint64_t * FUN_14104da80(uint64_t *argument1,int64_t argument2)

{
  *argument1 = (uint64_t)DAT_142c4cc38;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&DAT_145c08e70));
  *argument1 = (uint64_t)DAT_142d5c048;
  FUN_1402f7b50((uint64_t)(argument1 + 2),(uint64_t)(0),(uint64_t)(0));
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  FUN_1402f7c20((uint64_t)(argument1 + 2),(uint64_t)(argument2 + 0x10));
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument2 + 0x20);
  argument1[5] = *(uint64_t *)(argument2 + 0x28);
  argument1[6] = *(uint64_t *)(argument2 + 0x30);
  return argument1;
}
}   // namespace f4m_14104da80

// @f4 0x14104db20
namespace f4m_14104db20 {
class DispatchInterface14104db20_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14104db20_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface14104db20_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14104db20_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint32_t FUN_14104db20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14104db20_1b*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xfffffff0u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | static_cast<uint32_t>(callResult1));
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14104db20_2e*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xffffff0fu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult2) << 4));
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface14104db20_49*>(arg1)->Invoke(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xfffff0ffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult3) << 8));
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface14104db20_67*>(arg1)->Invoke(1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xffff0fffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult4) << 12));
    return (static_cast<uint32_t>(callResult4) << 12);
}
}   // namespace f4m_14104db20

// @f4 0x14104dbb0
namespace f4m_14104dbb0 {
float FUN_14104dbb0()
{
    return 0.0f;
}
}   // namespace f4m_14104dbb0

// @f4 0x14104dbc0
namespace f4m_14104dbc0 {
float FUN_14104dbc0()
{
    return 0.0f;
}
}   // namespace f4m_14104dbc0

// @f4 0x14104dbd0
namespace f4m_14104dbd0 {
float FUN_14104dbd0()
{
    return 0.0f;
}
}   // namespace f4m_14104dbd0

// @f4 0x14104dbe0
namespace f4m_14104dbe0 {
extern "C" float DAT_142c48d68;

// src: reasoned — getter for a global float
float FUN_14104dbe0()
{
    return DAT_142c48d68;
}
}   // namespace f4m_14104dbe0

// @f4 0x14104dbf0
namespace f4m_14104dbf0 {
extern "C" {
    extern void* DAT_1437b8a90[];
}

float FUN_14104dbf0(void* rcx) {
    struct Input {
        uint8_t unk00[0x24];
        uint32_t val24;
    };
    struct Target {
        uint64_t unk00;
        float val;
    };

    Input* input = (Input*)rcx;
    int32_t val = (int32_t)input->val24;
    void* ptr = DAT_1437b8a90[(val >> 4) & 0xF];
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace f4m_14104dbf0

// @f4 0x14104dc20
namespace f4m_14104dc20 {
class CombatInventoryItem;

bool FUN_14104dc20(const CombatInventoryItem*)
{
    return false;
}
}   // namespace f4m_14104dc20

// @f4 0x14104dc30
namespace f4m_14104dc30 {
uint8_t FUN_14089e260(void*);

bool FUN_14104dc30(void*, void* object)
{
    return FUN_14089e260(object) == 0;
}
}   // namespace f4m_14104dc30

// @f4 0x14104dc50
namespace f4m_14104dc50 {
class CombatInventoryItem;

bool FUN_14104dc50(const CombatInventoryItem*)
{
    return false;
}
}   // namespace f4m_14104dc50

// @f4 0x14104dc60
namespace f4m_14104dc60 {
class CombatInventoryItem;

// src: RTTI (slot 14 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14104dc60(CombatInventoryItem* object)
{
}
}   // namespace f4m_14104dc60

// @f4 0x14104dc70
namespace f4m_14104dc70 {
class CombatInventoryItem;

// src: RTTI (slot 15 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_14104dc70(CombatInventoryItem* object)
{
}
}   // namespace f4m_14104dc70

// @f4 0x14104dc80
namespace f4m_14104dc80 {
// FUN_14104dc80: whether the pointer at +0x10 is set.
// src: reasoned (name unknown)
struct Object_14104dc80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10

    bool FUN_14104dc80();
};

bool Object_14104dc80::FUN_14104dc80()
{
    return value != 0;
}
}   // namespace f4m_14104dc80

// @f4 0x14104dc90
namespace f4m_14104dc90 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct InventoryItemSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(InventoryItemSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void InventoryItemWrite(InventoryItemSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void FUN_1402f80c0(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x10
void FUN_14104d8f0(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x28
void FUN_1408ab100(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x24

// src: RTTI (.?AVCombatInventoryItem@@, a CombatObject); fields from this function
struct CombatInventoryItemSaveView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[8];     // 28
};

void FUN_14108be40(CombatInventoryItemSaveView* item, InventoryItemSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatInventoryItem's vtable); the function's name is not known. Saves the base object, the
// member at +0x10, the float at +0x20, then the members at +0x28 and +0x24.
void FUN_14104dc90(CombatInventoryItemSaveView* item, InventoryItemSaveBuffer* buffer)
{
    FUN_14108be40(item, buffer);
    FUN_1402f80c0(item->unk10, buffer);
    InventoryItemWrite(buffer, item->unk20);
    FUN_14104d8f0(item->unk28, buffer);
    FUN_1408ab100(&item->unk24, buffer);
}
}   // namespace f4m_14104dc90

// @f4 0x14104dd20
namespace f4m_14104dd20 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void FUN_14108b4b0();
void FUN_1402f8100(void*, unsigned __int64);
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);
void FUN_14104d980(void*, unsigned __int64);
void FUN_1408ab020(void*, unsigned __int64);

void FUN_14104dd20(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108b4b0();
	FUN_1402f8100(&apThis->k10, auiArg1);
	FUN_140d06e20(auiArg1, &apThis->k20, 4, 4);
	FUN_14104d980(&apThis->k28, auiArg1);
	FUN_1408ab020(&apThis->k24, auiArg1);
}
}   // namespace f4m_14104dd20

// @f4 0x14104dd80
namespace f4m_14104dd80 {
// Describes the item into a buffer: the item form's editor ID.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESObjectREFR;
class TESBoundObject;
class TESWaterForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class NiAVObject;
class Actor;
struct FORM;
struct FORM_GROUP;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;
template <class CharT> class BSStringT;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: CommonLibF4 FormComponents.h
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent();                                        // 02
    virtual void ClearDataComponent();                                             // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase); the item form is named by its offset
class CombatInventoryItem : public NiRefObject
{
public:
    void FUN_14104dd80(char* buffer, uint32_t length) const;

    TESForm* unknown010;   // 010
};

void CombatInventoryItem::FUN_14104dd80(char* buffer, uint32_t length) const
{
    strcpy_s(buffer, length, unknown010->GetFormEditorID());
}
}   // namespace f4m_14104dd80

// @f4 0x14104ddc0
namespace f4m_14104ddc0 {
class CombatInventoryItem;

int FUN_14104ddc0(const CombatInventoryItem*)
{
    return 0;
}
}   // namespace f4m_14104ddc0

// @f4 0x14104ddd0
namespace f4m_14104ddd0 {
struct Object;

struct Object
{
	char pad00[0x24];
	unsigned int u24;
};



unsigned int FUN_14104ddd0(Object* apThis)
{

	return ((int)apThis->u24 >> 4) & 0xf;
}
}   // namespace f4m_14104ddd0

// @f4 0x14104dde0
namespace f4m_14104dde0 {
// Whether a composite item is valid: both of its items are set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
public:
    void* unknown010;   // 010
};

// src: RTTI (CombatInventoryItemComposite)
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    bool FUN_14104dde0() const;

    unsigned char unknown018[0x20];
    void* unknown038;   // 038
};

bool CombatInventoryItemComposite::FUN_14104dde0() const
{
    return unknown010 && unknown038;
}
}   // namespace f4m_14104dde0

// @f4 0x14104de00
namespace f4m_14104de00 {
// src: RTTI
class CombatInventoryItemComposite
{
public:
    void FUN_14104de00(void* target);
    void FUN_14104dc90(void* target);

    uint8_t unk00[0x38];
    void*   item; // 0x38
};

void FUN_140d09aa0(void* target, void* item, int flags);

// Virtual slot 3: updates the composite, then hands its item to the target.
void CombatInventoryItemComposite::FUN_14104de00(void* target)
{
    FUN_14104dc90(target);
    FUN_140d09aa0(target, item, 0);
}
}   // namespace f4m_14104de00

// @f4 0x14104de40
namespace f4m_14104de40 {
class CompositeLoadBuffer;
void FUN_140d06e20(CompositeLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void FUN_1402f8100(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x10
void FUN_14104d980(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x28
void FUN_1408ab020(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x24
void FUN_140d06bc0(CompositeLoadBuffer* buffer, uint32_t* formID);                              // reads a form ID
void* FUN_140152c90(uint32_t formID);                                                            // TESForm::GetFormByID

// src: RTTI (.?AVCombatInventoryItemComposite@@, a CombatInventoryItem); fields from this function
struct CombatInventoryItemCompositeLoadView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[0x10];  // 28
    void* unk38;          // 38 (a form)
};

void FUN_14108b4b0(CombatInventoryItemCompositeLoadView* item, CompositeLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemComposite's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the form at +0x38 (read as an ID).
void FUN_14104de40(CombatInventoryItemCompositeLoadView* item, CompositeLoadBuffer* buffer)
{
    FUN_14108b4b0(item, buffer);
    FUN_1402f8100(item->unk10, buffer);
    FUN_140d06e20(buffer, &item->unk20, 4, 4);
    FUN_14104d980(item->unk28, buffer);
    FUN_1408ab020(&item->unk24, buffer);
    uint32_t formID = 0;
    FUN_140d06bc0(buffer, &formID);
    item->unk38 = FUN_140152c90(formID);
}
}   // namespace f4m_14104de40

// @f4 0x14104ded0
namespace f4m_14104ded0 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" const char DAT_142d20044[];
extern "C" void* DAT_142c17fe0;

struct Cls_14104ded0 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" int FUN_14104ded0(Cls_14104ded0* self, char* buffer, uint32_t size, int a4)
{
    void* r9 = self->unk38;
    if (r9 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(r9);
        void* rbx = self->unk10;
        const char* s1 = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(r9);
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        const char* s2 = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(rbx);
        return FUN_1400431d0(buffer, size, DAT_142d20044, s2, s1);
    }
    void* rcx = self->unk10;
    void** vtbl = *reinterpret_cast<void***>(rcx);
    const char* s = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(rcx);
    return reinterpret_cast<int(*)(char*, size_t, const char*)>(DAT_142c17fe0)(buffer, size, s);
}
}   // namespace f4m_14104ded0

// @f4 0x14104df70
namespace f4m_14104df70 {
extern volatile long DAT_145c08e70;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

struct Member_FUN_1402f7bf0
{
    Member_FUN_1402f7bf0(void* a) throw();
    char pad[0x10];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem(void* a) throw() : member(a) {}
    virtual ~CombatInventoryItem() throw();

    Member_FUN_1402f7bf0 member;    // 0x10
};

struct Count_14104df70
{
    Count_14104df70() : value(0) {}
    uint32_t value;
};

struct MeleeData_14104df70
{
    MeleeData_14104df70(float f1, float f2) throw() : v20(f1), v28(0), v30(0), v38(f2) {}

    float v20;
    Count_14104df70 v24;
    void* v28;
    uint32_t v30;
    uint32_t pad34;
    float v38;
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem, public MeleeData_14104df70
{
public:
    CombatInventoryItemMelee(void* a, float f1, float f2) throw();
    virtual ~CombatInventoryItemMelee() throw();
};

CombatInventoryItemMelee::CombatInventoryItemMelee(void* a, float f1, float f2) throw()
    : CombatInventoryItem(a), MeleeData_14104df70(f1, f2)
{
}
}   // namespace f4m_14104df70
