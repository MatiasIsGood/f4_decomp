// src/f4staging/f4blk_141cb0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <emmintrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x141cbc080
namespace f4m_141cbc080 {
class DispatchInterface141cbc080_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141cbc080(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141cbc080_21*>(value2)->Invoke();
    return;
}
}   // namespace f4m_141cbc080

// @f4 0x141cbc1f0
namespace f4m_141cbc1f0 {
struct BSCompoundFrustum;

struct Map
{
    uint8_t pad0[0x20];
    void* entries;
};

void FUN_141b10830(void*, uint64_t, int);
void FUN_141b109b0(void*);
__declspec(noalias) void FUN_141b10c00(void* __restrict);
unsigned char FUN_141cbdbb0(void*, void*, int, void*, void*, void*);
void FUN_141cbe850(void*);
extern void* DAT_146098c08;

class BSPortalGraphEntry
{
public:
    void AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum);
};

void BSPortalGraphEntry::AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum)
{
    {
        uint32_t crc;
        uint8_t scratch;
    uint64_t space = (uint64_t)(uintptr_t)apSpace;
    FUN_141b109b0(&DAT_146098c08);
    Map* map = (Map*)((uint8_t*)this + 0x40);
    FUN_141b10830(&crc, space, 0);
    uint32_t hash = crc;
    void* entries = map->entries;
    if (!FUN_141cbdbb0(map, entries, hash, &apSpace, &apCompoundFrustum, &scratch))
    {
        do
        {
            FUN_141cbe850(map);
        } while (!FUN_141cbdbb0(map, map->entries, hash, &apSpace, &apCompoundFrustum, &scratch));
    }
    }
    return FUN_141b10c00(&DAT_146098c08);
}
}   // namespace f4m_141cbc1f0

// @f4 0x141cbc2b0
namespace f4m_141cbc2b0 {
struct Object;

void FUN_141b10830(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	FUN_141b10830(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x38];
	HashTable0 k38;
};
#pragma pack(pop)

extern char DAT_146098c08[];
void FUN_141b10930(void*);
void FUN_141b10bf0(void*);

unsigned __int64 FUN_141cbc2b0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b10930(DAT_146098c08);
	unsigned __int64 hv0;
	hv0 = 0;
	Get(apThis->k38, auiArg1, hv0);
	FUN_141b10bf0(DAT_146098c08);
	return hv0;
}
}   // namespace f4m_141cbc2b0

// @f4 0x141cbc360
namespace f4m_141cbc360 {
struct BSReadWriteLock {
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};
extern BSReadWriteLock DAT_146098c08;

struct Value_141cbc360;
void FUN_141cf0a50(Value_141cbc360* value) throw();
void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed) throw();

struct Entry_141cbc360 {
    const void* key;            // 0x00
    Value_141cbc360* value;     // 0x08
    Entry_141cbc360* next;      // 0x10
};

struct Table_141cbc360 {
    uint8_t pad00[0x44];
    uint32_t capacity;          // 0x44
    uint32_t free;              // 0x48
    uint32_t pad4c;
    Entry_141cbc360* sentinel;  // 0x50
    uint8_t pad58[8];
    Entry_141cbc360* entries;   // 0x60

    void FUN_141cbc360(const void* key) throw();
};

