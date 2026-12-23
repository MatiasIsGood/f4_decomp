// src/f4staging/f4blk_1424a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1424a90a0
namespace f4m_1424a90a0 {
// Clears a hash map's buckets: runs the entry callback on every chained entry,
// releases its stored value, then frees the bucket block when asked to.
// src: reasoned name (hash map clear)

void FUN_1424abb20(void* object);
void FUN_1424aa0b0(void* owner, void* key, void** value);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b0f450(void*, int*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct MapEntry_1424a90a0 {
    void* key;                 // 0x00
    void* value;               // 0x08
    MapEntry_1424a90a0* next;  // 0x10
};

struct HashMap_1424a90a0 {
    uint32_t unk00;                // 0x00
    uint32_t count;                // 0x04
    uint32_t unk08;                // 0x08
    uint32_t unk0c;                // 0x0c
    uint32_t unk10;                // 0x10
    uint32_t unk14;                // 0x14
    void* allocator;               // 0x18
    MapEntry_1424a90a0* buckets;   // 0x20
};

int FUN_1424a90a0(HashMap_1424a90a0* map, void* owner, bool freeBuckets)
{
    MapEntry_1424a90a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1424aa0b0(owner, entry->key, &entry->value);
                    entry->next = 0;
                    FUN_1424abb20(entry->value);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            MapEntry_1424a90a0* released = map->buckets;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, released, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
    return map->count;
}
}   // namespace f4m_1424a90a0

// @f4 0x1424a9180
namespace f4m_1424a9180 {
struct RefObj_1424a9180 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_1424a53b0(RefObj_1424a9180* obj);
}

struct SmartPtr_1424a9180 {
    RefObj_1424a9180* ptr;

