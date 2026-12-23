// src/f4staging/f4blk_142530000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1425321d0
namespace f4m_1425321d0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1425321d0: construct the array allocator and base, then return it.
void* FUN_1425321d0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1425321d0

// @f4 0x142532240
namespace f4m_142532240 {
void FUN_1425325e0(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_142532240(void* apArg1)
{
    FUN_1425325e0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_142532240

// @f4 0x142532270
namespace f4m_142532270 {
struct ResourceDescriptor;
void FUN_142563e80(ResourceDescriptor* entry);

struct ResourceDescriptorArray
{
    uint32_t capacityAndStorage;
    union
    {
        unsigned char inlineStorage[4 * 0xa8];
        unsigned char* heapStorage;
    };
    uint32_t count;

    unsigned char* Data()
    {
        return (capacityAndStorage >> 31) ? inlineStorage : heapStorage;
    }
};

void FUN_141b11be0(ResourceDescriptorArray* array);
void FUN_141b10fc0(uint32_t* count);

void FUN_142532270(ResourceDescriptorArray* array)
{
    if (array->Data())
    {
        uint32_t count = array->count;
        unsigned char* entry = array->Data();
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                FUN_142563e80(reinterpret_cast<ResourceDescriptor*>(entry));
                entry += 0xa8;
            } while (--remaining != 0);
        }
        FUN_141b11be0(array);
        array->count = 0;
    }
    return FUN_141b10fc0(&array->count);
}
}   // namespace f4m_142532270

// @f4 0x142532340
namespace f4m_142532340 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1424891c0(char*);
void FUN_142532270(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_142532340(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1424891c0((value1 + 0x2c0));
            FUN_142532270((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_142532340

// @f4 0x1425323b0
namespace f4m_1425323b0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x2c0.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x2b7];
    Second second;

    void FUN_1425323b0();
};

void FUN_1424891c0(Second* second);
void FUN_142532270(First* first);

// Tears the members down, last first.
void Owner::FUN_1425323b0()
{
    FUN_1424891c0(&second);
    FUN_142532270(&first);
}
}   // namespace f4m_1425323b0

// @f4 0x142532400
namespace f4m_142532400 {
// A reference-counted engine object.  The count lives at +0; two subobjects at +0x08 and +0x2c0 are
// torn down when the count reaches zero.  src: reasoned name (layout from the call sites).
struct RefObject {
    long refCount;                 // +0x00
    char pad04[4];                 // +0x04
    char subObject08[0x2b8];       // +0x08 .. +0x2bf
    char subObject2c0[0x40];       // +0x2c0
};

// An owner that holds a pointer to the reference-counted object.  src: reasoned name.
struct Owner {
    RefObject* object;             // +0x00
};

extern "C" void FUN_1424891c0(void* subObject);
extern "C" void FUN_142532270(void* subObject);
extern "C" void FUN_141b0f450(void* manager, void* state);
extern "C" void FUN_141b0f2e0(void* manager, void* object, int flags);
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

// Hand an object back to the global pool, making sure the pool is primed first.  src: call site.
static void ReleaseToPool(void* object)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
}

// Release the held reference; the flag requests that the owner be released as well.  src: reasoned name.
Owner* FUN_142532400(Owner* self, int flags)
{
    RefObject* object = self->object;
    if (object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            FUN_1424891c0(&object->subObject2c0);
            FUN_142532270(&object->subObject08);
            ReleaseToPool(object);
        }
    }
    if (flags & 1)
        ReleaseToPool(self);
    return self;
}
}   // namespace f4m_142532400

// @f4 0x1425324b0
namespace f4m_1425324b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x2b8];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member2c0 k2c0;
};
void FUN_1424891c0(void* apThis);
void FUN_142532270(void* apThis);

