// src/f4staging/f4blk_140b40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140b45210
namespace f4m_140b45210 {
extern int DAT_145a67528;
extern unsigned char DAT_145a67520[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcca40();

void* FUN_140b45210()
{
    if ((DAT_145a67528 & 1) == 0)
    {
        DAT_145a67528 = DAT_145a67528 | 1;
        FUN_141b41d40(DAT_145a67520, "Down");
        FUN_142936bcc(FUN_142bcca40);
    }
    return DAT_145a67520;
}
}   // namespace f4m_140b45210

// @f4 0x140b45330
namespace f4m_140b45330 {
extern int DAT_145a67568;
extern unsigned char DAT_145a67560[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bccac0();

void* FUN_140b45330()
{
    if ((DAT_145a67568 & 1) == 0)
    {
        DAT_145a67568 = DAT_145a67568 | 1;
        FUN_141b41d40(DAT_145a67560, "KeyDown");
        FUN_142936bcc(FUN_142bccac0);
    }
    return DAT_145a67560;
}
}   // namespace f4m_140b45330

// @f4 0x140b45390
namespace f4m_140b45390 {
extern int DAT_145a67578;
extern unsigned char DAT_145a67570[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bccad0();

void* FUN_140b45390()
{
    if ((DAT_145a67578 & 1) == 0)
    {
        DAT_145a67578 = DAT_145a67578 | 1;
        FUN_141b41d40(DAT_145a67570, "KeyLeft");
        FUN_142936bcc(FUN_142bccad0);
    }
    return DAT_145a67570;
}
}   // namespace f4m_140b45390

// @f4 0x140b453f0
namespace f4m_140b453f0 {
extern int DAT_145a67588;
extern unsigned char DAT_145a67580[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bccae0();

void* FUN_140b453f0()
{
    if ((DAT_145a67588 & 1) == 0)
    {
        DAT_145a67588 = DAT_145a67588 | 1;
        FUN_141b41d40(DAT_145a67580, "KeyRight");
        FUN_142936bcc(FUN_142bccae0);
    }
    return DAT_145a67580;
}
}   // namespace f4m_140b453f0

// @f4 0x140b45450
namespace f4m_140b45450 {
extern int  DAT_145a67598;
extern char DAT_145a67590[];
extern char DAT_142bccaf0[];

void* FUN_141b41d40(void* obj, const char* name);
int   FUN_142936bcc(void* arg);

char* FUN_140b45450() {
    if (!(DAT_145a67598 & 1)) {
        DAT_145a67598 |= 1;
        FUN_141b41d40(DAT_145a67590, "KeyUp");
        FUN_142936bcc(DAT_142bccaf0);
    }
    return DAT_145a67590;
}
}   // namespace f4m_140b45450

// @f4 0x140b454d0
namespace f4m_140b454d0 {
extern int DAT_145a67538;
extern unsigned char DAT_145a67530[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bccb00();

void* FUN_140b454d0()
{
    if ((DAT_145a67538 & 1) == 0)
    {
        DAT_145a67538 = DAT_145a67538 | 1;
        FUN_141b41d40(DAT_145a67530, "Left");
        FUN_142936bcc(FUN_142bccb00);
    }
    return DAT_145a67530;
}
}   // namespace f4m_140b454d0

// @f4 0x140b45540
namespace f4m_140b45540 {
extern int DAT_145a67548;
extern unsigned char DAT_145a67540[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bccb10();

void* FUN_140b45540()
{
    if ((DAT_145a67548 & 1) == 0)
    {
        DAT_145a67548 = DAT_145a67548 | 1;
        FUN_141b41d40(DAT_145a67540, "Right");
        FUN_142936bcc(FUN_142bccb10);
    }
    return DAT_145a67540;
}
}   // namespace f4m_140b45540

// @f4 0x140b455d0
namespace f4m_140b455d0 {
extern int DAT_145a67558;
extern unsigned char DAT_145a67550[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bccb20();

void* FUN_140b455d0()
{
    if ((DAT_145a67558 & 1) == 0)
    {
        DAT_145a67558 = DAT_145a67558 | 1;
        FUN_141b41d40(DAT_145a67550, "Up");
        FUN_142936bcc(FUN_142bccb20);
    }
    return DAT_145a67550;
}
}   // namespace f4m_140b455d0

// @f4 0x140b45630
namespace f4m_140b45630 {
struct TargetStruct {
    uint8_t unk00[0x34];
    uint8_t flag_34;
    uint8_t unk_field_1[0x7];
};

extern "C" {
    extern void* DAT_145b5cd80;
}

extern "C" void* FUN_140b45630(TargetStruct* self) {
    if (self->flag_34 != 0) {
        return &DAT_145b5cd80;
    }
    return (void*)((uintptr_t)self + 0x28);
}
}   // namespace f4m_140b45630

// @f4 0x140b45650
namespace f4m_140b45650 {
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_140b45650()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_140b45650

// @f4 0x140b456d0
namespace f4m_140b456d0 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_140b456d0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b456d0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b456d0

// @f4 0x140b45880
namespace f4m_140b45880 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140b45880
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140b45880* next;
};

struct Table_FUN_140b45880
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140b45880* entries;
};

void FUN_140b45a80(Table_FUN_140b45880* table, Entry_FUN_140b45880* entries, unsigned int hash, Entry_FUN_140b45880* source);

void FUN_140b45880(Table_FUN_140b45880* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140b45880* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140b45880* entries = (Entry_FUN_140b45880*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140b45880), 0, false);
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
        Entry_FUN_140b45880* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140b45a80(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140b45880

// @f4 0x140b45990
namespace f4m_140b45990 {
void FUN_140b45990(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140b45990

// @f4 0x140b459f0
namespace f4m_140b459f0 {
void FUN_140b459f0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140b459f0

// @f4 0x140b45a50
namespace f4m_140b45a50 {
void FUN_140b44ec0(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b45a50(char* arg0, uint32_t arg1)
{
    uint32_t out1;
    out1 = arg1;
    FUN_140b44ec0((arg0 + 0x8), &out1);
}
}   // namespace f4m_140b45a50

// @f4 0x140b45a80
namespace f4m_140b45a80 {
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
bool FUN_140b45a80(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140b45a80

// @f4 0x140b45c10
namespace f4m_140b45c10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140b45c10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140b439e0(HashMap_140b45c10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140b45880(HashMap_140b45c10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140b45c10(HashMap_140b45c10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140b439e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_140b45880(map);
    }
}
}   // namespace f4m_140b45c10

// @f4 0x140b45d00
namespace f4m_140b45d00 {
struct Uchar;  // uchar
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uchar, BSTArrayHeapAllocator>
struct UcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UcharArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 1  /* sizeof(uchar) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 1  /* sizeof(uchar) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140b45d00

// @f4 0x140b45dd0
namespace f4m_140b45dd0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140b45990(void* array, uint32_t index, uint32_t count);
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140b45dd0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b45dd0(BSTEventSink* sink) {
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
            FUN_140b45990(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b45dd0