void Table_141cbc360::FUN_141cbc360(const void* key) throw()
{
    Value_141cbc360* removed = 0;
    DAT_146098c08.FUN_141b109b0();
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    if (entries) {
        Entry_141cbc360* entry = &entries[(capacity - 1) & hash];
        if (entry->next) {
            Entry_141cbc360* previous = 0;
            do {
                if (entry->key == key) {
                    Entry_141cbc360* following = entry->next;
                    removed = entry->value;
                    if (following == sentinel) {
                        if (previous)
                            previous->next = sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                    }
                    ++free;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    }
    DAT_146098c08.UnlockWrite();
    if (removed)
        FUN_141cf0a50(removed);
}
}   // namespace f4m_141cbc360

// @f4 0x141cbc5b0
namespace f4m_141cbc5b0 {
// Count of live reference-counted objects.
extern long DAT_145c08e70;

// src: RTTI (NiRefObject): a reference-counted object; DeleteThis is its second virtual function.
class NiRefObject
{
public:
	virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
	virtual void DeleteThis();

	uint32_t DecRefCount()
	{
		uint32_t count = _InterlockedDecrement(&refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	long refCount;
};

inline void ReleaseRef(NiRefObject* obj)
{
	if (obj) {
		obj->DecRefCount();
	}
}

struct PortalListNode
{
	PortalListNode* next;
	void* unk08;
	void* item;
};

struct PortalNodePool
{
	void FUN_141bb7480(PortalListNode* node);

	uint32_t count;
};

struct PortalList
{
	void Clear()
	{
		PortalListNode* node = head;
		while (node) {
			PortalListNode* current = node;
			node = node->next;
			current->item = 0;
			pool.FUN_141bb7480(current);
		}
		pool.count = 0;
		head = 0;
		tail = 0;
	}

	~PortalList() { Clear(); }

	PortalListNode* head;
	PortalListNode* tail;
	PortalNodePool pool;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
	void Clear()
	{
		if (data) {
			NiRefObject** items = (NiRefObject**)data;
			uint32_t count = size;
			for (uint32_t i = 0; i < count; ++i) {
				ReleaseRef(items[i]);
			}
			Deallocate();
			size = 0;
		}
	}
};

void FUN_1403d4190(void* obj);
void FUN_140173900(void* obj);
void FUN_141cbdf20(void* obj);

// src: RTTI (BSPortalGraph)
class BSPortalGraph : public NiRefObject
{
public:
	virtual ~BSPortalGraph() throw();

	PortalList list10;
	PortalList list28;
	RefArray array40;
	RefArray array58;
	NiRefObject* ref70;
	RefArray array78;
	RefArray array90;
	RefArray arrayA8;
	uint32_t unkC0;
};

BSPortalGraph::~BSPortalGraph() throw()
{
	list28.Clear();
	array40.Clear();
	list10.Clear();
	array58.Clear();
	NiRefObject* ref = ref70;
	if (ref) {
		ref70 = 0;
		ReleaseRef(ref);
	}
	unkC0 = 0;
	FUN_1403d4190(&arrayA8);
	FUN_140173900(&array90);
	FUN_140173900(&array78);
	ReleaseRef(ref70);
	FUN_140173900(&array58);
	FUN_141cbdf20(&array40);
}
}   // namespace f4m_141cbc5b0

// @f4 0x141cbc7c0
namespace f4m_141cbc7c0 {
extern "C" void* FUN_141bb7450(void* self);

struct Node_141cbc7c0 {
    Node_141cbc7c0* next;
    Node_141cbc7c0* prev;
    void* key;
};

struct List_141cbc7c0 {
    uint8_t unk00[0x10];
    Node_141cbc7c0* head;
    Node_141cbc7c0* tail;
    uint32_t count;
};

extern "C" void FUN_141cbc7c0(List_141cbc7c0* self, void* key)
{
    if (key == nullptr) {
        return;
    }
    Node_141cbc7c0* node = self->head;
    if (node != nullptr) {
        do {
            void** keyPtr = &node->key;
            Node_141cbc7c0* cur = node;
            node = node->next;
            if (key == *keyPtr) {
                if (cur != nullptr) {
                    return;
                }
                break;
            }
        } while (node != nullptr);
    }
    Node_141cbc7c0* newNode = static_cast<Node_141cbc7c0*>(FUN_141bb7450(&self->count));
    newNode->key = key;
    newNode->next = nullptr;
    newNode->prev = self->tail;
    Node_141cbc7c0* tail = self->tail;
    if (tail != nullptr) {
        tail->next = newNode;
    } else {
        self->head = newNode;
    }
    ++self->count;
    self->tail = newNode;
}
}   // namespace f4m_141cbc7c0

// @f4 0x141cbc850
namespace f4m_141cbc850 {
// An entry of the list; the next link is first and the key trails at +0x10.
// src: reasoned name
struct Node
{
    Node*   next;      // +0x00
    uint8_t pad008[8];
    void*   key;       // +0x10
};

// The object owning the list head at +0x10.  src: reasoned name
struct Object
{
    uint8_t pad000[0x10];
    Node*   head;      // +0x10
};

extern "C" void FUN_141cab840(Node** head, Node** node);

// Finds the entry whose key matches.  src: reasoned name
inline Node* Find(Node** link, void* key)
{
    Node* node = *link;
    while (node != NULL)
    {
        void*& nodeKey = node->key;
        Node* cur = node;
        node = node->next;
        if (key == nodeKey)
            return cur;
    }
    return NULL;
}

// Finds the entry whose key matches and removes it.  src: reasoned name
void FUN_141cbc850(Object* self, void* key)
{
    if (key != NULL)
    {
        Node* found = Find(&self->head, key);
        if (found != NULL)
            FUN_141cab840(&self->head, &found);
    }
}
}   // namespace f4m_141cbc850

// @f4 0x141cbc8b0
namespace f4m_141cbc8b0 {
struct Sub
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x40];
    Sub sub;
};

void FUN_141cbd4d0(Sub* sub, void* value);

void FUN_141cbc8b0(Object* object, void* value)
{
    if (value == nullptr)
        return;
    uint32_t count = object->sub.count;
    Sub* sub = &object->sub;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            void** entries = sub->entries;
            if (entries[offset] == value)
                found = index;
            ++index;
            ++offset;
        } while (index < count);
    }
    if (found != -1)
        return;
    FUN_141cbd4d0(sub, value);
}
}   // namespace f4m_141cbc8b0

