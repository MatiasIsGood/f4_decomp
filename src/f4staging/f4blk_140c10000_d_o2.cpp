// src/f4staging/f4blk_140c10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x140c1d0c0
namespace f4m_140c1d0c0 {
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
void FUN_140c1bef0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140c1d0c0(ObjectLists* lists, ListedObject* object)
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
            FUN_140c1bef0(&active, index, 1);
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
}   // namespace f4m_140c1d0c0

// @f4 0x140c1d260
namespace f4m_140c1d260 {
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
void FUN_1401a53b0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140c1d260(ObjectLists* lists, ListedObject* object)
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
            FUN_1401a53b0(&active, index, 1);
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
}   // namespace f4m_140c1d260

// @f4 0x140c1d400
namespace f4m_140c1d400 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140574250(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    void FUN_140c1d400(BSTEventSink* sink);
};

void BSTEventSource::FUN_140c1d400(BSTEventSink* sink) {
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
            FUN_140574250(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c1d400

// @f4 0x140c1d5a0
namespace f4m_140c1d5a0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140c1bf50(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    void FUN_140c1d5a0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140c1d5a0(BSTEventSink* sink) {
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
            FUN_140c1bf50(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c1d5a0

// @f4 0x140c1db40
namespace f4m_140c1db40 {
typedef uint64_t code_t(...);


extern uint64_t DAT_143784744;
extern uint64_t PTR_FUN_142d2ab08;
extern uint64_t PTR_FUN_142d2ab30;
uint64_t * FUN_140c05010(void);

uint64_t * FUN_140c1db40(uint64_t *a1,uint64_t a2,uint64_t a3)
{
  FUN_140c05010();
  *(0x14 + a1) = a3;
  *a1 = (uint64_t)(&PTR_FUN_142d2ab08);
  a1[0x13] = (uint64_t)(&PTR_FUN_142d2ab30);
  *(uint64_t *)((int64_t)a1 + 0xb4) = 0;
  a1[0x18] = (uint64_t)(&DAT_143784744);
  *(uint32_t *)((int64_t)a1 + 0xbc) = 0;
  a1[0x1a] = 0;
  return a1;
}
}   // namespace f4m_140c1db40

// @f4 0x140c1dbb0
namespace f4m_140c1dbb0 {
struct PipboyLogData;
struct Object2;
struct Object3;

struct PipboyLogData
{
    uint8_t pad0[0x98];
    unsigned char m98;
    uint8_t pad99[0x7];
    void* ma0;
    uint8_t pada8[0xc];
    int mb4;
    int mb8;
    int mbc;
    uint8_t padc0[0x10];
    void* md0;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object3
{
    int m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern int DAT_1438cce00;
extern int DAT_142d2a9d0;
extern unsigned char DAT_142d2aaf8[];
extern uint64_t DAT_1436db000[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145a69500[];
extern unsigned char DAT_145a69508[];
void* FUN_1401e1500(void*);
void* FUN_140437910(void*);
void* FUN_140c04160(void*, void*);
void* FUN_140c04300(void*);
void* FUN_140c045c0(void*, void*);
void* FUN_140c09ff0(void*, void*);
void* FUN_140c156a0(void*, void*, void*);
void* FUN_140c312d0(void*, void*);
void* FUN_140c31a60(void*, void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void FUN_140c1dbb0(PipboyLogData* apThis)
{
    StackObj20 tmp;
    void* result;
    void* result2;
    void* value4;
    int value5;
    Object2* cur;
    int cur2;
    void* result3;
    void* result4;
    void* value10;
    int value13;
    int64_t count;
    Object3* cur4;
    void* value16;
    void* result5;
    void* result6;
    void* value22;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* value28;
    void* result12;
    void* result13;
    void* result14;
    void* value;
    if (apThis != 0)
    {
        value = &apThis->m98;
    }
    else
    {
        value = 0;
    }
    result = FUN_140437910(value);
    result2 = FUN_140c04300(apThis->ma0);
    Object2* value11;
    if (apThis->md0 != 0)
    {
        if (apThis->mb4 == 0)
        {
            goto L_91;
        }
        value4 = apThis->md0;
        value5 = apThis->mb4;
        cur = (Object2*)value4;
        cur2 = value5;
        do
        {
            cur2 = cur2 - 1;
            if (cur->m10 != 0)
            {
                result3 = FUN_140c09ff0(cur, (uint8_t*)cur + 8);
                cur->m10 = 0;
                result4 = FUN_141b41e60(cur);
            }
            cur = (Object2*)((uint8_t*)cur + 0x18);
        } while (cur2 != 0);
        value11 = cur;
    }
    else
    {
        value10 = apThis->md0;
        apThis->mb4 = 0;
        value11 = (Object2*)value10;
    }
L_91:
    value13 = apThis->mb4;
    cur4 = (Object3*)&DAT_142d2a9d0;
    count = 5;
    apThis->mb8 = value13;
    apThis->mbc = value13;
    do
    {
        value16 = apThis->ma0;
        if (DAT_1438cce00 != 2)
        {
            result5 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result6 = FUN_141b0efd0(DAT_1438cc980, 0x98, 0, 0);
        if (result6 != 0)
        {
            result7 = FUN_140c312d0(result6, value16);
            value22 = result7;
        }
        else
        {
            value22 = 0;
        }
        result8 = FUN_140c045c0(value16, value22);
        result9 = FUN_140c156a0(value22, DAT_145a69500, (void*)DAT_1436db000[cur4->m0]);
        if (DAT_1438cce00 != 2)
        {
            result10 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result11 = FUN_141b0efd0(DAT_1438cc980, 0x80, 0, 0);
        if (result11 != 0)
        {
            result12 = FUN_140c04160(result11, value22);
            value28 = result12;
        }
        else
        {
            value28 = 0;
        }
        result13 = FUN_140c31a60(value22, DAT_145a69508, value28);
        cur4 = (Object3*)((uint8_t*)cur4 + 4);
        count = count - 1;
    } while (count != 0);
    tmp.m8 = apThis;
    tmp.m0 = DAT_142d2aaf8;
    result14 = FUN_1401e1500(&tmp);
}
}   // namespace f4m_140c1dbb0

// @f4 0x140c1dd90
namespace f4m_140c1dd90 {
// A pooled, case-insensitive game string.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct LogValue;
struct LogEntry {
    BSFixedString key;
    uint64_t value;
    LogEntry* next;
};

void FUN_140c04300(LogValue* root);
void FUN_140c09ff0(LogEntry* entry, uint64_t* value);

struct PipboyLogData {
    void FUN_140c1dd90();

    uint8_t unk00[0xa0];
    LogValue* root;
    uint8_t unka8[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unkc0;
    uint64_t unkc8;
    LogEntry* entries;
};

// Releases the value tree and clears the log map.
void PipboyLogData::FUN_140c1dd90() {
    FUN_140c04300(root);
    LogEntry* entry = entries;
    if (entry) {
        for (uint32_t remaining = capacity; remaining; ++entry) {
            --remaining;
            if (entry->next) {
                FUN_140c09ff0(entry, &entry->value);
                entry->next = 0;
                entry->key.~BSFixedString();
            }
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace f4m_140c1dd90

// @f4 0x140c1de30
namespace f4m_140c1de30 {
uint32_t FUN_140437940(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c1de30(char* arg0)
{
    if (arg0 != 0) {
        return FUN_140437940((arg0 + 0x98));
    }
    return FUN_140437940(arg0);
}
}   // namespace f4m_140c1de30

// @f4 0x140c1de50
namespace f4m_140c1de50 {
void FUN_140c1dee0(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c1de50(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    FUN_140c1dee0((arg0 - 0x98), arg1, value1);
    return 0;
}
}   // namespace f4m_140c1de50

// @f4 0x140c1dee0
namespace f4m_140c1dee0 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

template <class T>
class PipboyPrimitiveValue {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void OnValueChanged();
    uint64_t pad08[2];
    T value;
};

class PipboyObject {
public:
    template <class T>
    T* GetMember(BSFixedString const& name);
};

extern "C" const BSFixedString DAT_145a69520;

class PipboyArray;

struct StatEntry {
    void* key;
    PipboyObject* value;
    StatEntry* next;
};

struct StatHashMap {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    StatEntry* pSentinel;
    uint64_t pad20;
    StatEntry* pEntries;

    __forceinline StatEntry* FindEntry(BSFixedString const& arId) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)arId.pData, 0);
        if (!pEntries) return 0;
        StatEntry* entry = &pEntries[crc & (uiSize - 1)];
        if (!entry || !entry->next) return 0;
        
        StatEntry* res = 0;
        do {
            if (entry->key == arId.pData) { res = entry; break; }
            entry = entry->next;
        } while (entry && entry != pSentinel);
        return res;
    }
};

class PipboyDataGroup {
public:
    char pad00[152];
};

template <class T>
class BSTEventSink {
public:
    char pad00[8];
};

class TESTrackedStatsEvent;

class PipboyLogData : public PipboyDataGroup, public BSTEventSink<TESTrackedStatsEvent> {
public:
    PipboyArray& rStatTypeArray;
    StatHashMap StatMap;

private:
    void UpdateStat(BSFixedString const& arId, int aiValue);
};

// src: PC_PDB_2019 0x140c1dee0
void PipboyLogData::UpdateStat(BSFixedString const& arId, int aiValue) {
    StatEntry* entry = StatMap.FindEntry(arId);
    if (entry && entry->value) {
        PipboyPrimitiveValue<int>* pVal = entry->value->GetMember<PipboyPrimitiveValue<int> >(DAT_145a69520);
        if (pVal->value != aiValue) {
            pVal->value = aiValue;
            pVal->OnValueChanged();
        }
    }
}
}   // namespace f4m_140c1dee0

// @f4 0x140c1dfd0
namespace f4m_140c1dfd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c1dfd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c1dfd0