    __forceinline SmartPtr_1424a9180& operator=(const SmartPtr_1424a9180& other) {
        RefObj_1424a9180* old = ptr;
        RefObj_1424a9180* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1424a53b0(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1424a9180(const SmartPtr_1424a9180& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1424a9180 {
    uint64_t key;
    SmartPtr_1424a9180 value;
    ScatterEntry_1424a9180* next;

    ScatterEntry_1424a9180(const uint64_t& newKey, const SmartPtr_1424a9180& newValue, ScatterEntry_1424a9180* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1424a9180;
extern ScatterEntry_1424a9180* FUN_1424ab2e0(ScatterTable_1424a9180* table, ScatterEntry_1424a9180* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1424a9180 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424a9180* sentinel;

    bool SetAt(ScatterEntry_1424a9180* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1424a9180* value);
};

// src: PC_PDB_2019 0x1424a9180
bool ScatterTable_1424a9180::SetAt(ScatterEntry_1424a9180* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1424a9180* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424a9180* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1424a9180(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424a9180* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1424a9180* freeEntry = FUN_1424ab2e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1424a9180* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1424a9180(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424a9180), entry, sizeof(ScatterEntry_1424a9180));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1424a9180(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424a9180

// @f4 0x1424a9370
namespace f4m_1424a9370 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1424aba10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1424a9180(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1424a9370(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1424a9180(table, table->entries, keyHash, key, value, extra)) {
        FUN_1424aba10(table);
    }
}
}   // namespace f4m_1424a9370

// @f4 0x1424a9400
namespace f4m_1424a9400 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424a9400: construct the array allocator and base, then return it.
void* FUN_1424a9400(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424a9400

// @f4 0x1424a9420
namespace f4m_1424a9420 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424a9420: construct the array allocator and base, then return it.
void* FUN_1424a9420(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424a9420

// @f4 0x1424a9440
namespace f4m_1424a9440 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424a9440: construct the array allocator and base, then return it.
void* FUN_1424a9440(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424a9440

// @f4 0x1424a9460
namespace f4m_1424a9460 {
extern "C" void FUN_1424a9690(void* queue);
extern "C" char DAT_14302e378[];  // vtable of BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 0xBAA>

// The queue storage embedded in the object.  src: reasoned name
struct MessageQueue {
    char data[0x2c00];
};

// A static message queue that keeps a pointer to its own inline storage.
// src: reasoned name
struct StaticMessageQueue {
    void* vfptr;             // +0x00
    char pad08[0x78];        // +0x08
    MessageQueue queue;      // +0x80
    MessageQueue* pQueue;    // +0x2c80
};

// src: reasoned name
StaticMessageQueue* FUN_1424a9460(StaticMessageQueue* self)
{
    self->vfptr = DAT_14302e378;

    MessageQueue* queue = &self->queue;
    if (queue != NULL) {
        FUN_1424a9690(queue);
        self->pQueue = queue;
    } else {
        self->pQueue = NULL;
    }

    return self;
}
}   // namespace f4m_1424a9460

// @f4 0x1424a9530
namespace f4m_1424a9530 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1424a9530(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1424a9530

// @f4 0x1424a9670
namespace f4m_1424a9670 {
void FUN_1424a9690(void* apThis);

void* FUN_1424a9670(void* apThis)
{
	FUN_1424a9690(apThis);
	return apThis;
}
}   // namespace f4m_1424a9670

// @f4 0x1424a9690
namespace f4m_1424a9690 {
class NiAVObject;
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x1424a9690
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>,
    NiPointer<NiAVObject>,
    256,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 256; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_1424a9690

// @f4 0x1424a9860
namespace f4m_1424a9860 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x1000];
    uint32_t count1000;
    char unknown1004[0x7c];
    uint32_t count1080;
    char unknown1084[0x7c];
    uint32_t count1100;
    char unknown1104[0x7c];
    uint32_t count1180;

    Buffers* FUN_1424a9860();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_1424a9860()
{
    memset(data, 0, sizeof(data));
    count1000 = 0;
    count1100 = 0;
    count1080 = 0;
    count1180 = 0;
    return this;
}
}   // namespace f4m_1424a9860

// @f4 0x1424a9900
namespace f4m_1424a9900 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    uint8_t m74;
    int8_t m74_hi; // +0x74
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char DAT_14302e330[];
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int32_t);
void FUN_141b15980(void*);

void* FUN_1424a9900(Object* apArg1)
{
    FUN_141b15980(apArg1);
    apArg1->m0 = DAT_14302e330;
    Object2* __restrict sub = (Object2*)&apArg1->m50;
    sub->m0 = 0;
    apArg1->m58 = sub;
    apArg1->m60 = (CreateEventA(0, 0, 0, 0));
    (&apArg1->m68)[0] = (CreateEventA(0, 0 + 1, 0, 0));
    apArg1->m70 = 0;
    (&apArg1->m74)[0] = 0x0; apArg1->m74_hi = 0x0;
    return apArg1;
}
}   // namespace f4m_1424a9900

// @f4 0x1424a9970
namespace f4m_1424a9970 {
struct BSRayCastPath;  // BSRayCastPath
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSRayCastPath*, BSTArrayHeapAllocator>
struct BSRayCastPathPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424a9970();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSRayCastPathPtrArray::FUN_1424a9970()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424a9970

// @f4 0x1424a99b0
namespace f4m_1424a99b0 {
struct BSRayCastPathRequest;  // BSRayCastPathRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSRayCastPathRequest*, BSTArrayHeapAllocator>
struct BSRayCastPathRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424a99b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSRayCastPathRequestPtrArray::FUN_1424a99b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424a99b0

// @f4 0x1424a99f0
namespace f4m_1424a99f0 {
void FUN_1424abb20(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_1424a99f0(int64_t *argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_1424abb20((uint64_t)(*value1));
        value1 = value1 + 2;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1424a99f0

// @f4 0x1424a9c40
namespace f4m_1424a9c40 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_1424ab5f0(uint64_t, uint64_t);
void FUN_1424abb20(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_1424a9c40(int64_t argument1)

{
  uint64_t value1;
  int64_t value2;
  int value3;
  
  value2 = *(int64_t *)(argument1 + 0x20);
  if (value2 != 0) {
    value3 = *(int *)(argument1 + 4);
    while (value3 != 0) {
      value3 = value3 + -1;
      if (*(int64_t *)(value2 + 0x10) != 0) {
        FUN_1424ab5f0((uint64_t)(value2),(uint64_t)(value2 + 8));
        *(uint64_t *)(value2 + 0x10) = 0;
        FUN_1424abb20((uint64_t)(*(uint64_t *)(value2 + 8)));
      }
      value2 = value2 + 0x18;
    }
    value1 = *(uint64_t *)(argument1 + 0x20);
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 4) = 0;
    *(uint64_t *)(argument1 + 0x20) = 0;
    *(uint32_t *)(argument1 + 0xc) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 4) = 0;
  *(uint32_t *)(argument1 + 0xc) = 0;
  return;
}
}   // namespace f4m_1424a9c40

// @f4 0x1424a9d70
namespace f4m_1424a9d70 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_1424a53b0(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_1424a9d70(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1424a53b0(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1424a9d70

// @f4 0x1424a9dd0
namespace f4m_1424a9dd0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// Two hundred and fifty-six reference-counted pointers; FUN_1424a9dd0 releases them last to first.
struct PointerArray256_1424a9dd0
{
	NiPointer<NiRefObject> m_items[256];  // 000

	void FUN_1424a9dd0();
};

void PointerArray256_1424a9dd0::FUN_1424a9dd0()
{
	NiPointer<NiRefObject>* item = m_items + 256;
	for (int i = 255; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_1424a9dd0

// @f4 0x1424a9e40
namespace f4m_1424a9e40 {
extern "C" void* DAT_14302e330;
extern "C" void* DAT_142c17508;
extern "C" void FUN_141b159c0(void* self);

struct PathManagerServer_1424a9e40 {
    void* vtable;
    uint64_t unk08[11];
    void* handle60;
    void* handle68;
};

extern "C" void FUN_1424a9e40(PathManagerServer_1424a9e40* self)
{
    self->vtable = &DAT_14302e330;
    reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17508)(self->handle68);
    reinterpret_cast<void(__stdcall*)(void*)>(DAT_142c17508)(self->handle60);
    FUN_141b159c0(self);
}
}   // namespace f4m_1424a9e40

// @f4 0x1424a9e80
namespace f4m_1424a9e80 {
// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155
struct PathingTaskData : BSIntrusiveRefCounted
{
};

// src: PDB 1.10.155 (BSTSmartPointer<PathingTaskData, BSTSmartPointerIntrusiveRefCount>)
struct BSTSmartPointerPathingTaskData
{
    PathingTaskData* pPtr;
};

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void FUN_1424a53b0(PathingTaskData* apTaskData);
void FUN_141b0f450(void* apBuffer, unsigned int* apInitState);
void FUN_141b0f2e0(void* apBuffer, void* apMemory, bool abUnk);

// BSTSmartPointer<PathingTaskData,BSTSmartPointerIntrusiveRefCount>::operator=  // src: PDB 1.10.155
BSTSmartPointerPathingTaskData* FUN_1424a9e80(BSTSmartPointerPathingTaskData* self, const BSTSmartPointerPathingTaskData* aRhs)
{
    if (aRhs->pPtr != self->pPtr)
    {
        PathingTaskData* pNew = aRhs->pPtr;
        PathingTaskData* pOld = self->pPtr;
        if (pNew != NULL)
            _InterlockedIncrement((long*)&pNew->uiRefCount);
        self->pPtr = pNew;
        if (pOld != NULL && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
        {
            FUN_1424a53b0(pOld);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pOld, false);
        }
    }
    return self;
}
}   // namespace f4m_1424a9e80

// @f4 0x1424a9f00
namespace f4m_1424a9f00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_1424a53b0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void** FUN_1424a9f00(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            FUN_1424a53b0(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace f4m_1424a9f00
