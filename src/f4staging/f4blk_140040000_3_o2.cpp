// src/f4staging/f4blk_140040000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdarg.h>
#include <stdio.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140043030
namespace f4m_140043030 {
struct BGSMod_Container;  // BGSMod::Container
class ScrapHeap;

// BSTArray<BGSMod::Container*, BSScrapArrayAllocator>
struct BGSMod_ContainerPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_ContainerPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Container*));
}
}   // namespace f4m_140043030

// @f4 0x140043070
namespace f4m_140043070 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSMod_Attachment_ModPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSMod_Attachment_Mod*));
}
}   // namespace f4m_140043070

// @f4 0x1400430b0
namespace f4m_1400430b0 {
struct Anonymous_namespace_ModDamageData;  // `anonymous_namespace'::ModDamageData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ModDamageData, BSScrapArrayAllocator>
struct Anonymous_namespace_ModDamageDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ModDamageDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(`anonymous_namespace'::ModDamageData) */);
}
}   // namespace f4m_1400430b0

// @f4 0x140043110
namespace f4m_140043110 {
extern "C" {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* lockState);
void* FUN_141b0efd0(void* allocator, uint64_t size, uint32_t flags, bool aligned);
}

uint64_t FUN_140043110(void* allocator, uint64_t size, void** out)
{
    uint64_t maxSize = (uint64_t)-1;
    uint64_t clampedSize = size;
    void** destination = out;

    if (size > maxSize)
        clampedSize = maxSize;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* block = FUN_141b0efd0(&DAT_1438cc980, clampedSize, 0, false);
    *destination = block;

    return block ? clampedSize : 0;
}
}   // namespace f4m_140043110

// @f4 0x140043180
namespace f4m_140043180 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140043180(uint32_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_140043180

// @f4 0x1400431d0
namespace f4m_1400431d0 {
// src: forwards formatting arguments to the imported vsprintf_s and returns its result.
int FormatTextBuffer(char* output, size_t capacity, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int length = vsprintf_s(output, capacity, format, args);
    va_end(args);
    return length;
}
}   // namespace f4m_1400431d0

// @f4 0x140043210
namespace f4m_140043210 {
extern "C" void FUN_141b114b0(void* p);

void FUN_140043210(void* self, bool flag)
{
    if (*(void**)((char*)self + 8)) {
        if (flag) FUN_141b114b0(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}
}   // namespace f4m_140043210

// @f4 0x140043240
namespace f4m_140043240 {
extern "C" void FUN_141b114b0(void* p);

void FUN_140043240(void* self, bool flag)
{
    if (*(void**)((char*)self + 8)) {
        if (flag) FUN_141b114b0(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}
}   // namespace f4m_140043240

// @f4 0x140043270
namespace f4m_140043270 {
// A container that owns a contiguous block: begin pointer, end pointer, capacity, an unused word and a cached count.
// src: reasoned name
struct ArrayContainer {
    void* begin;        // 0x00
    void* end;          // 0x08
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
    uint32_t count;     // 0x18
};

// Frees the backing block held by the container and clears its bookkeeping fields.
void FUN_141b114b0(ArrayContainer* container, bool release);

// Clears the cached count and, when asked, releases the backing storage first.
// src: reasoned name
void FUN_140043270(ArrayContainer* container, bool release) {
    if (container->end != nullptr) {
        if (release) {
            FUN_141b114b0(container, release);
        }
        container->count = 0;
    }
}
}   // namespace f4m_140043270

// @f4 0x1400432a0
namespace f4m_1400432a0 {
extern "C" void FUN_141b114b0(void* p);

void FUN_1400432a0(void* self, bool flag)
{
    if (*(void**)((char*)self + 8)) {
        if (flag) FUN_141b114b0(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}
}   // namespace f4m_1400432a0

// @f4 0x1400432d0
namespace f4m_1400432d0 {
extern "C" void FUN_141b114b0(void* p);

void FUN_1400432d0(void* self, bool flag)
{
    if (*(void**)((char*)self + 8)) {
        if (flag) FUN_141b114b0(self);
        *(uint32_t*)((char*)self + 0x18) = 0;
    }
}
}   // namespace f4m_1400432d0

// @f4 0x140043380
namespace f4m_140043380 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(void* once, void* state);

// Releases the block held in the slot and clears it.  src: reasoned name
void FUN_140043380(void* aUnused, void** aSlot)
{
    void* block = *aSlot;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
    *aSlot = NULL;
}
}   // namespace f4m_140043380

// @f4 0x140043460
namespace f4m_140043460 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initializationState);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: null check and the unaligned MemoryManager deallocation path.
void FreeOptionalHeapAllocation(void* allocation)
{
    if (allocation) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
    }
}
}   // namespace f4m_140043460

// @f4 0x1400434b0
namespace f4m_1400434b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct ExtraDataBuffer
{
    void* data;
    uint32_t size;

    void FUN_1400434b0();
};

void ExtraDataBuffer::FUN_1400434b0()
{
    if (data)
        FreeMemory(data);
    data = 0;
    size = 0;
}
}   // namespace f4m_1400434b0

// @f4 0x140043550
namespace f4m_140043550 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* chainEnd;

    HashEntry* FUN_140043550(HashEntry* entries, uint32_t hash, const uint64_t& key);
};

HashEntry* HashTable::FUN_140043550(HashEntry* entries, uint32_t hash, const uint64_t& key)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = entries + (hash & (capacity - 1));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}
}   // namespace f4m_140043550

// @f4 0x1400435d0
namespace f4m_1400435d0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1400435d0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1400435d0* next;
};

struct HashMap_1400435d0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1400435d0* sentinel;
    uint64_t unk18;
    HashEntry_1400435d0* entries;
};

bool FUN_1400435d0(HashMap_1400435d0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1400435d0* found = nullptr;
    if (map->entries) {
        HashEntry_1400435d0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1400435d0

// @f4 0x140043770
namespace f4m_140043770 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140043770(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140043770

// @f4 0x140043780
namespace f4m_140043780 {
// BSTScatterTableEntry<BGSKeyword*, BGSAttachParentArray*>: one slot of the hash table.
struct BGSKeywordBGSAttachParentArrayEntry {
    void* key;
    void* value;
    BGSKeywordBGSAttachParentArrayEntry* next;
};

// BSTScatterTableKernel for keys BGSKeyword* and values BGSAttachParentArray*: the counts of a hash table.
struct BGSKeywordBGSAttachParentArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSKeywordBGSAttachParentArrayEntry* FUN_140043780(BGSKeywordBGSAttachParentArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordBGSAttachParentArrayEntry* BGSKeywordBGSAttachParentArrayEntryKernel::FUN_140043780(BGSKeywordBGSAttachParentArrayEntry* entries)
{
    BGSKeywordBGSAttachParentArrayEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140043780

// @f4 0x140043820
namespace f4m_140043820 {
struct S {
    uint8_t unk00[0x2c];
    uint32_t field2c;
    uint8_t unk30[0xd];
    uint8_t flag3d;
};

uint32_t FUN_140043820(S* self)
{
    if (self->flag3d != 0)
        return 1;
    return self->field2c;
}
}   // namespace f4m_140043820

// @f4 0x140043830
namespace f4m_140043830 {
// Object with a byte-sized flag at +0x115.
struct Owner140043830 {
    uint8_t unk000[0x115];
    bool flag115;

    bool FUN_140043830();
};

// Returns the flag stored at +0x115.
bool Owner140043830::FUN_140043830()
{
    return flag115;
}
}   // namespace f4m_140043830

// @f4 0x140043840
namespace f4m_140043840 {
// Returns the pointer held at the start of the object.
void* FUN_140043840(void** object)
{
    return *object;
}
}   // namespace f4m_140043840

// @f4 0x140043850
namespace f4m_140043850 {
struct Obj {
    char m_pad_0x0[0x418];
    void* m_value;
};

void* FUN_140043850(Obj* self) { return self->m_value; }
}   // namespace f4m_140043850

// @f4 0x140043860
namespace f4m_140043860 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int FUN_140043860(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_140043860

// @f4 0x140043870
namespace f4m_140043870 {
struct UnkObject {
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
    uint8_t unk70;
};

void* FUN_140043870(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_140043870

// @f4 0x140043880
namespace f4m_140043880 {
struct Obj {
    char m_pad_0x0[0xf0];
    void* m_value;
};

bool FUN_140043880(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140043880

// @f4 0x140043890
namespace f4m_140043890 {
void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);

uint32_t FUN_140043890(void* object, void* const& key)
{
    uint32_t hash;
    FUN_141b10830(hash, key, 0);
    return hash;
}
}   // namespace f4m_140043890

// @f4 0x140043900
namespace f4m_140043900 {
extern "C" void FUN_141b10d50(void* base, void* functor, uint32_t cap, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct Functor { void* vtbl; void* alloc; };

void FUN_140043900(void* self, uint32_t cap)
{
    Functor f;
    f.vtbl = &DAT_142c49db8;
    f.alloc = self;
    FUN_141b10d50((char*)self + 0x18, &f, cap, 8);
}
}   // namespace f4m_140043900

// @f4 0x140043940
namespace f4m_140043940 {
extern "C" void FUN_141b10d50(void* base, void* functor, uint32_t cap, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct Functor { void* vtbl; void* alloc; };

void FUN_140043940(void* self, uint32_t cap)
{
    Functor f;
    f.vtbl = &DAT_142c49db8;
    f.alloc = self;
    FUN_141b10d50((char*)self + 0x18, &f, cap, 8);
}
}   // namespace f4m_140043940

// @f4 0x1400439d0
namespace f4m_1400439d0 {
struct Record_1400439d0
{
    unsigned char unknown[0x2d0];
    unsigned value;
};

unsigned FUN_1400439d0(const Record_1400439d0* self)
{
    return (self->value >> 0x1a) & 1;
}
}   // namespace f4m_1400439d0

// @f4 0x140043a30
namespace f4m_140043a30 {
void FUN_140043a30()
{
}
}   // namespace f4m_140043a30

// @f4 0x140043a40
namespace f4m_140043a40 {
struct BSDataBufferHeapAllocator {
    uint8_t* pBuffer;
    uint32_t uiSize;
};

template <unsigned int SectionCount, class Allocator>
class BSTDataBuffer : public Allocator {
public:
    struct EntryHeader {
        uint32_t uiSize : 24;
        uint32_t uiType : 8;
    };

    const EntryHeader* GetHeaders() const {
        return this->pBuffer ? reinterpret_cast<const EntryHeader*>(this->pBuffer + this->uiSize) : nullptr;
    }

    template <class T>
    T* GetData(uint8_t aType, unsigned int& arCount) const {
        const EntryHeader* pHeader = GetHeaders();
        if (pHeader) {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < SectionCount; ++i) {
                if (pHeader->uiType == aType) {
                    T* pResult = reinterpret_cast<T*>(this->pBuffer + uiOffset);
                    arCount = pHeader->uiSize / sizeof(T);
                    return pResult;
                }
                if (pHeader->uiType == 0xFF)
                    break;
                uiOffset += pHeader->uiSize;
                ++pHeader;
            }
        }
        arCount = 0;
        return nullptr;
    }
};

namespace BGSMod {

namespace Property {
class Mod {
public:
    uint64_t Data;
    uint32_t uiTarget : 11;
    uint32_t eOp : 2;
    uint32_t eType : 3;
    int16_t sStep;
};
}

class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    Property::Mod* PropertyMods(unsigned int& arCount) const;
};

// src: PC_PDB_2019 0x140043a40
Property::Mod* Container::PropertyMods(unsigned int& arCount) const
{
    return GetData<Property::Mod>(1, arCount);
}

}
}   // namespace f4m_140043a40

// @f4 0x140043aa0
namespace f4m_140043aa0 {
struct RefObj {
    virtual void fn0() {}
    virtual void fn1() {}
    int32_t refcount;
};

struct Holder {
    void* pad0;
    RefObj* slots[103];
    uint32_t index;
};

void FUN_140043aa0(Holder* self, RefObj* obj)
{
    uint32_t idx = self->index;
    RefObj** slot = &self->slots[idx];
    ++self->index;
    RefObj* old = *slot;
    if (old == obj)
        return;
    if (obj)
        _InterlockedIncrement((long*)&obj->refcount);
    *slot = obj;
    if (!old)
        return;
    if (_InterlockedDecrement((long*)&old->refcount) != 0)
        return;
    old->fn1();
}
}   // namespace f4m_140043aa0

// @f4 0x140043ae0
namespace f4m_140043ae0 {
// Object holding a pointer at +0x100.
struct Owner140043ae0 {
    uint8_t unk000[0x100];
    void* pointer100;

    void* FUN_140043ae0();
};

// Returns the pointer stored at +0x100.
void* Owner140043ae0::FUN_140043ae0()
{
    return pointer100;
}
}   // namespace f4m_140043ae0

// @f4 0x140043af0
namespace f4m_140043af0 {
// The object this reads from; only the field it returns is known.
struct SlotObject
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

uint32_t FUN_140043af0(SlotObject* self)
{
    return self->unk10;
}
}   // namespace f4m_140043af0

// @f4 0x140043b00
namespace f4m_140043b00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
};

unsigned int FUN_140043b00(UnkObject* self) {
    return self->unk36;
}
}   // namespace f4m_140043b00

// @f4 0x140043b10
namespace f4m_140043b10 {
struct Obj { char m_pad[1]; };
Obj* FUN_140043b10(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace f4m_140043b10

// @f4 0x140043b20
namespace f4m_140043b20 {
// src: reasoned; reads the 32-bit field at 0x18.
uint32_t FUN_140043b20(uint32_t const* self)
{
    return self[6];
}
}   // namespace f4m_140043b20

// @f4 0x140043b30
namespace f4m_140043b30 {
struct S {
    void* ptr;
    uint32_t off;
};

void* FUN_140043b30(S* self)
{
    if (self->ptr) {
        return (char*)self->ptr + self->off;
    }
    return nullptr;
}
}   // namespace f4m_140043b30

// @f4 0x140043b50
namespace f4m_140043b50 {
struct S {
    void* ptr;
    uint32_t off;
};

void* FUN_140043b50(S* self)
{
    if (self->ptr) {
        return (char*)self->ptr + self->off;
    }
    return nullptr;
}
}   // namespace f4m_140043b50

// @f4 0x140043b70
namespace f4m_140043b70 {
struct Object_140043b70
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t FUN_140043b70(const Object_140043b70* object)
{
    return object->value;
}
}   // namespace f4m_140043b70

// @f4 0x140043b80
namespace f4m_140043b80 {
// Class carrying a byte of flags at offset 0x37.

class CFlags037
{
public:
    unsigned char FUN_140043b80();

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    char unk34;
    char unk35;
    char unk36;
    unsigned char bit37_0 : 1;
    unsigned char bit37_1 : 1;
};

unsigned char CFlags037::FUN_140043b80()
{
    return bit37_1;
}
}   // namespace f4m_140043b80

// @f4 0x140043b90
namespace f4m_140043b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_140043b90(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_140043b90

// @f4 0x140043ba0
namespace f4m_140043ba0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* FUN_140043ba0(UnkObject* self) {
    return &self->unk48;
}
}   // namespace f4m_140043ba0

// @f4 0x140043bb0
namespace f4m_140043bb0 {
struct ByteFlags
{
    char unk00;
    char unk01;
    char unk02;
    unsigned char flags;
};

unsigned char FUN_140043bb0(ByteFlags* self)
{
    return self->flags;
}
}   // namespace f4m_140043bb0

// @f4 0x140043bc0
namespace f4m_140043bc0 {
// Reader of the unsigned byte at offset 3 of the object in rcx.
struct FlagByteHolder
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t flags;
};

uint8_t FUN_140043bc0(FlagByteHolder *self)
{
    return self->flags;
}
}   // namespace f4m_140043bc0

// @f4 0x140043bd0
namespace f4m_140043bd0 {
// A read-only word at offset 0x28.
struct DwordAt28
{
    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
    uint32_t unk28;   // 28
};

uint32_t FUN_140043bd0(DwordAt28* self)
{
    return self->unk28;
}
}   // namespace f4m_140043bd0

// @f4 0x140043be0
namespace f4m_140043be0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint8_t unk2C;
};

unsigned int FUN_140043be0(UnkObject* self) {
    return self->unk2C;
}
}   // namespace f4m_140043be0

// @f4 0x140043bf0
namespace f4m_140043bf0 {
// Global pointer at 0x1458cee90.
extern void* DAT_1458cee90;

// Returns the value of that global pointer.
void* FUN_140043bf0()
{
    return DAT_1458cee90;
}
}   // namespace f4m_140043bf0

// @f4 0x140043c00
namespace f4m_140043c00 {
extern uint64_t DAT_1458cee98;

uint64_t FUN_140043c00()
{
    return DAT_1458cee98;
}
}   // namespace f4m_140043c00

// @f4 0x140043c10
namespace f4m_140043c10 {
extern void* DAT_1458cee90;

void* FUN_140043c10()
{
    return DAT_1458cee90;
}
}   // namespace f4m_140043c10

// @f4 0x140043c20
namespace f4m_140043c20 {
extern void* DAT_1458cee98;

void* FUN_140043c20()
{
    return DAT_1458cee98;
}
}   // namespace f4m_140043c20

// @f4 0x140043c30
namespace f4m_140043c30 {
struct Object_140043c30
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t FUN_140043c30(const Object_140043c30* object)
{
    return object->value;
}
}   // namespace f4m_140043c30

// @f4 0x140043c40
namespace f4m_140043c40 {
// src: reasoned name

extern unsigned char DAT_1458cee90[];

void* FUN_140043c40()
{
    return DAT_1458cee90;
}
}   // namespace f4m_140043c40

// @f4 0x140043c50
namespace f4m_140043c50 {
// src: reasoned name

extern unsigned char DAT_1458cee98[];

void* FUN_140043c50()
{
    return DAT_1458cee98;
}
}   // namespace f4m_140043c50

// @f4 0x140043c60
namespace f4m_140043c60 {
// Returns the given object unchanged.
void* FUN_140043c60(void* object)
{
    return object;
}
}   // namespace f4m_140043c60

// @f4 0x140043c70
namespace f4m_140043c70 {
// Returns the given object unchanged.
void* FUN_140043c70(void* object)
{
    return object;
}
}   // namespace f4m_140043c70

// @f4 0x140043c80
namespace f4m_140043c80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t unk32;
    uint8_t unk33;
};

unsigned int FUN_140043c80(UnkObject* self) {
    return self->unk33;
}
}   // namespace f4m_140043c80

// @f4 0x140043c90
namespace f4m_140043c90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t unk32;
};

unsigned int FUN_140043c90(UnkObject* self) {
    return self->unk32;
}
}   // namespace f4m_140043c90

// @f4 0x140043ca0
namespace f4m_140043ca0 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int FUN_140043ca0(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_140043ca0

// @f4 0x140043cb0
namespace f4m_140043cb0 {
// Bit 7 of the flag word at offset 0x10, reported as a byte (0 or 1).
struct FlagWord {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t flags10;

    bool FUN_140043cb0();
};

static_assert(sizeof(FlagWord) == 0x14, "");

bool FlagWord::FUN_140043cb0() {
    return (uint8_t)((flags10 & 0x80u) != 0);
}
}   // namespace f4m_140043cb0

// @f4 0x140043cc0
namespace f4m_140043cc0 {
struct Object_140043cc0
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t FUN_140043cc0(const Object_140043cc0* object)
{
    return object->value;
}
}   // namespace f4m_140043cc0

// @f4 0x140043cd0
namespace f4m_140043cd0 {
struct Object_140043cd0
{
    uint8_t unk00[0x20];
    uint64_t value; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t FUN_140043cd0(const Object_140043cd0* object)
{
    return object->value;
}
}   // namespace f4m_140043cd0

// @f4 0x140043ce0
namespace f4m_140043ce0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_140043ce0(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_140043ce0

// @f4 0x140043cf0
namespace f4m_140043cf0 {
unsigned int FUN_140043cf0(const unsigned int* value)
{
    return static_cast<unsigned int>(*value) & 0xffffffu;
}
}   // namespace f4m_140043cf0

// @f4 0x140043d00
namespace f4m_140043d00 {
unsigned int FUN_140043d00(const unsigned int* value)
{
    return static_cast<unsigned int>(*value) & 0xffffffu;
}
}   // namespace f4m_140043d00

// @f4 0x140043d10
namespace f4m_140043d10 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140043d10 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_140043d10(Owner_140043d10* p) { return p->value; }
}   // namespace f4m_140043d10

// @f4 0x140043d20
namespace f4m_140043d20 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140043d20 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_140043d20(Owner_140043d20* p) { return p->value; }
}   // namespace f4m_140043d20

// @f4 0x140043d30
namespace f4m_140043d30 {
// src: reasoned name

extern unsigned char DAT_1436cde48[];

void* FUN_140043d30()
{
    return DAT_1436cde48;
}
}   // namespace f4m_140043d30

// @f4 0x140043d40
namespace f4m_140043d40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
    uint8_t unk35;
};

unsigned int FUN_140043d40(UnkObject* self) {
    return self->unk35;
}
}   // namespace f4m_140043d40

// @f4 0x140043d50
namespace f4m_140043d50 {
struct RuntimeFlagOwner;

// src: reasoned name; extracts bit fourteen from the object's secondary runtime flags.
uint64_t GetSecondaryRuntimeFlag14(const RuntimeFlagOwner* object)
{
    const uint32_t* flags = reinterpret_cast<const uint32_t*>(
        reinterpret_cast<const uint8_t*>(object) + 0x108);
    return (static_cast<uint64_t>(*flags) >> 14) & 1;
}
}   // namespace f4m_140043d50

// @f4 0x140043d60
namespace f4m_140043d60 {
// Returns the 32-bit value stored after the first pointer in the object.
int FUN_140043d60(int* object)
{
    return object[2];
}
}   // namespace f4m_140043d60

// @f4 0x140043d70
namespace f4m_140043d70 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140043d70 {
    uint8_t unknown0[8];
    int value;
};

// Reads the object's value field.
int FUN_140043d70(Owner_140043d70* p)
{
    return p->value;
}
}   // namespace f4m_140043d70

// @f4 0x140043d80
namespace f4m_140043d80 {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned FUN_140043d80(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace f4m_140043d80

// @f4 0x140043d90
namespace f4m_140043d90 {
struct Inner;

struct OffsetHolder
{
    uint64_t unk00;
    Inner*   unk08;
};

Inner** FUN_140043d90(OffsetHolder* self)
{
    return &self->unk08;
}
}   // namespace f4m_140043d90

// @f4 0x140043da0
namespace f4m_140043da0 {
struct Inner;

struct OffsetHolderB
{
    uint64_t unk00;
    Inner*   unk08;
};

Inner** FUN_140043da0(OffsetHolderB* self)
{
    return &self->unk08;
}
}   // namespace f4m_140043da0

// @f4 0x140043db0
namespace f4m_140043db0 {
namespace BSRandom
{
    float Float0To1();
}

// src: PC_PDB_2019 0x140043db0
float RandomFloat0To1()
{
    return BSRandom::Float0To1();
}
}   // namespace f4m_140043db0

// @f4 0x140043dc0
namespace f4m_140043dc0 {
// Element of the hashed array (0x18 bytes).
struct Node140043dc0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140043dc0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140043dc0* f20;     // +0x20 data

    void FUN_140043dc0();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_140044220(Cls140043dc0*, Node140043dc0*, int, Node140043dc0*);
extern void FUN_141b14580(void*, void*);

void Cls140043dc0::FUN_140043dc0()
{
    uint32_t count = f04;
    Node140043dc0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140043dc0* data = (Node140043dc0*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node140043dc0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140043dc0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140043dc0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_140044220(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_140043dc0

// @f4 0x140043f00
namespace f4m_140043f00 {
// The save game buffer type shared with the rest of the save code.
class BGSSaveGameBuffer;

// Byte block behind a save game stream.
struct SaveLoadBuffer
{
    char* data;
};

// Growing save game buffer: the byte block at 8, capacity at 0x10, write position at 0x14.
struct SaveGameBuffer
{
    void* vftable;
    SaveLoadBuffer buffer;
    uint32_t size;
    uint32_t position;
};

// Grows the buffer to the requested capacity.
void FUN_140d0a110(BGSSaveGameBuffer* buffer, uint32_t newSize);

// Writes a block with a data type tag and extra metadata.
void FUN_140d09eb0(BGSSaveGameBuffer* buffer, char* data, uint32_t size, uint32_t dataType, uint32_t meta);

// Writes one byte directly, or hands a larger block to the typed writer.
void FUN_140043f00(SaveGameBuffer* buffer, char* data, uint32_t size, uint32_t meta)
{
    if (size == 1)
    {
        char value = *data;
        uint32_t next = buffer->position + 1;
        if (next > buffer->size)
            FUN_140d0a110(reinterpret_cast<BGSSaveGameBuffer*>(buffer), next);
        buffer->buffer.data[buffer->position] = value;
        buffer->position = next;
    }
    else
    {
        FUN_140d09eb0(reinterpret_cast<BGSSaveGameBuffer*>(buffer), data, size, 1, meta);
    }
}
}   // namespace f4m_140043f00

// @f4 0x140043f70
namespace f4m_140043f70 {
struct Arr { char pad[8]; char* data; uint32_t cap; uint32_t pos; };

extern "C" void FUN_140d0a110(Arr* self, uint32_t n);
extern "C" void FUN_140d09eb0(Arr* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void FUN_140043f70(Arr* self, void* arg2, uint32_t type, uint32_t arg5)
{
    if (type == 2) {
        uint16_t value = *(uint16_t*)arg2;
        uint32_t n = self->pos + type;
        if (n > self->cap)
            FUN_140d0a110(self, n);
        *(uint16_t*)(self->data + self->pos) = value;
        self->pos = n;
    } else {
        FUN_140d09eb0(self, arg2, type, 2, arg5);
    }
}
}   // namespace f4m_140043f70

// @f4 0x140043fe0
namespace f4m_140043fe0 {
struct Arr { char pad[8]; char* data; uint32_t cap; uint32_t pos; };

extern "C" void FUN_140d0a110(Arr* self, uint32_t n);
extern "C" void FUN_140d09eb0(Arr* self, void* arg2, uint32_t type, uint32_t n, uint32_t arg5);

void FUN_140043fe0(Arr* self, void* arg2, uint32_t type, uint32_t arg5)
{
    if (type == 4) {
        uint32_t value = *(uint32_t*)arg2;
        uint32_t n = self->pos + type;
        if (n > self->cap)
            FUN_140d0a110(self, n);
        *(uint32_t*)(self->data + self->pos) = value;
        self->pos = n;
    } else {
        FUN_140d09eb0(self, arg2, type, 4, arg5);
    }
}
}   // namespace f4m_140043fe0