Object* FUN_1425324b0(Object* apThis, unsigned int auiFlags)
{
	FUN_1424891c0(&apThis->k2c0);
	FUN_142532270(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1425324b0

// @f4 0x142532530
namespace f4m_142532530 {
struct RefCounted_142532530
{
    volatile long refCount;         // 0x00
};

struct SmartPointer_142532530
{
    SmartPointer_142532530(const SmartPointer_142532530& other)
    {
        pointer = other.pointer;
        RefCounted_142532530* p = other.pointer;
        if (p)
            _InterlockedIncrement(&p->refCount);
    }

    RefCounted_142532530* pointer;
};

struct PointerArray_142532530
{
    uint32_t FUN_142532530(const SmartPointer_142532530* item);

    SmartPointer_142532530* data;   // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10
};

uint32_t PointerArray_142532530::FUN_142532530(const SmartPointer_142532530* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t index = base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        SmartPointer_142532530* slot = &data[index];
        if (slot)
            new (slot) SmartPointer_142532530(*item);
    }
    return index;
}
}   // namespace f4m_142532530

// @f4 0x1425325a0
namespace f4m_1425325a0 {
struct BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNavmeshBoundsBuildObstacleOperationBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NavmeshBoundsBuildObstacleOperation,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_1425325a0

// @f4 0x1425325e0
namespace f4m_1425325e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x2b7];
    unsigned char m2c0; // +0x2c0
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b111f0(Object*);
void* FUN_1424891c0(void*);
void* FUN_142532270(void*);

void FUN_1425325e0(Object* apArg1, unsigned char apArg2)
{
    Object2* value13 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value11 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value10;
            do
            {
                value10 = cur->m0;
                if (cur->m0 != 0)
                {
                    Object3* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m0) == 0)
                    {
                        FUN_1424891c0(&value5->m2c0);
                        FUN_142532270(&value5->m8);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(DAT_1438cc980, value5, 0);
                    }
                    value10 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value13 = value11;
    }
}
}   // namespace f4m_1425325e0

// @f4 0x1425326a0
namespace f4m_1425326a0 {
// A 0xA8-byte item of the array.
struct Item {
    uint64_t unk00;
};

void FUN_142563e80(Item* item);

// The block of a small array: up to four items live inside it, more go to the heap.  src: modding community (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        Item* heap;
        char inlineItems[4 * 0xA8];
    };

    Item* GetData() { return local ? reinterpret_cast<Item*>(inlineItems) : heap; }
};

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b11be0(SmallArray* array);

// Destroys every item; frees the heap block too when release is set.
void FUN_1425326a0(SmallArray* array, bool release) {
    if (array->allocator.GetData()) {
        uint32_t count = array->base.size;
        Item* item = array->allocator.GetData();
        for (uint32_t i = 0; i < count; ++i) {
            FUN_142563e80(item);
            item = reinterpret_cast<Item*>(reinterpret_cast<char*>(item) + 0xA8);
        }
        if (release) {
            FUN_141b11be0(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1425326a0

// @f4 0x1425327d0
namespace f4m_1425327d0 {
class VelocityObstacle {
public:
    class ObstaclePolygon;
};
extern void FUN_142563e80(VelocityObstacle::ObstaclePolygon* polygon);

class VelocityObstacle::ObstaclePolygon {
public:
    ~ObstaclePolygon() { FUN_142563e80(this); }
private:
    unsigned char polygonData[168];
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1425327d0
void BSTArray<VelocityObstacle::ObstaclePolygon, BSTSmallArrayHeapAllocator<672> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    VelocityObstacle::ObstaclePolygon* elements = static_cast<VelocityObstacle::ObstaclePolygon*>(GetData()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        elements[i].~ObstaclePolygon();
}
}   // namespace f4m_1425327d0

// @f4 0x142532820
namespace f4m_142532820 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_142532820(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_142532820

// @f4 0x142532870
namespace f4m_142532870 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ShapeCache;
struct ShapeList;
void FUN_1424891c0(ShapeCache* cache);
void FUN_142532270(ShapeList* list);

struct SharedShape {
    volatile long refCount;
    uint32_t unk04;
    uint8_t list[0x2b8];
    uint8_t cache[8];
};

// Drops a reference, destroying and freeing the shape on the last one.
void FUN_142532870(SharedShape* shape) {
    if (shape && _InterlockedDecrement(&shape->refCount) == 0) {
        FUN_1424891c0(reinterpret_cast<ShapeCache*>(shape->cache));
        FUN_142532270(reinterpret_cast<ShapeList*>(shape->list));
        GetMemoryManager()->Deallocate(shape, false);
    }
}
}   // namespace f4m_142532870

// @f4 0x1425329c0
namespace f4m_1425329c0 {
void FUN_141b10fd0(BSTArrayHeapAllocator*) throw();
void FUN_141b10d00(BSTArrayBase*) throw();
extern char DAT_1438a7b38[];            // "deadbeef" sentinel entry

struct ZeroSpinLock : BSSpinLock {
    ZeroSpinLock() throw() { owningThread = 0; lockCount = 0; }
};

struct EventSinkArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    EventSinkArray() throw() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&count);
    }
};

struct BSPathEvent;

template<class Event> struct BSTEventSource {
    ZeroSpinLock lock;
    EventSinkArray registeredSinks;
    EventSinkArray pendingAdditions;
    EventSinkArray pendingRemovals;
    bool sending;
    BSTEventSource() throw() : sending(false) {}
};

class BSPathEventManager;
extern BSPathEventManager* DAT_145aa4700;       // BSPathEventManager::pinstanceS

struct BSTSingletonSDM_BSPathEventManager {
    char pad;
    BSTSingletonSDM_BSPathEventManager() throw();
};

// BSTHashMap<BSPathingRequest const*, BSTArray<unsigned int>*, BSTDefaultScatterTable>
struct PathingCallbackTable {
    PathingCallbackTable() throw() : tableA(0), tableB(0), tableC(0), tableEntries(DAT_1438a7b38), tableTail(0) {}
    char pad68[0xc];
    uint32_t tableA;                    // 0x74
    uint32_t tableB;                    // 0x78
    uint32_t tableC;                    // 0x7c
    void* tableEntries;                 // 0x80
    char pad88[8];
    void* tableTail;                    // 0x90
};

class BSPathEventManager : public BSTSingletonSDM_BSPathEventManager, public BSTEventSource<BSPathEvent>
{
public:
    BSPathEventManager() throw();
    virtual ~BSPathEventManager();

    PathingCallbackTable PathingCallbacks;      // 0x68
    uint32_t uiNextUniqueID;            // 0x98
};

inline BSTSingletonSDM_BSPathEventManager::BSTSingletonSDM_BSPathEventManager() throw()
{
    DAT_145aa4700 = static_cast<BSPathEventManager*>(this);
}

// src: PC_PDB_2019 0x1425329c0
BSPathEventManager::BSPathEventManager() throw()
    : uiNextUniqueID(0)
{
}
}   // namespace f4m_1425329c0

// @f4 0x142532d60
namespace f4m_142532d60 {
class MemoryManager;
class BSPathingRequest;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b10830(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void FUN_141b10fc0(BSTArrayBase* self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* self) throw();

struct BSPathEvent {
  unsigned int uiID;
  bool bResult;
};

template <class T> class BSTEventSource {
public:
  void Notify(const T& arEvent) throw();
  char data[0x58];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray() throw() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  static void operator delete(void* p) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), p, false);
  }
};

template <class K, class V> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry* next;
};