// @f4 0x141cbc910
namespace f4m_141cbc910 {
struct ListenerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void FUN_141cbea50(ListenerArray* array, uint32_t index, uint32_t count);

struct ListenerOwner {
    uint8_t unk00[0x40];
    ListenerArray listeners;
};

// Removes listener from the owner's list when it is there.
void FUN_141cbc910(ListenerOwner* owner, void* listener) {
    ListenerArray& listeners = owner->listeners;
    uint32_t index = 0xffffffff;
    uint32_t size = listeners.base.size;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
        if (static_cast<void**>(listeners.heap.data)[i] == listener) {
            index = i;
        }
    }
    if (listener && index != 0xffffffff) {
        FUN_141cbea50(&listeners, index, 1);
    }
}
}   // namespace f4m_141cbc910

// @f4 0x141cbc970
namespace f4m_141cbc970 {
uint64_t FUN_141bb7450(uint64_t);

void FUN_141cbc970(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult301 = FUN_141bb7450((arg1 + 0x38));
        *reinterpret_cast<uint64_t*>(callResult301 + 0x10) = arg2;
        *reinterpret_cast<uint64_t*>(callResult301) = 0;
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        *reinterpret_cast<uint64_t*>(callResult301 + 0x8) = value461;
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value541 == 0)) {
            *reinterpret_cast<uint64_t*>(value541) = callResult301;
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult301;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) + 1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult301;
    }
}
}   // namespace f4m_141cbc970

// @f4 0x141cbc9e0
namespace f4m_141cbc9e0 {
// src: PC_PDB_2019 0x141cbc9e0
class BSPortal;

struct BSPortalListNode {
    BSPortalListNode* m_pkNext;
    BSPortalListNode* m_pkPrev;
    BSPortal* m_element;
};

typedef BSPortalListNode* NiTListIterator;

struct BSPortalPtrList {
    BSPortalListNode* m_pkHead;

    NiTListIterator GetHeadPos() const { return m_pkHead; }

    BSPortal* const& GetNext(NiTListIterator& kPos) const
    {
        BSPortal* const& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }

    NiTListIterator FindPos(BSPortal* const& element) const
    {
        NiTListIterator kPos = GetHeadPos();
        while (kPos) {
            NiTListIterator kPrev = kPos;
            if (element == GetNext(kPos))
                return kPrev;
        }
        return 0;
    }
};

class BSPortalGraph {
public:
    void* vtbl;
    unsigned int m_uiRefCount;
    BSPortalPtrList lOccluderList;  // at +0x10
    void* lOccluderTail;
    unsigned int lOccluderCount;
    BSPortalPtrList lPortalList;  // at +0x28

    void RemovePortal(BSPortal* apPortal);
};

// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPortal * __ptr64>::RemovePos
void FUN_14042e3f0(BSPortalPtrList* list, NiTListIterator* pos);

void BSPortalGraph::RemovePortal(BSPortal* apPortal)
{
    if (apPortal) {
        NiTListIterator kPos = lPortalList.FindPos(apPortal);
        if (kPos)
            FUN_14042e3f0(&lPortalList, &kPos);
    }
}
}   // namespace f4m_141cbc9e0

// @f4 0x141cbca40
namespace f4m_141cbca40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" volatile long DAT_146098c00;

class NiAVObject;

template <class T> class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U> unsigned int Add(U value);
    void RemoveFast(unsigned int index, unsigned int count);

    template <class U> unsigned int Find(const U& value) const
    {
        unsigned int result = UINT32_MAX;
        for (unsigned int index = 0; index < size && result == UINT32_MAX; ++index) {
            if (static_cast<const T*>(data)[index] == value)
                result = index;
        }
        return result;
    }
};

class BSPortalGraph : public NiRefObject {
public:
    void AttachAlwaysRenderChild(NiAVObject* child);

private:
    unsigned char visibilityLists[0x78 - sizeof(NiRefObject)];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> alwaysRenderChildren;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> queuedRemovals;
};

