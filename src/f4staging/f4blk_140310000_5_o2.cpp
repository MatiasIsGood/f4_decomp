// src/f4staging/f4blk_140310000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1403150f0
namespace f4m_1403150f0 {
// src: RTTI
class TESFurniture {
public:
    bool CanSitOn();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x40000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::CanSitOn()
{
    return (flags & 0x40000000) > 0;
}
}   // namespace f4m_1403150f0

// @f4 0x140315110
namespace f4m_140315110 {
// src: RTTI
class TESFurniture {
public:
    bool CanSleepOn();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x80000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::CanSleepOn()
{
    return (flags & 0x80000000) > 0;
}
}   // namespace f4m_140315110

// @f4 0x140315130
namespace f4m_140315130 {
// src: RTTI
class TESFurniture {
public:
    bool QMustExitToTalk();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x8000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::QMustExitToTalk()
{
    return (flags & 0x8000000) > 0;
}
}   // namespace f4m_140315130

// @f4 0x140315150
namespace f4m_140315150 {
// src: RTTI
class TESFurniture {
public:
    bool IsSpecial();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x20000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::IsSpecial()
{
    return (flags & 0x20000000) > 0;
}
}   // namespace f4m_140315150

// @f4 0x140315170
namespace f4m_140315170 {
struct Object140315170 {
    uint8_t unk000[0x17c];
    uint32_t mask;
};

// True when bit 'index' (0..21) of the mask is set.
bool FUN_140315170(Object140315170* object, uint32_t index)
{
    bool result = false;
    if (index < 22) {
        if (object->mask & (1 << index))
            result = true;
    }
    return result;
}
}   // namespace f4m_140315170

// @f4 0x1403151a0
namespace f4m_1403151a0 {
// src: reasoned — updates one of the object's 22 category bits.
void SetObjectCategoryBit(void *object, uint32_t category, bool enabled) {
  if (category < 22) {
    uint32_t mask = 1u << category;
    uint32_t *flags =
        reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(object) + 0x17C);
    if (enabled)
      *flags |= mask;
    else
      *flags &= ~mask;
  }
}
}   // namespace f4m_1403151a0

// @f4 0x1403151d0
namespace f4m_1403151d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask10000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x10000000;
    } else {
        fields[95] &= ~0x10000000;
    }
}
}   // namespace f4m_1403151d0

// @f4 0x1403151f0
namespace f4m_1403151f0 {
class BGSKeyword;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};

class RefBase
{
public:
    virtual ~RefBase();
    char pad8[0x48];
};

class TESObjectREFR : public RefBase, public IKeywordFormBase
{
};

class FurnitureBase
{
public:
    virtual ~FurnitureBase();
    char pad8[0xd0];
};

class BGSKeywordForm : public IKeywordFormBase
{
public:
    char pad8[0xa0 - 8];
};

extern BGSKeyword* DAT_1458e3678;

class TESFurniture : public FurnitureBase, public BGSKeywordForm
{
public:
    bool IsWorkbench(TESObjectREFR* apRef) const;

    bool bWorkbench;
};

// src: PC_PDB_2019 0x1403151f0
bool TESFurniture::IsWorkbench(TESObjectREFR* apRef) const
{
    return bWorkbench && ((apRef && !static_cast<const IKeywordFormBase*>(apRef)->HasKeyword(DAT_1458e3678, 0))
        || !static_cast<const IKeywordFormBase*>(this)->HasKeyword(DAT_1458e3678, 0));
}
}   // namespace f4m_1403151f0

