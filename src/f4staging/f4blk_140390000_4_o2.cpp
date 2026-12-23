// src/f4staging/f4blk_140390000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x140394040
namespace f4m_140394040 {
// Reference-counted object whose release goes through the vtable's first slot.
struct RefObject
{
    virtual void Delete(uint32_t flags);

    uint8_t reserved08[0x28];   // 0x08 - 0x2F
    long refCount;              // +0x30
};

// One entry of the chained bucket array: key, referenced object, chain link.
struct HashEntry
{
    uint32_t key;               // +0x00
    uint32_t reserved04;        // +0x04
    RefObject* value;           // +0x08
    HashEntry* next;            // +0x10
};

// The owner of the bucket array.
struct HashTable
{
    uint32_t reserved00;        // +0x00
    uint32_t bucketCount;       // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t reserved0C;        // +0x0C
    HashEntry* lastEntry;       // +0x10
};

bool FUN_140394040(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, RefObject** out)
{
    HashEntry* found = 0;
    if (entries)
    {
        uint64_t index = (uint64_t)(table->bucketCount - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry)
        {
            if (entry->next)
            {
                uint32_t id = *key;
                do
                {
                    if (entry->key == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != table->lastEntry);
            }
        }
    }

    bool result = found != 0;
    if (result)
    {
        RefObject* value = found->value;
        RefObject* old = *out;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return result;
}
}   // namespace f4m_140394040

// @f4 0x1403940e0
namespace f4m_1403940e0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class Resource_1403940e0
{
public:
    virtual void* Delete(uint32_t flags);
    char pad08[0x28];
    long refCount;      // 0x30
};

struct Entry_1403940e0
{
    char pad0[8];
    Resource_1403940e0* value;  // 0x08
    uint64_t used;              // 0x10
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

typedef void (*Callback_1403940e0)(Entry_1403940e0*, Resource_1403940e0**);

struct Table_1403940e0
{
    char pad0[4];
    uint32_t count;             // 0x04
    uint32_t a;                 // 0x08
    uint32_t b;                 // 0x0c
    char pad10[0x10];
    Entry_1403940e0* entries;   // 0x20

    void FUN_1403940e0(Callback_1403940e0 callback, bool freeEntries);
};

void Table_1403940e0::FUN_1403940e0(Callback_1403940e0 callback, bool freeEntries)
{
    Entry_1403940e0* e = entries;
    if (e) {
        uint32_t n = count;
        if (n) {
            do {
                --n;
                if (e->used != 0) {
                    callback(e, &e->value);
                    Resource_1403940e0* r = e->value;
                    e->used = 0;
                    if (r && AtomicDecrement(&r->refCount) == 0)
                        r->Delete(1);
                }
                ++e;
            } while (n != 0);
        }
        if (freeEntries) {
            Entry_1403940e0* p = entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    a = count;
    b = count;
}
}   // namespace f4m_1403940e0

// @f4 0x1403941c0
#pragma push_macro("IOManager_1403941c0")
#pragma push_macro("IOTask_1403941c0")
#pragma push_macro("MemoryManager_1403941c0")
namespace f4m_1403941c0 {
// addr: 0x1403941c0
// src: public symbol name, PC_PDB_2019 0x1403941c0

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

#define MemoryManager_1403941c0 MemoryManager
#define IOManager_1403941c0 IOManager
#define IOTask_1403941c0 IOTask

class IOTask_1403941c0;
class IOManager_1403941c0;

class MemoryManager_1403941c0
{
public:
    static MemoryManager_1403941c0& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager_1403941c0*)DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class IOManager_1403941c0
{
public:
    void CancelTask(IOTask_1403941c0* apTask, void* apUserData);
};

class IOTask_1403941c0
{
public:
    virtual ~IOTask_1403941c0();
    unsigned char auc08[0x28];
    volatile long iRefCount;
};

extern IOManager_1403941c0* DAT_145fff088;

class CellLoaderTask_1403941c0 : public IOTask_1403941c0
{
};

template <class T>
class NiPointer_1403941c0
{
public:
    ~NiPointer_1403941c0()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long ref = _InterlockedDecrement(&pObject->iRefCount);
            if (ref == 0)
                delete pObject;
        }
    }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

struct BSTScatterTableEntry_1403941c0
{
    unsigned int uiKey;
    NiPointer_1403941c0<CellLoaderTask_1403941c0> spTask;
    BSTScatterTableEntry_1403941c0* pNext;
};

struct CancelFunctor_1403941c0
{
    void operator()(const unsigned int& auiKey, NiPointer_1403941c0<CellLoaderTask_1403941c0>& aspTask) const
    {
        DAT_145fff088->CancelTask(aspTask, 0);
    }
};

struct CellLoaderTaskMap_1403941c0
{
    unsigned char auc00[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry_1403941c0* pSentinel;
    unsigned __int64 uiAllocSize;
    BSTScatterTableEntry_1403941c0* pTable;

    void FUN_1403941c0(CancelFunctor_1403941c0& aFunctor, bool abFreeMemory);
};

void CellLoaderTaskMap_1403941c0::FUN_1403941c0(CancelFunctor_1403941c0& aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        BSTScatterTableEntry_1403941c0* pEntry = pTable;
        for (unsigned int i = uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                aFunctor(pEntry->uiKey, pEntry->spTask);
                pEntry->pNext = 0;
                pEntry->~BSTScatterTableEntry_1403941c0();
            }
            ++pEntry;
        }
        if (abFreeMemory)
        {
            pEntry = pTable;
            MemoryManager_1403941c0::GetSingleton().Deallocate(pEntry, false);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_1403941c0
#pragma pop_macro("IOManager_1403941c0")
#pragma pop_macro("IOTask_1403941c0")
#pragma pop_macro("MemoryManager_1403941c0")

// @f4 0x140394290
namespace f4m_140394290 {
struct RefTarget {
    virtual ~RefTarget() = 0;
    uint8_t pad08[0x28];
    volatile long refCount;
};
struct SmartVal {
    RefTarget* ptr;
    __forceinline SmartVal(const SmartVal& o) {
        ptr = o.ptr;
        RefTarget* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    __forceinline SmartVal& operator=(const SmartVal& o) {
        RefTarget* op = ptr;
        RefTarget* np = o.ptr;
        if (op != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
typedef uint32_t ScatterKey;
typedef SmartVal ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_1403955a0(void* table, ScatterEntry* entries);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140394290
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = FUN_1403955a0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140394290

// @f4 0x140394460
namespace f4m_140394460 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140394290(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1403958f0(Object* object);

// Retries an operation until it succeeds.
void FUN_140394460(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140394290(object, object->field_20, value, id, arg, extra))
        FUN_1403958f0(object);
}
}   // namespace f4m_140394460

// @f4 0x140394510
namespace f4m_140394510 {
void FUN_140394650(void* apThis);

void* FUN_140394510(void* apThis)
{
	FUN_140394650(apThis);
	return apThis;
}
}   // namespace f4m_140394510

// @f4 0x140394550
namespace f4m_140394550 {
void FUN_140394650(void*);

void* FUN_140394550(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140394650(ptr);
    return apArg1;
}
}   // namespace f4m_140394550

// @f4 0x140394590
namespace f4m_140394590 {
void FUN_140394650(void*);

void* FUN_140394590(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140394650(ptr);
    return apArg1;
}
}   // namespace f4m_140394590

// @f4 0x1403945d0
namespace f4m_1403945d0 {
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

void* FUN_1403945d0(void* apArg1)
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
}   // namespace f4m_1403945d0

// @f4 0x140394610
namespace f4m_140394610 {
void FUN_140394650(void* apThis);

void* FUN_140394610(void* apThis)
{
	FUN_140394650(apThis);
	return apThis;
}
}   // namespace f4m_140394610

// @f4 0x140394650
namespace f4m_140394650 {
extern char DAT_1436e92f4;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_140394650(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436e92f4;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140394650

// @f4 0x140394940
namespace f4m_140394940 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);
struct RefObj_140394940 {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis(1);
        return r;
    }
};
struct SmartPtr_140394940 {
    RefObj_140394940* ptr;
    ~SmartPtr_140394940() { if (ptr) ptr->DecRef(); }
};
struct Page_140394940 { SmartPtr_140394940 items[64]; Page_140394940* next; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct ChunkQueue_140394940 {
    uint64_t unk00; Page_140394940* head; Page_140394940** tailNext; Page_140394940* tail;
    Page_140394940* freeList; SmartPtr_140394940* headPtr; SmartPtr_140394940* curItem; uint32_t count;
    void PopFront() {
        Page_140394940* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, head); head = next;
    }
    ~ChunkQueue_140394940();
};
ChunkQueue_140394940::~ChunkQueue_140394940() {
    while (count != 0) { curItem->~SmartPtr_140394940(); ++curItem; if (curItem >= &head->items[64]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_140394940* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_140394940

// @f4 0x140394a80
namespace f4m_140394a80 {
struct OwnedObject;

struct RefObject_140394a80
{
    virtual void unk00(int flags) = 0;
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    long refCount;                   
};

struct MapEntry_140394a80
{
    uint64_t unk00;                  
    RefObject_140394a80* value;      
    MapEntry_140394a80* next;        
};

struct HashMap_140394a80
{
    uint32_t unk00;                  
    uint32_t count;                  
    uint32_t unk08;                  
    uint32_t unk0c;                  
    uint32_t unk10;                  
    uint32_t unk14;                  
    void* allocator;                 
    MapEntry_140394a80* buckets;     
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140395730(MapEntry_140394a80* entry, RefObject_140394a80** value);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

void FUN_140394a80(HashMap_140394a80* map)
{
    MapEntry_140394a80* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_140395730(entry, &entry->value);
                    RefObject_140394a80* value = entry->value;
                    entry->next = 0;
                    if (value != 0) {
                        long count0 = _InterlockedDecrement(&value->refCount);
                        if (count0 == 0)
                            value->unk00(1);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = map->buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), &DAT_1438cce00);
        FUN_141b0f2e0((uint64_t*)(reinterpret_cast<uint8_t*>(&DAT_1438cc980)), (OwnedObject*)block, false);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_140394a80

// @f4 0x140394c20
namespace f4m_140394c20 {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// A dword, a pointer to such an object and a word; FUN_140394c20 copies another one into it (the copy assignment).
struct PointerRecordeaee0_140394c20
{
	unsigned int                  m_key;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_value;   // 10

	PointerRecordeaee0_140394c20& FUN_140394c20(const PointerRecordeaee0_140394c20& a_other);
};

PointerRecordeaee0_140394c20& PointerRecordeaee0_140394c20::FUN_140394c20(const PointerRecordeaee0_140394c20& a_other)
{
	m_key = a_other.m_key;
	RefObjectCountAt30* old = m_object.m_object;
	RefObjectCountAt30* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace f4m_140394c20

// @f4 0x140394c80
namespace f4m_140394c80 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140394c80(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140394c80

// @f4 0x140394cc0
namespace f4m_140394cc0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** FUN_140394cc0(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140394cc0

// @f4 0x140394de0
namespace f4m_140394de0 {
// Reference-counted object: vtable pointer, payload, then the count.
struct RefObject
{
    virtual void Release(int flags) = 0;

    char pad08[0x28];
    long refCount;              // 0x30
};

// Replaces the object a handle points at, keeping the reference counts right.
bool FUN_140394de0(RefObject*** handle, void* unusedTag, RefObject** source)
{
    RefObject** slot = *handle;
    RefObject* previous = *slot;
    RefObject* incoming = *source;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }

    return true;
}
}   // namespace f4m_140394de0

// @f4 0x140394e30
namespace f4m_140394e30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// A shared object: its reference count is at 0x30 and its first virtual function destroys it.
class SharedObject {
public:
    virtual void Destroy(uint32_t flags);

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
};

// A counted reference to a shared object.
struct SharedPointer {
    ~SharedPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    SharedObject* object;
};

struct Holder {
    ~Holder() { unk10 = 0; }

    Holder* FUN_140394e30(uint32_t flags);

    void* unk00;
    SharedPointer shared;
    void* unk10;
};

// Destroys the holder and, when bit 0 of `flags` is set, frees its memory; returns the holder's address.
Holder* Holder::FUN_140394e30(uint32_t flags)
{
    this->~Holder();
    if (flags & 1) {
        FUN_141b0f2e0(GetMemoryManager(), this, false);
    }
    return this;
}
}   // namespace f4m_140394e30

// @f4 0x140394eb0
namespace f4m_140394eb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140394eb0(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140394eb0

// @f4 0x140394f20
namespace f4m_140394f20 {
extern "C" void* DAT_142c846f8;
extern "C" void FUN_141ca4c30(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct CellLoaderTask_140394f20 {
    void* vtable;
    uint64_t unk08[12];
    void* unk68;
};

struct RefCounted_140394f20 {
    void** vtable;
    uint64_t unk08[5];
    volatile long refCount;
};

extern "C" CellLoaderTask_140394f20* FUN_140394f20(CellLoaderTask_140394f20* self, int flags)
{
    self->vtable = &DAT_142c846f8;
    RefCounted_140394f20* ref = static_cast<RefCounted_140394f20*>(self->unk68);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(void*, int);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(ref->vtable[0]);
            fn(ref, 1);
        }
    }
    FUN_141ca4c30(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140394f20

// @f4 0x140394fa0
namespace f4m_140394fa0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
};
void FUN_140393240(Object* apThis);
void FUN_140394a80(void* apThis);

Object* FUN_140394fa0(Object* apThis, unsigned int auiFlags)
{
	FUN_140393240(apThis);
	FUN_140394a80(&apThis->k10);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140394fa0