// src: PC_PDB_2019 0x141cbca40
void BSPortalGraph::AttachAlwaysRenderChild(NiAVObject* child)
{
    if (child) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&DAT_146098c00, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        if (alwaysRenderChildren.Find(child) == UINT32_MAX) {
            alwaysRenderChildren.Add(child);
            const unsigned int removalIndex = queuedRemovals.Find(child);
            if (removalIndex != UINT32_MAX)
                queuedRemovals.RemoveFast(removalIndex, 1);
        }

        _mm_mfence();
        _InterlockedExchange(&DAT_146098c00, 0);
    }
}
}   // namespace f4m_141cbca40

// @f4 0x141cbcb60
namespace f4m_141cbcb60 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// DAT_146098c00: spin lock serializing the always-render queues.  src: reasoned
extern "C" unsigned DAT_146098c00;

// NiAVObject: only the refcount member is needed here.  src: PDB 1.10.155
struct NiAVObject
{
    void* vftable;                  // +0x00  NiRefObject vftable
    unsigned int m_uiRefCount;      // +0x08  NiRefObject::m_uiRefCount
};

// NiPointer<T>: intrusive smart pointer; construction attaches the object.  src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;

    NiPointer(T* pObject)
    {
        m_pObject = pObject;
        if (m_pObject != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->m_uiRefCount));
    }

    operator T*() const
    {
        return m_pObject;
    }
};

// BSTArray<T,Allocator>: the heap block, its size in bytes and the element count.
template <class T, class Allocator>
class BSTArray
{
public:
    T* pBuffer;          // +0x00  BSTArrayHeapAllocator::data
    uint32_t iAllocSize; // +0x08  BSTArrayHeapAllocator::capacity
    uint32_t pad;        // +0x0c
    BSTArrayBase base;   // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    void* allocator;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::RemoveFast  // src: PDB 1.10.155
extern "C" void FUN_1401cc180(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* pArray,
                              unsigned int aiIndex, unsigned int aiHowMany);

// BSPortalGraph  src: PDB 1.10.155
struct BSPortalGraph
{
    char pad_0000[0x78];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAttachAlwaysRenderQueue;  // +0x78
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kDetachAlwaysRenderQueue;  // +0x90
};

// BSPortalGraph::DetachAlwaysRenderChild  // src: PDB 1.10.155
void FUN_141cbcb60(BSPortalGraph* pGraph, NiAVObject* pkChild)
{
    unsigned int spinCount = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_146098c00), 1, 0) != 0)
    {
        if (spinCount < 0x2710)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& detachQueue = pGraph->kDetachAlwaysRenderQueue;
    uint32_t allocSize = detachQueue.iAllocSize;

    HeapAllocatorFunctor arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = &detachQueue;

    uint32_t index = detachQueue.base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), allocSize,
        sizeof(NiPointer<NiAVObject>));

    if (index != 0xFFFFFFFFu)
    {
        NiPointer<NiAVObject>* element = &detachQueue.pBuffer[index];
        if (element != nullptr)
            new (element) NiPointer<NiAVObject>(pkChild);
    }

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& attachQueue = pGraph->kAttachAlwaysRenderQueue;
    unsigned int foundIndex = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < attachQueue.base.size && foundIndex == 0xFFFFFFFFu; ++i)
    {
        if (attachQueue.pBuffer[i] == pkChild)
            foundIndex = i;
    }
    if (foundIndex != 0xFFFFFFFFu)
        FUN_1401cc180(&attachQueue, foundIndex, 1);

    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long*>(&DAT_146098c00), 0);
}
}   // namespace f4m_141cbcb60

