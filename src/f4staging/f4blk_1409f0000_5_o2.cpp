// src/f4staging/f4blk_1409f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1409f5050
namespace f4m_1409f5050 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1409f5050 { uint64_t key; ScatterEntry_1409f5050* next; };

struct ScatterTable_1409f5050 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1409f5050* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1409f5050* entries;

    __forceinline ScatterEntry_1409f5050* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_1409f5050* result = 0;
        if (entries) {
            ScatterEntry_1409f5050* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1409f5050 {
    uint8_t pad0[0x8];
    ScatterTable_1409f5050 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_1409f5050(Owner_1409f5050* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_1409f5050

// @f4 0x1409f50e0
namespace f4m_1409f50e0 {
struct HashEntry_1409f50e0
{
    uint64_t value;     // 00
    HashEntry_1409f50e0* next;    // 08
};

struct HashTable_1409f50e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f50e0* FUN_1409f50e0(HashTable_1409f50e0* table, HashEntry_1409f50e0* entries)
{
    HashEntry_1409f50e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f50e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f50e0

// @f4 0x1409f5130
namespace f4m_1409f5130 {
struct HashEntry_1409f5130
{
    uint64_t value;     // 00
    HashEntry_1409f5130* next;    // 08
};

struct HashTable_1409f5130
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f5130* FUN_1409f5130(HashTable_1409f5130* table, HashEntry_1409f5130* entries)
{
    HashEntry_1409f5130* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f5130* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f5130

// @f4 0x1409f5180
namespace f4m_1409f5180 {
struct HashEntry_1409f5180
{
    uint64_t value;     // 00
    HashEntry_1409f5180* next;    // 08
};

struct HashTable_1409f5180
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f5180* FUN_1409f5180(HashTable_1409f5180* table, HashEntry_1409f5180* entries)
{
    HashEntry_1409f5180* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f5180* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f5180

// @f4 0x1409f51d0
namespace f4m_1409f51d0 {
struct HashEntry_1409f51d0
{
    uint64_t value;     // 00
    HashEntry_1409f51d0* next;    // 08
};

struct HashTable_1409f51d0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1409f51d0* FUN_1409f51d0(HashTable_1409f51d0* table, HashEntry_1409f51d0* entries)
{
    HashEntry_1409f51d0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1409f51d0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1409f51d0

// @f4 0x1409f5220
namespace f4m_1409f5220 {
// FUN_1409f5220: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1409f5220 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1409f5220(const Entry_1409f5220* a_it, const Entry_1409f5220* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1409f5220* FUN_1409f5220(Entry_1409f5220* a_begin, Entry_1409f5220* a_end)
{
    while (IsEmpty_1409f5220(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1409f5220

// @f4 0x1409f5240
namespace f4m_1409f5240 {
// FUN_1409f5240: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1409f5240 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1409f5240(const Entry_1409f5240* a_it, const Entry_1409f5240* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1409f5240* FUN_1409f5240(Entry_1409f5240* a_begin, Entry_1409f5240* a_end)
{
    while (IsEmpty_1409f5240(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1409f5240

// @f4 0x1409f5260
namespace f4m_1409f5260 {
// FUN_1409f5260: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1409f5260 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1409f5260(const Entry_1409f5260* a_it, const Entry_1409f5260* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1409f5260* FUN_1409f5260(Entry_1409f5260* a_begin, Entry_1409f5260* a_end)
{
    while (IsEmpty_1409f5260(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1409f5260

// @f4 0x1409f5280
namespace f4m_1409f5280 {
struct InputEvent_1409f5280 {
    char unk00[0x10];
    int type;
    char unk14[0x10];
    int handled;
};

struct BSInputEventUser_1409f5280 {
    virtual void v00();
    virtual bool ShouldHandleEvent(const InputEvent_1409f5280* ev);
    virtual void On6(const InputEvent_1409f5280* ev);
    virtual void On5(const InputEvent_1409f5280* ev);
    virtual void On4(const InputEvent_1409f5280* ev);
    virtual void On2(const InputEvent_1409f5280* ev);
    virtual void On1(const InputEvent_1409f5280* ev);
    virtual void On3(const InputEvent_1409f5280* ev);
    virtual void On0(const InputEvent_1409f5280* ev);
    unsigned char enabled;

    void HandleInputEvent(const InputEvent_1409f5280* ev);
};

// src: PC_PDB_2019 0x1409f5280
void BSInputEventUser_1409f5280::HandleInputEvent(const InputEvent_1409f5280* ev) {
    if (enabled && ev && ev->handled != 2 && ShouldHandleEvent(ev)) {
        switch (ev->type) {
        case 0:
            On0(ev);
            break;
        case 3:
            On3(ev);
            break;
        case 1:
            On1(ev);
            break;
        case 2:
            On2(ev);
            break;
        case 4:
            On4(ev);
            break;
        case 5:
            On5(ev);
            break;
        case 6:
            On6(ev);
            break;
        default:
            break;
        }
    }
}
}   // namespace f4m_1409f5280

// @f4 0x1409f53a0
namespace f4m_1409f53a0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1409f53a0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1409f53a0

// @f4 0x1409f54c0
namespace f4m_1409f54c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1409f54c0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1409f54c0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_1409f54c0

// @f4 0x1409f5500
namespace f4m_1409f5500 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void FUN_1409f5500(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x10);
}
}   // namespace f4m_1409f5500

// @f4 0x1409f55c0
namespace f4m_1409f55c0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_1409f55c0(ScrapArray* array, uint32_t position, void* const& entry)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = FUN_141b10e10(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + position;
        if (slot)
            *slot = entry;
    }
    return inserted;
}
}   // namespace f4m_1409f55c0

// @f4 0x1409f56a0
namespace f4m_1409f56a0 {
namespace BGSMod
{
namespace Attachment
{
struct Mod; // src: PDB 1.10.155
}
}

class ScrapHeap; // src: PDB 1.10.155

// BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>  // src: PDB 1.10.155
struct ModAttachmentTuple
{
    const BGSMod::Attachment::Mod* First;
    unsigned char Second;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ModAttachmentTupleArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool FUN_141b10e10(BSTArrayBase* pBase, ScrapArrayAllocatorFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
bool FUN_1409f56a0(ModAttachmentTupleArray* pArray, uint32_t uiIndex, const ModAttachmentTuple* pValue)
{
    uint32_t uiAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;
    ScrapArrayAllocatorFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &pArray->allocator;
    bool result = FUN_141b10e10(&pArray->base, &functor, pBuffer, uiAllocSize, uiIndex, 0x10u);
    if (result)
    {
        ModAttachmentTuple* pDest = &((ModAttachmentTuple*)pArray->allocator.data)[uiIndex];
        if (pDest != nullptr)
        {
            pDest->First = pValue->First;
            pDest->Second = pValue->Second;
        }
    }
    return result;
}
}   // namespace f4m_1409f56a0

// @f4 0x1409f5720
namespace f4m_1409f5720 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x8-byte items, passing the current block and capacity with a scrap-allocator functor.
void FUN_1409f5720(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10e10(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x8);
}
}   // namespace f4m_1409f5720

// @f4 0x1409f5760
namespace f4m_1409f5760 {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10e10(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x10-byte items, passing the current block and capacity with a scrap-allocator functor.
void FUN_1409f5760(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    FUN_141b10e10(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x10);
}
}   // namespace f4m_1409f5760

// @f4 0x1409f57a0
namespace f4m_1409f57a0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_1409f57a0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_1409f57a0

// @f4 0x1409f57d0
namespace f4m_1409f57d0 {
struct ScratchHeap;
struct RecordBuffer;

struct ArrayState
{
    uint32_t count;
};

struct ScratchArrayStorage
{
    ScratchHeap* heap;
    RecordBuffer* buffer;
    uint32_t capacity;
};

struct RecordArray : ScratchArrayStorage
{
    ArrayState state;
};

int FUN_141b10d10(ArrayState* state, RecordBuffer* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t count, uint32_t elementSize);

int FUN_1409f57d0(RecordArray* array, uint32_t destinationIndex, uint32_t sourceIndex, uint32_t count)
{
    return FUN_141b10d10(&array->state, array->buffer, destinationIndex, sourceIndex, count, 16);
}
}   // namespace f4m_1409f57d0

// @f4 0x1409f5800
namespace f4m_1409f5800 {
// Does nothing (an empty override or callback).
void FUN_1409f5800()
{
}
}   // namespace f4m_1409f5800

// @f4 0x1409f5810
namespace f4m_1409f5810 {
// Does nothing (an empty override or callback).
void FUN_1409f5810()
{
}
}   // namespace f4m_1409f5810

// @f4 0x1409f5820
namespace f4m_1409f5820 {
// Does nothing (an empty override or callback).
void FUN_1409f5820()
{
}
}   // namespace f4m_1409f5820

// @f4 0x1409f5830
namespace f4m_1409f5830 {
// Does nothing (an empty override or callback).
void FUN_1409f5830()
{
}
}   // namespace f4m_1409f5830

// @f4 0x1409f5840
namespace f4m_1409f5840 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f5840(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5840

// @f4 0x1409f5850
namespace f4m_1409f5850 {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f5850(MemberOwner200* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5850

// @f4 0x1409f5860
namespace f4m_1409f5860 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f5860(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5860

// @f4 0x1409f5870
namespace f4m_1409f5870 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f5870(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5870

// @f4 0x1409f5880
namespace f4m_1409f5880 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f5880(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5880

// @f4 0x1409f5890
namespace f4m_1409f5890 {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f5890(MemberOwner200* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f5890

// @f4 0x1409f58a0
namespace f4m_1409f58a0 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f58a0(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f58a0

// @f4 0x1409f58b0
namespace f4m_1409f58b0 {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409f58b0(MemberOwner100* owner)
{
    return owner->member;
}
}   // namespace f4m_1409f58b0

// @f4 0x1409f58c0
namespace f4m_1409f58c0 {
// src: PC_PDB_2019 0x1409f58c0

extern uint8_t DAT_140000000;

class InputEvent
{
public:
    virtual ~InputEvent();

    uint8_t unk08[8];                        // eDevice, _DeviceID
    int eEventType;                          // 0x10
    uint8_t unk14[4];                        // 0x14
    InputEvent* pNext;                       // 0x18
    uint32_t uiTimeCode;                     // 0x20
    int eHandled;                            // 0x24
};

class BSInputEventReceiver
{
public:
    virtual void unk00();
    virtual bool AcceptEvent(InputEvent const* apEvent);
    virtual void HandleType6(InputEvent const* apEvent);
    virtual void HandleType5(InputEvent const* apEvent);
    virtual void HandleType4(InputEvent const* apEvent);
    virtual void HandleType2(InputEvent const* apEvent);
    virtual void HandleType1(InputEvent const* apEvent);
    virtual void HandleType3(InputEvent const* apEvent);
    virtual void HandleType0(InputEvent const* apEvent);
};

class BSInputEventSingleUser
{
protected:
    virtual void PerformInputProcessing(InputEvent const* apQueueHead);

public:
    uint8_t unk08[8];
    BSInputEventReceiver receiver;           // 0x10
    bool bEnabled;                           // 0x18
};

void BSInputEventSingleUser::PerformInputProcessing(InputEvent const* apQueueHead)
{
    if (!apQueueHead)
        return;

    InputEvent const* pEvent = apQueueHead;
    while (pEvent) {
        if (pEvent->eHandled != 2 && bEnabled && receiver.AcceptEvent(pEvent)) {
            switch (pEvent->eEventType) {
            case 0:
                receiver.HandleType0(pEvent);
                break;
            case 3:
                receiver.HandleType3(pEvent);
                break;
            case 1:
                receiver.HandleType1(pEvent);
                break;
            case 2:
                receiver.HandleType2(pEvent);
                break;
            case 4:
                receiver.HandleType4(pEvent);
                break;
            case 5:
                receiver.HandleType5(pEvent);
                break;
            case 6:
                receiver.HandleType6(pEvent);
                break;
            }
        }
        pEvent = pEvent->pNext;
    }
}
}   // namespace f4m_1409f58c0

// @f4 0x1409f5ba0
namespace f4m_1409f5ba0 {
extern int DAT_145a5fa18;
extern unsigned char DAT_145a5fa10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc6fd0();

void* FUN_1409f5ba0()
{
    if ((DAT_145a5fa18 & 1) == 0)
    {
        DAT_145a5fa18 = DAT_145a5fa18 | 1;
        FUN_141b41d40(DAT_145a5fa10, "LShoulder");
        FUN_142936bcc(FUN_142bc6fd0);
    }
    return DAT_145a5fa10;
}
}   // namespace f4m_1409f5ba0

// @f4 0x1409f5c00
namespace f4m_1409f5c00 {
extern int DAT_145a5fa28;
extern unsigned char DAT_145a5fa20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc6fe0();

void* FUN_1409f5c00()
{
    if ((DAT_145a5fa28 & 1) == 0)
    {
        DAT_145a5fa28 = DAT_145a5fa28 | 1;
        FUN_141b41d40(DAT_145a5fa20, "LTrigger");
        FUN_142936bcc(FUN_142bc6fe0);
    }
    return DAT_145a5fa20;
}
}   // namespace f4m_1409f5c00

// @f4 0x1409f5c70
namespace f4m_1409f5c70 {
extern int DAT_145a5fa58;
extern unsigned char DAT_145a5fa50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc70c0();

void* FUN_1409f5c70()
{
    if ((DAT_145a5fa58 & 1) == 0)
    {
        DAT_145a5fa58 = DAT_145a5fa58 | 1;
        FUN_141b41d40(DAT_145a5fa50, "RTrigger");
        FUN_142936bcc(FUN_142bc70c0);
    }
    return DAT_145a5fa50;
}
}   // namespace f4m_1409f5c70

// @f4 0x1409f5ce0
namespace f4m_1409f5ce0 {
extern int DAT_145a5fa38;
extern unsigned char DAT_145a5fa30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc70d0();

void* FUN_1409f5ce0()
{
    if ((DAT_145a5fa38 & 1) == 0)
    {
        DAT_145a5fa38 = DAT_145a5fa38 | 1;
        FUN_141b41d40(DAT_145a5fa30, "RotateLeft");
        FUN_142936bcc(FUN_142bc70d0);
    }
    return DAT_145a5fa30;
}
}   // namespace f4m_1409f5ce0

// @f4 0x1409f5d40
namespace f4m_1409f5d40 {
extern int DAT_145a5fa48;
extern unsigned char DAT_145a5fa40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc70e0();

void* FUN_1409f5d40()
{
    if ((DAT_145a5fa48 & 1) == 0)
    {
        DAT_145a5fa48 = DAT_145a5fa48 | 1;
        FUN_141b41d40(DAT_145a5fa40, "RotateRight");
        FUN_142936bcc(FUN_142bc70e0);
    }
    return DAT_145a5fa40;
}
}   // namespace f4m_1409f5d40

// @f4 0x1409f5f60
namespace f4m_1409f5f60 {
// src: PC_PDB_2019 0x1409f5f60

// Private stand-ins until include/ has the types.

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, GetIndex, Remove, RRemoveAt with their
// parameters); the inline members with their bodies as the template defines them; an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (size == aiHowMany)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    BSTArrayIterator<T> RRemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >
BSTArray<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>, BSScrapArrayAllocator>::RRemoveAt(
    BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> > aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);
    if (QEmpty())
        return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(0);
    return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(
        static_cast<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>*>(QBuffer()) + (uiIndex - 1));
}
}   // namespace f4m_1409f5f60