// @f4 0x140315260
namespace f4m_140315260 {
// src: RTTI (class key)
class TESObjectCONT;

// src: RTTI (class key)
class TESFurniture;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the furniture to its container hash table.  src: reasoned (key, value, next: 24 bytes)
struct FurnitureContainerEntry {
    const TESFurniture* key;
    TESObjectCONT* value;
    FurnitureContainerEntry* next;
};

// A hash table from furniture to its container.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct FurnitureContainerMap {
    FurnitureContainerEntry* Find(const TESFurniture* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        FurnitureContainerEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FurnitureContainerEntry* sentinel;
    uint64_t pad20;
    FurnitureContainerEntry* entries;
};

// The furniture to its container table.  src: reasoned (read by the getter below)
extern FurnitureContainerMap DAT_1436e33b8;

// src: RTTI
class TESFurniture {
public:
    TESObjectCONT* GetContainer() const;
};

// The container of this furniture, or none.  src: modding community (Buffout 4 PDB)
TESObjectCONT* TESFurniture::GetContainer() const
{
    TESObjectCONT* result = 0;
    FurnitureContainerEntry* entry = DAT_1436e33b8.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140315260

// @f4 0x1403152e0
namespace f4m_1403152e0 {
extern void *FUN_14006b2a0();
// src: reasoned — dispatches the embedded interface to a registry-selected
// observer.
bool DispatchToRegistryObserver(void *object) {
  void *registry = FUN_14006b2a0();
  void *observer =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(registry) + 0x710);
  void *component = static_cast<uint8_t *>(object) + 0x50;
  typedef bool (*Dispatch)(void *, void *, uint32_t);
  Dispatch *methods = *static_cast<Dispatch **>(component);
  return methods[1](component, observer, 0);
}
}   // namespace f4m_1403152e0

// @f4 0x140315310
namespace f4m_140315310 {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* DAT_1458e3640;

bool FUN_140315310(Object* object)
{
    GlobalData* value = DAT_1458e3640;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace f4m_140315310

// @f4 0x140315340
namespace f4m_140315340 {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* DAT_1458e35d0;

bool FUN_140315340(Object* object)
{
    GlobalData* value = DAT_1458e35d0;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace f4m_140315340

// @f4 0x140315370
namespace f4m_140315370 {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* DAT_1458e3608;

bool FUN_140315370(Object* object)
{
    GlobalData* value = DAT_1458e3608;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace f4m_140315370

// @f4 0x1403153a0
namespace f4m_1403153a0 {
extern void* DAT_1458e3678;

void* FUN_1403153a0()
{
    return DAT_1458e3678;
}
}   // namespace f4m_1403153a0

// @f4 0x1403153b0
namespace f4m_1403153b0 {
struct TargetStruct
{
    uint8_t unk00[0x188];
    uintptr_t arrayBase;
    uint8_t unk190[0x8];
    uint32_t size;
};

extern "C" uintptr_t FUN_1403153b0(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        return self->arrayBase + ((uintptr_t)index << 5);
    }

    return 0;
}
}   // namespace f4m_1403153b0

// @f4 0x1403153d0
namespace f4m_1403153d0 {
// Does nothing (an empty override or callback).
void FUN_1403153d0()
{
}
}   // namespace f4m_1403153d0

// @f4 0x1403153e0
namespace f4m_1403153e0 {
void FUN_140325540();

void FUN_1403153e0(void)
{
    FUN_140325540();
    return;
}
}   // namespace f4m_1403153e0

// @f4 0x1403153f0
namespace f4m_1403153f0 {
// A 32-byte entry whose third word is a pointer.
struct Entry1403153f0 {
    void* unk00;
    void* unk08;
    void* value;
    void* unk18;
};

struct Owner1403153f0 {
    uint8_t unk000[0x188];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

// The value of the entry at the index, or nothing past the end.
void* FUN_1403153f0(Owner1403153f0* owner, uint32_t index)
{
    if (index < owner->entryCount.size)
        return static_cast<Entry1403153f0*>(owner->entries.data)[index].value;
    return nullptr;
}
}   // namespace f4m_1403153f0

// @f4 0x140315420
namespace f4m_140315420 {
struct FUN_140315420_Entry
{
    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint64_t unk18;
};

// Reasoned: sets the object of entry i (32-byte entries at 0x188).
struct FUN_140315420_Table
{
    void FUN_140315420(uint32_t index, void* object);

    uint8_t              unk000[0x188];
    FUN_140315420_Entry* entries; // 0x188
};

void FUN_140315420_Table::FUN_140315420(uint32_t index, void* object)
{
    entries[index].object = object;
}
}   // namespace f4m_140315420

// @f4 0x140315440
namespace f4m_140315440 {
uint32_t FUN_140315440(int64_t argument1,int argument2)



{

  bool value1;

  uint32_t value2;

  int64_t value3;

  uint32_t value4;

  

  value4 = 0;

  value1 = false;

  value2 = 0;

  if (*(uint32_t *)(argument1 + 0x158) != 0) {

    value3 = 0;

    do {

      if (value1) {

        return value4;

      }

      if (*(int *)(*(int64_t *)(argument1 + 0x148) + value3) == argument2) {

        value4 = *(uint32_t *)(*(int64_t *)(argument1 + 0x148) + 4 + value3);

        value1 = true;

      }

      value2 = value2 + 1;

      value3 = value3 + 8;

    } while (value2 < *(uint32_t *)(argument1 + 0x158));

  }

  return value4;

}
}   // namespace f4m_140315440

// @f4 0x1403154a0
namespace f4m_1403154a0 {
// One furniture entry point and the flags set on it.  src: reasoned name
struct FurnitureEntryPointData {
    uint32_t entryPoint;
    uint32_t flags;
};

// The entry points of a furniture form.  src: reasoned name
struct FurnitureEntryPointArray {
    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            if (allocator.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(FurnitureEntryPointData));
            --base.size;
        }
    }

    uint32_t Add(const FurnitureEntryPointData& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(FurnitureEntryPointData));
        if (index != 0xFFFFFFFF) {
            new (static_cast<FurnitureEntryPointData*>(allocator.data) + index) FurnitureEntryPointData(item);
        }
        return index;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (class key)
class TESFurniture {
public:
    void SetEntryPointFlags(uint32_t entryPoint, uint32_t flags);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    FurnitureEntryPointArray entryPoints;  // src: reasoned name
};

// src: PC_PDB_2019 0x1403154a0
void TESFurniture::SetEntryPointFlags(uint32_t entryPoint, uint32_t flags)
{
    bool found = false;
    for (uint32_t i = 0; i < entryPoints.base.size && !found; ++i) {
        FurnitureEntryPointData& entry = static_cast<FurnitureEntryPointData*>(entryPoints.allocator.data)[i];
        if (entry.entryPoint == entryPoint) {
            found = true;
            if (!flags) {
                entryPoints.RemoveAt(i);
            } else {
                entry.flags = flags;
            }
        }
    }
    if (!found && flags) {
        FurnitureEntryPointData item = { entryPoint, flags };
        entryPoints.Add(item);
    }
}
}   // namespace f4m_1403154a0

// @f4 0x1403155d0
namespace f4m_1403155d0 {
// src: RTTI for BGSTerminal, reasoned forwarding to its optional linked
// terminal.
bool ForwardLinkedTerminalOperation(const void *terminal, void *reference,
                                    void *text) {
  void *linked = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(terminal) + 0x138);
  if (linked) {
    typedef bool (*Operation)(void *, void *, void *, bool, uint32_t);
    Operation *methods = *static_cast<Operation **>(linked);
    methods[64](linked, reference, text, false, true);
  }
  return true;
}
}   // namespace f4m_1403155d0