template <class K, class V> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<K, V> Entry;
  char policy[8];
  unsigned traits, capacity, freeCount, lastFree;
  Entry* sentinel;
  void* allocator;
  Entry* entries;
  static unsigned Hash(const K& key) throw() {
    unsigned hash;
    FUN_141b10830(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
    return hash;
  }
  __forceinline Entry* Find(const K& key) const throw() {
    unsigned hash = Hash(key);
    Entry* found = 0;
    if (entries) {
      Entry* entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const K& key, V& value) const throw() {
    Entry* entry = Find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool Remove(const K& key) throw() {
    unsigned hash = Hash(key);
    if (!entries)
      return false;
    Entry* entry = entries + (hash & (capacity - 1));
    if (!entry->next)
      return false;
    Entry* prev = 0;
    do {
      if (entry->key == key) {
        Entry* next = entry->next;
        if (next == sentinel) {
          if (prev)
            prev->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
          next->next = 0;
        }
        ++freeCount;
        return true;
      }
      prev = entry;
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

class BSPathEventManager {
public:
  typedef BSTArray<unsigned int, BSTArrayHeapAllocator> CallbackArray;
  void TriggerEvents(const BSPathingRequest* apRequest, bool abResult);

  char vtableAndSingleton[0x10];
  BSTEventSource<BSPathEvent> source;
  BSTScatterTable<const BSPathingRequest*, CallbackArray*> PathingCallbacks;
  unsigned int uiNextUniqueID;
};

// src: PC_PDB_2019 0x142532d60
void BSPathEventManager::TriggerEvents(const BSPathingRequest* apRequest, bool abResult)
{
  if (apRequest) {
    CallbackArray* pcallbacks;
    if (PathingCallbacks.GetAt(apRequest, pcallbacks)) {
      if (pcallbacks) {
        BSPathEvent theEvent;
        theEvent.bResult = abResult;
        for (unsigned int i = 0; i < pcallbacks->size; ++i) {
          theEvent.uiID = static_cast<unsigned int*>(pcallbacks->data)[i];
          source.Notify(theEvent);
        }
        delete pcallbacks;
      }
      PathingCallbacks.Remove(apRequest);
    }
  }
}
}   // namespace f4m_142532d60

// @f4 0x142532f60
namespace f4m_142532f60 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_142532f60: hash a 64-bit value with the supplied seed.
uint32_t FUN_142532f60(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_142532f60

// @f4 0x142532f80
namespace f4m_142532f80 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_142532f80(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_142532f80

// @f4 0x142532fe0
namespace f4m_142532fe0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_142532fe0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_142532fe0
