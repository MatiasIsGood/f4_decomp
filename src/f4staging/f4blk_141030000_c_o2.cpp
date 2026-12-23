// src/f4staging/f4blk_141030000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <new>

// @f4 0x14103c0a0
namespace f4m_14103c0a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14103c0a0
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_14103c0a0* next;
};

struct Table_FUN_14103c0a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14103c0a0* entries;
};

void FUN_14103c6f0(Table_FUN_14103c0a0* table, Entry_FUN_14103c0a0* entries, unsigned int hash, Entry_FUN_14103c0a0* source);

void FUN_14103c0a0(Table_FUN_14103c0a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14103c0a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14103c0a0* entries = (Entry_FUN_14103c0a0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14103c0a0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14103c0a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14103c6f0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14103c0a0

// @f4 0x14103c1f0
namespace f4m_14103c1f0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class CombatObject : public NiRefObject {};
class CombatCluster : public CombatObject {};

class CombatActor {
    unsigned hActor;
    float fWeightedDPS, fCombatStrength;
    int Flags;
};
class CombatMember : public CombatActor {
    NiPointer<CombatCluster> spCluster;
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatMember, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14103c1f0
void BSTArray<CombatMember, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef CombatMember Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_14103c1f0

// @f4 0x14103c2a0
namespace f4m_14103c2a0 {
void FUN_14103c2a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 48);
    array->elements.size -= count;
}
}   // namespace f4m_14103c2a0

// @f4 0x14103c300
namespace f4m_14103c300 {
void FUN_14103c300(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 208);
    array->elements.size -= count;
}
}   // namespace f4m_14103c300

// @f4 0x14103c360
namespace f4m_14103c360 {
struct Block_14103c360 {
    uint64_t raw[0x600 / 8];
    Block_14103c360* next;
};

struct BlockQueue_14103c360 {
    uint64_t unk00;
    Block_14103c360* head;
    Block_14103c360** tailPtr;
    Block_14103c360* tail;
    Block_14103c360* freeList;
    uint64_t unk28;
    Block_14103c360* cur;

    void FUN_141b138c0(Block_14103c360* blk);
    void FUN_14103c360(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue_14103c360::FUN_14103c360(bool freeBlock) {
    Block_14103c360* blk = head;
    Block_14103c360* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        FUN_141b138c0(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace f4m_14103c360

// @f4 0x14103c3e0
namespace f4m_14103c3e0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_14103c3e0(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14103c3e0

// @f4 0x14103c460
namespace f4m_14103c460 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x600];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14103c460(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x600) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x608);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0xc;
    return slot;
}
}   // namespace f4m_14103c460

// @f4 0x14103c4f0
namespace f4m_14103c4f0 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14103c4f0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_14103c4f0

// @f4 0x14103c580
namespace f4m_14103c580 {
// The save buffer.  src: traced callee header
class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(unsigned int auiSize);
};

// Saves each element of the set.  src: traced callee
extern "C" void FUN_141036440(void* set, void* context);

class CombatBlackboardMemberBase {
};

// A blackboard member that serialises a set.  src: PC_PDB_2019 0x14103c580
class CombatBlackboardMember : public CombatBlackboardMemberBase {
public:
    virtual void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, void* apObject) const;
};

// Writes the element count and then each element through the functor.
void CombatBlackboardMember::SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, void* apObject) const
{
    BGSSaveGameBuffer* pBuffer = apSaveGameBuffer;
    unsigned int size = apObject
        ? (*(unsigned int*)((char*)apObject + 0xc) - *(unsigned int*)((char*)apObject + 0x10))
        : 0;
    apSaveGameBuffer->SaveVariableSizedValue(size);

    BGSSaveGameBuffer** ppBuffer = &pBuffer;
    BGSSaveGameBuffer*** pppBuffer = &ppBuffer;
    FUN_141036440((char*)apObject + 8, &pppBuffer);
}
}   // namespace f4m_14103c580

// @f4 0x14103c5e0
namespace f4m_14103c5e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_14103c5e0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14103c5e0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_14103c5e0

// @f4 0x14103c620
namespace f4m_14103c620 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14103c620(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14103c620(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_14103c620

// @f4 0x14103c660
namespace f4m_14103c660 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14103c660(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14103c660(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 48);
}
}   // namespace f4m_14103c660

// @f4 0x14103c6a0
namespace f4m_14103c6a0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14103c6a0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14103c6a0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 208);
}
}   // namespace f4m_14103c6a0

// @f4 0x14103c6f0
namespace f4m_14103c6f0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14103c6f0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14103c6f0

// @f4 0x14103c880
namespace f4m_14103c880 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14103c880
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141037a30(HashMap_14103c880* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14103c0a0(HashMap_14103c880* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14103c880(HashMap_14103c880* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141037a30(map, map->entries, hash, key, value, &existed))
    {
        FUN_14103c0a0(map);
    }
}
}   // namespace f4m_14103c880

// @f4 0x14103c910
namespace f4m_14103c910 {
struct Cluster
{
    virtual void vf0();
    virtual void DeleteThis();
    uint32_t refCount; // +0x8
};

struct CombatMember
{
    uint8_t pad0[0xc];
    uint32_t flags; // +0xc
    Cluster* spCluster; // +0x10
};

unsigned char FUN_14103c910(CombatMember* apMember, Cluster* apCluster, unsigned char abActiveCluster)
{
    Cluster* oldCluster = apMember->spCluster;
    if (oldCluster != apCluster)
    {
        if (apCluster != nullptr)
            _InterlockedIncrement((long*)&apCluster->refCount);
        apMember->spCluster = apCluster;
        if (oldCluster != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement((long*)&oldCluster->refCount);
            if (newRefCount == 0)
                oldCluster->DeleteThis();
        }
    }
    bool bActive = apMember->spCluster != nullptr && abActiveCluster != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (bActive)
        apMember->flags |= 0x10000;
    else
        apMember->flags &= ~0x10000u;
    return bActive;
}
}   // namespace f4m_14103c910