// @f4 0x141cbcc80
namespace f4m_141cbcc80 {
// A reference-counted scene object: vtable, then the count.
struct RefObject_141cbcc80 {
    void** vtable;
    long refCount;
};

typedef void (*DeleteThis_141cbcc80)(RefObject_141cbcc80*);
typedef void (*DetachCall_141cbcc80)(RefObject_141cbcc80*, void*);

// Drops one reference and deletes the object when it was the last.
inline void DecRef_141cbcc80(RefObject_141cbcc80* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        ((DeleteThis_141cbcc80)object->vtable[1])(object);
}

// An array of counted references: heap block, then the element count.
struct RefArray_141cbcc80 : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            RefObject_141cbcc80** items = static_cast<RefObject_141cbcc80**>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                RefObject_141cbcc80* child = items[i];
                if (child) {
                    long left = _InterlockedDecrement(&child->refCount);
                    if (left == 0)
                        ((DeleteThis_141cbcc80)child->vtable[1])(child);
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

// src: RTTI
class BSPortalGraph {
public:
    uint8_t pad00[0x58];
    RefArray_141cbcc80 m_kAlwaysRenderChildren;

    void RemoveAllAlwaysRenderChildren();
};

// src: PC_PDB_2019 0x141cbcc80
void BSPortalGraph::RemoveAllAlwaysRenderChildren()
{
    for (uint32_t i = 0; i < m_kAlwaysRenderChildren.size; ++i) {
        RefObject_141cbcc80* child = static_cast<RefObject_141cbcc80**>(m_kAlwaysRenderChildren.data)[i];
        if (child) {
            _InterlockedIncrement(&child->refCount);
            ((DetachCall_141cbcc80)child->vtable[45])(child, 0);
            DecRef_141cbcc80(child);
        }
    }
    m_kAlwaysRenderChildren.Clear();
}
}   // namespace f4m_141cbcc80

// @f4 0x141cbcd30
namespace f4m_141cbcd30 {
struct ChildObject;

struct ChildTable
{
    uint8_t unknown00[0x58];
    ChildObject** children;  // 0x58

    ChildObject* FUN_141cbcd30(uint32_t index);
};

// Returns the child at index.
ChildObject* ChildTable::FUN_141cbcd30(uint32_t index)
{
    return children[index];
}
}   // namespace f4m_141cbcd30

// @f4 0x141cbcd50
namespace f4m_141cbcd50 {
struct UnknownRecord
{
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
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
};
int FUN_141cbcd50(const UnknownRecord* record)
{
    return record->unk68;
}
}   // namespace f4m_141cbcd50

// @f4 0x141cbcd60
namespace f4m_141cbcd60 {
// src: PC_PDB_2019 0x141cbcd60

class NiAVObject;
class NiNode;
class BSOcclusionShape;
class BSPortal;
class BSMultiBoundRoom;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class NiTPointerList
{
public:
    void* m_pkFirst;
    void* m_pkLast;
    uint32_t m_uiSize;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
    T* GetData() const { return static_cast<T*>(data); }
};

class NiRefObject
{
public:
    void* m_pkMeta;
    uint32_t m_uiRefCount;
    uint32_t m_uiFlags;
};

class BSPortalGraph : public NiRefObject
{
public:
    NiAVObject* GetAlwaysRenderObjectByName(BSFixedString const& aName);

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject> > m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject> > kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject> > kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode> > kUnboundNodes;
    uint32_t uiWorldID;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apObject, BSFixedString const& arName, bool abFirst, bool abRecurse);
};

NiAVObject* BSPortalGraph::GetAlwaysRenderObjectByName(BSFixedString const& aName)
{
    NiAVObject* pObject = 0;
    uint32_t i = 0;
    while (i < m_kAlwaysRenderChildren.size) {
        pObject = BSUtilities::GetObjectByName(m_kAlwaysRenderChildren[i], aName, true, true);
        i++;
        if (!pObject)
            continue;
        return pObject;
    }
    return pObject;
}
}   // namespace f4m_141cbcd60

// @f4 0x141cbcdc0
namespace f4m_141cbcdc0 {
// src: PC_PDB_2019 0x141cbcdc0
extern "C" void FUN_141cbd230(void* self, void* child);
extern "C" volatile long DAT_146098c00;
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
struct Graph { void* vtable; };
void FUN_141cbcdc0(Graph* self, void* child)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&DAT_146098c00, 1, 0) != 0) {
        if (spins < 10000) { ++spins; Sleep(0); } else { Sleep(1); }
    }
    _mm_mfence();
    FUN_141cbd230(self, child);
    _mm_mfence();
    _InterlockedExchange(&DAT_146098c00, 0);
}
}   // namespace f4m_141cbcdc0

// @f4 0x141cbce60
namespace f4m_141cbce60 {
extern "C" void FUN_141cbd340(void* a, void* b);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" volatile long DAT_146098c00;

extern "C" void FUN_141cbce60(void* a, void* b)
{
    unsigned int spin = 0;
    while (_InterlockedCompareExchange(&DAT_146098c00, 1, 0) != 0) {
        if (spin < 0x2710U) {
            ++spin;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    FUN_141cbd340(a, b);
    _mm_mfence();
    _InterlockedExchange(&DAT_146098c00, 0);
}
}   // namespace f4m_141cbce60