// @f4 0x14103cbb0
namespace f4m_14103cbb0 {
struct Position
{
    float x;
    float y;
    float z;
};

struct PositionArray
{
    Position* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void Clear()
    {
        if (entries)
            count = 0;
    }

    bool FUN_14103cbb0(uint32_t requested);
};

bool FUN_141b10ff0(PositionArray* array, uint32_t capacity, uint32_t entrySize);
bool FUN_141b11070(PositionArray* array, uint32_t capacity, uint32_t count, uint32_t first, uint32_t skipped, uint32_t entrySize);
void FUN_14103b180(PositionArray* array, uint32_t first, uint32_t count);

bool PositionArray::FUN_14103cbb0(uint32_t requested)
{
    bool resized = true;
    if (!requested)
    {
        Clear();
    }
    else if (requested == count)
    {
        resized = true;
    }
    else if (requested > capacity)
    {
        resized = capacity == 0
            ? FUN_141b10ff0(this, requested, sizeof(Position))
            : FUN_141b11070(this, requested, count, 0, 0, sizeof(Position));
        if (resized)
            FUN_14103b180(this, count, requested - count);
    }
    else if (requested >= count)
    {
        FUN_14103b180(this, count, requested - count);
    }

    if (resized)
        count = requested;
    return resized;
}
}   // namespace f4m_14103cbb0

// @f4 0x14103cc50
namespace f4m_14103cc50 {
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
class CombatCluster : public NiRefObject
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
// src: PC_PDB_2019 0x14103cc50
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

template bool BSTArray<NiPointer<CombatCluster> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_14103cc50

// @f4 0x14103cd80
namespace f4m_14103cd80 {
// A refcounted payload held by one combat member.  // src: PDB 1.10.155
struct CombatMemberRef
{
    virtual void OnZeroRefs() = 0;  // src: PDB 1.10.155
    virtual void Release() = 0;     // src: PDB 1.10.155
    long refCount;
};

// CombatMember  // src: PDB 1.10.155
struct CombatMember
{
    unsigned __int64 field0;
    unsigned __int64 field8;
    CombatMemberRef* object;
};

// BSTArray<CombatMember,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
    bool FUN_14103cd80(unsigned int aiNewSize);
};

extern "C" bool FUN_141b10ff0(CombatMemberArray* array, unsigned int count, unsigned int itemSize);
extern "C" bool FUN_141b11070(CombatMemberArray* array, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
extern "C" void FUN_14103b1f0(CombatMemberArray* array, unsigned int index, unsigned int count);
extern "C" void FUN_14103b5e0(CombatMemberArray* array, unsigned int index, unsigned int count);

// BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
bool CombatMemberArray::FUN_14103cd80(unsigned int aiNewSize)
{
    CombatMemberArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                CombatMemberRef** slot = &((CombatMember*)array->data)->object;
                __int64 remaining = existingSize;
                do
                {
                    CombatMemberRef* object = *slot;
                    if (object != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    slot += 3;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = FUN_141b10ff0(array, aiNewSize, capacity + 0x18);
                else
                    allocated = FUN_141b11070(array, aiNewSize, current, 0, 0, 0x18);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                FUN_14103b1f0(array, current, aiNewSize - current);
            }
            else
            {
                if (aiNewSize < current)
                    FUN_14103b5e0(array, aiNewSize, current - aiNewSize);
                else
                    FUN_14103b1f0(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace f4m_14103cd80

// @f4 0x14103ce70
namespace f4m_14103ce70 {
struct CombatSearchLocation;  // CombatSearchLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_14103b220(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatSearchLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 48  /* sizeof(CombatSearchLocation) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 48  /* sizeof(CombatSearchLocation) */);
        }
        if (result) {
            FUN_14103b220(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_14103b220(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14103ce70

// @f4 0x14103cf10
namespace f4m_14103cf10 {
// An array of 0xD0-byte elements: the heap block followed by the element count.
struct UnkD0Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_14103b280(UnkD0Array* array, uint32_t index, uint32_t count);

// Sets the element count, growing the block and initializing the new elements when needed.
bool FUN_14103cf10(UnkD0Array* array, uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (newSize == array->base.size) {
        result = true;
    } else if (newSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            result = FUN_141b10ff0(&array->allocator, newSize, 0xD0);
        } else {
            result = FUN_141b11070(&array->allocator, newSize, array->base.size, 0, 0, 0xD0);
        }
        if (result) {
            FUN_14103b280(array, array->base.size, newSize - array->base.size);
        }
    } else if (newSize >= array->base.size) {
        FUN_14103b280(array, array->base.size, newSize - array->base.size);
    }
    if (result) {
        array->base.size = newSize;
    }
    return result;
}
}   // namespace f4m_14103cf10

// @f4 0x14103cff0
namespace f4m_14103cff0 {
struct Record {
    uint8_t unknown000[0x20];
};

struct RecordArray {
    uint8_t unknown000[8];
    Record* elements;
};

void FUN_141b11260(Record* first, Record* second, Record* result, uint64_t size);

void FUN_14103cff0(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record result;
    FUN_141b11260(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record));
}
}   // namespace f4m_14103cff0
