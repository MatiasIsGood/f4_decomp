// src/f4staging/f4blk_1401c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1401c8070
namespace f4m_1401c8070 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

namespace BSConnectPoint {
// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class Parent : public BSIntrusiveRefCounted {
};
}

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> BSConnectPoint_ParentPtr;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSConnectPoint_ParentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSConnectPoint_ParentPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t BSConnectPoint_ParentPtrArray::Add(const BSConnectPoint_ParentPtr& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSConnectPoint_ParentPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSConnectPoint_ParentPtr*>(data)[index]) BSConnectPoint_ParentPtr(item);
    }
    return index;
}
}   // namespace f4m_1401c8070

// @f4 0x1401c8160
namespace f4m_1401c8160 {
extern "C" void* FUN_1400f3000(void* self);
extern "C" void FUN_141b41d70(void* self, const void* other);

extern "C" uint32_t FUN_1401c8160(void* self, const void* other)
{
    void* result = FUN_1400f3000(self);
    if (result != nullptr) {
        FUN_141b41d70(result, other);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace f4m_1401c8160

// @f4 0x1401c81a0
#pragma push_macro("MemoryManager_1401c81a0")
namespace f4m_1401c81a0 {
// addr: 0x1401c81a0
// src: Fallout BSModelDB::HandleListHead::Add (PC_PDB_2019 0x1401c81a0)

#define MemoryManager_1401c81a0 MemoryManager
class MemoryManager_1401c81a0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_1401c81a0(unsigned __int64 size);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1401c81a0 DAT_1438cc980;

inline void* MemoryManager_1401c81a0::Alloc_1401c81a0(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_1401c81a0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct Handle_1401c81a0
{
    void* pEntry;
    Handle_1401c81a0(Handle_1401c81a0& aOther)
    {
        void* pTemp = aOther.pEntry;
        aOther.pEntry = 0;
        pEntry = pTemp;
    }
};

struct HandleList_1401c81a0
{
    Handle_1401c81a0 Handle;
    HandleList_1401c81a0* pNext;
    HandleList_1401c81a0(Handle_1401c81a0& aHandle) : Handle(aHandle), pNext(0) {}
};

struct HandleListHead_1401c81a0
{
    HandleList_1401c81a0* pHead;
    void Add(Handle_1401c81a0& aHandle);
};

void FUN_1401c81a0(HandleListHead_1401c81a0* self, Handle_1401c81a0& aHandle)
{
    HandleList_1401c81a0* pHead = self->pHead;
    void* pMem = MemoryManager_1401c81a0::Alloc_1401c81a0(sizeof(HandleList_1401c81a0));
    HandleList_1401c81a0* pNode = pMem ? new (pMem) HandleList_1401c81a0(aHandle) : 0;
    if (pHead)
    {
        HandleList_1401c81a0* pNext = pHead->pNext;
        pHead->pNext = pNode;
        pNode->pNext = pNext;
        self->pHead = pHead;
    }
    else
    {
        self->pHead = pNode;
    }
}
}   // namespace f4m_1401c81a0
#pragma pop_macro("MemoryManager_1401c81a0")

// @f4 0x1401c8250
namespace f4m_1401c8250 {
extern const void* DAT_142c496c8[];

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t allocSize, uint32_t required, uint32_t itemSize);

struct RefCounted {
    long refCount;
};

struct ParentArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

__forceinline uint32_t addSizes(uint32_t a, uint32_t b)
{
    return a + b;
}

struct BSConnectPoint {
    struct Parents {
        char niExtraData[0x18];
        ParentArray pParentA;

        void Add(const Parents& arAddParents); // src: PC_PDB_2019 0x1401c8250
    };
};

void BSConnectPoint::Parents::Add(const Parents& arAddParents)
{
    ParentArray* pParentA = &this->pParentA;
    uint32_t allocSize = pParentA->allocator.capacity;
    uint32_t required = addSizes(pParentA->base.size, arAddParents.pParentA.base.size);
    BSTArrayBase* base = &pParentA->base;

    if (required > allocSize) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pParentA->allocator);
        FUN_141b10f40(base, &functor, allocSize, required, 8);
    }

    for (uint32_t i = 0; i < arAddParents.pParentA.base.size; ++i) {
        RefCounted** sourceSlot = (RefCounted**)arAddParents.pParentA.allocator.data + i;
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&pParentA->allocator);
            index = base->AddUninitialized(functor, pParentA->allocator.capacity, 8);
            *(const void**)&functor = DAT_142c496c8;
        }
        if (index != 0xFFFFFFFF) {
            RefCounted** destSlot = (RefCounted**)pParentA->allocator.data + index;
            if (destSlot) {
                *destSlot = *sourceSlot;
                if (*sourceSlot)
                    _InterlockedIncrement((long*)*sourceSlot);
            }
        }
    }
}
}   // namespace f4m_1401c8250

// @f4 0x1401c8340
namespace f4m_1401c8340 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1401c8340(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct Item_1401c8340;

struct ItemPtr_1401c8340
{
    Item_1401c8340* ptr;
    Item_1401c8340* release() { Item_1401c8340* p = ptr; ptr = 0; return p; }
    ItemPtr_1401c8340(ItemPtr_1401c8340& other) throw() : ptr(other.release()) {}
};

struct Node_1401c8340
{
    Node_1401c8340(ItemPtr_1401c8340& s) throw() : value(s), next(0) {}
    static void* operator new(size_t size) { return Allocate_1401c8340(size); }
    ItemPtr_1401c8340 value;
    Node_1401c8340* next;
};

Node_1401c8340* FUN_1401c8340(Node_1401c8340* where, ItemPtr_1401c8340& source)
{
    Node_1401c8340* node = new Node_1401c8340(source);
    if (where)
    {
        Node_1401c8340* old = where->next;
        where->next = node;
        node->next = old;
        return where;
    }
    return node;
}
}   // namespace f4m_1401c8340

// @f4 0x1401c83d0
namespace f4m_1401c83d0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1401c83d0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1401c83d0

// @f4 0x1401c8410
namespace f4m_1401c8410 {
struct NiPointerNiAVObject;  // NiPointer<NiAVObject>
class ScrapHeap;

// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiAVObjectArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiAVObject>) */);
}
}   // namespace f4m_1401c8410

// @f4 0x1401c8450
namespace f4m_1401c8450 {
struct BGSObjectInstance;  // BGSObjectInstance

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>
struct BGSObjectInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSObjectInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace f4m_1401c8450

// @f4 0x1401c8530
namespace f4m_1401c8530 {
struct RefCountedObject {
    virtual void DeleteThis();
    virtual void DeleteThisWithFlag();
    uint32_t refCount;

    uint32_t DecRefCount()
    {
        uint32_t count = static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&refCount)));
        if (count == 0) {
            DeleteThisWithFlag();
        }
        return count;
    }
};

struct RefCountedArray {
    uint64_t field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b114b0(void*);

void FUN_1401c8530(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object) {
                    object->DecRefCount();
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            FUN_141b114b0(array);
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_1401c8530

// @f4 0x1401c85b0
namespace f4m_1401c85b0 {
// src: PC_PDB_2019 0x1401c85b0
// BSModelDB::HandleListHead::Clear (Shared/Misc/BipedAnim.cpp)
//
// Unlinks and deletes every node of the list; deleting a node releases the
// model handle it holds.

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the model database parks released entries in.
struct ModelEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void FUN_14000e6f0(ModelEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct ModelEntryQueueRing
{
    enum { QUEUE_COUNT = 512 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        FUN_14000e6f0(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    ModelEntryQueue aQueues[QUEUE_COUNT];   // 0x0000
    unsigned int    uiCurrentQueue;         // 0x3000
};

// BSResource::EntryDB<BSModelDB::DBTraits>, as far as this function uses it.
struct ModelEntryDB
{
    unsigned char       pad_00000[0x88700];
    ModelEntryQueueRing kReleaseQueues;     // 0x88700
};

extern ModelEntryDB* DAT_1458cd0a0;   // BSResource::EntryDB<BSModelDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<NiPointer<NiNode>>, EntryDB<BSModelDB::DBTraits>>:
// a counted reference to a model database entry.
class ModelHandle
{
public:
    ~ModelHandle()
    {
        if (pEntry)
            Release(pEntry);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        ModelEntryDB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

namespace BSModelDB
{
    struct HandleListHead
    {
        // One link of the list: a model handle and the next link.
        struct HandleList
        {
            void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

            ModelHandle hModel;   // 0x00
            HandleList* pNext;    // 0x08
        };

        void Clear();

        HandleList* pHead;   // 0x00
    };
}

void BSModelDB::HandleListHead::Clear()
{
    while (pHead)
    {
        HandleList* pOld = pHead;
        pHead = pHead->pNext;
        delete pOld;
    }
}
}   // namespace f4m_1401c85b0

// @f4 0x1401c8680
namespace f4m_1401c8680 {
// Source: disassembly of 0x1401c8680 + PDB layouts (NiTArray<NiPointer<NiAVObject>,...>, NiPointer<NiAVObject>) + NiRefObject.h

// src: PC_PDB_2019 NiAVObject (class name; only used through pointers here)
class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 NiPointer<NiAVObject> (one field, m_pObject at +0)
template <class T>
class NiPointer
{
public:
    // Holding a pointer means holding a reference: the same add / drop steps the assignment shows at +0x75 and +0x82..+0x91.
    NiPointer(T* object = 0) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // The game tests element i with a separate true/false value (setne / test at +0x52..+0x55) and an unused
    // element address before it (+0x4b): the compare is a bool member against a short-lived pointer object for 0,
    // whose end of life (nothing to release for 0) sits between the compare and the branch.
    bool operator!=(const NiPointer& other) const { return m_pObject != other.m_pObject; }

    // Assignment as the game's code does it (+0x65..+0x91 and +0xd7..+0x10a): the held object is read first
    // (+0x65, +0xd7) and compared with the source's; only then is the source's pointer taken as the new object
    // (the separate copy at +0x68). Add a reference to the new one, store it, then drop the reference on the old one.
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;   // src: reasoned (the object held before the store)
        if (oldObject != other.m_pObject)
        {
            T* newObject = other.m_pObject;   // src: reasoned (the object being stored)
            if (newObject)
                newObject->IncRefCount();
            m_pObject = newObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;   // +0x00
};

// src: PC_PDB_2019 NiTNewInterface<NiPointer<NiAVObject> > (static Allocate / Deallocate, bound in the shared map)
template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* items);
};

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > > (size 0x18, vtable at +0)
template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray();
    void Compact();

    T* m_pBase;                  // +0x08
    unsigned short m_usMaxSize;  // +0x10
    unsigned short m_usSize;     // +0x12
    unsigned short m_usESize;    // +0x14
    unsigned short m_usGrowBy;   // +0x16
};

// Moves the set slots to the front, then copies them into a new block of exactly m_usESize slots and frees the old block.
// src: PC_PDB_2019 0x1401c8680
template <class T, class Alloc>
void NiTArray<T, Alloc>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        unsigned short dest = 0;   // src: reasoned (next slot to fill)
        for (unsigned short i = 0; i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))   // T(0): the empty element of the generic array
            {
                if (m_pBase[dest] != m_pBase[i])
                    m_pBase[dest] = m_pBase[i];
                dest++;
            }
        }
    }

    T* oldBase = m_pBase;   // src: reasoned (block freed at the end)
    m_usMaxSize = m_usSize = m_usESize;
    if (m_usMaxSize)
    {
        m_pBase = Alloc::Allocate(m_usMaxSize);
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = oldBase[i];
    }
    else
    {
        m_pBase = 0;
    }
    Alloc::Deallocate(oldBase);
}

template void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::Compact();
}   // namespace f4m_1401c8680

// @f4 0x1401c87c0
namespace f4m_1401c87c0 {
class NiCollisionObject;
class NiExtraDataContainer;
class NiNode;
class NiTimeController;

template <class T> class NiPointer {
public:
    ~NiPointer();
    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 entry[3];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

struct NiBound {
    NiPoint3 center;
    union {
        float fRadius;
        int32_t iRadius;
    };
};

template <class T, class Owner> struct NiTFlags {
    T flags;
};

class NiObject : public NiRefObject {};

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extra;
};

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    void Compact();
    void RemoveEmptySlotsAtEnd() {
        if (m_usSize > 0) {
            bool assigned;
            do {
                assigned = m_pBase[m_usSize - 1];
                if (!assigned)
                    --m_usSize;
            } while (!assigned && m_usSize > 0);
        }
    }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    void CompactChildArray();

private:
    typedef NiPointer<NiAVObject> ChildPointer;
    NiTArray<ChildPointer, NiTNewInterface<ChildPointer>> children;
    uint32_t dirtyState;
    float meshLODFadeAmount;
};

// src: PC_PDB_2019 0x1401c87c0
void NiNode::CompactChildArray() {
    static_assert(offsetof(NiNode, children) == 0x120, "child array layout");
    children.Compact();
    children.RemoveEmptySlotsAtEnd();
}
}   // namespace f4m_1401c87c0

// @f4 0x1401c8800
namespace f4m_1401c8800 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void FUN_1401c8800(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_1401c8800

// @f4 0x1401c88a0
namespace f4m_1401c88a0 {
struct Object
{
    void* unknown000;
    int32_t unknown008;
};

void FUN_141ba1910(void* target, int32_t index, bool* flag);

void FUN_1401c88a0(Object* object)
{
    void* target = object->unknown000;
    int32_t index = object->unknown008;
    if (index >= 0 && target != nullptr)
    {
        bool flag = false;
        FUN_141ba1910(target, index, &flag);
    }
}
}   // namespace f4m_1401c88a0

// @f4 0x1401c88d0
namespace f4m_1401c88d0 {
class RefCounted_1401c88d0 { public: virtual ~RefCounted_1401c88d0(); virtual void DeleteThis(); volatile long refCount; };
struct RefPtrArray_1401c88d0 { void* owner; RefCounted_1401c88d0** data; void ReleaseRange(uint32_t index, uint32_t count); };
void RefPtrArray_1401c88d0::ReleaseRange(uint32_t index, uint32_t count) { RefCounted_1401c88d0** p = data + index; for (uint32_t i = 0; i < count; i++) { RefCounted_1401c88d0* o = p[i]; if (o && _InterlockedDecrement(&o->refCount) == 0) o->DeleteThis(); } }
}   // namespace f4m_1401c88d0

// @f4 0x1401c8930
namespace f4m_1401c8930 {
struct TypeInfo
{
    const char* name;
    const TypeInfo* base;
};

struct TypedObject
{
    virtual void slot0();
    virtual void slot1();
    virtual const TypeInfo* GetType() const;
    TypedObject* FUN_1401c8930(const TypeInfo* wanted);

    bool IsKindOfType(const TypeInfo* wanted) const
    {
        for (const TypeInfo* type = GetType(); type; type = type->base)
            if (type == wanted)
                return true;
        return false;
    }
};

// src: New Vegas Gamebryo RTTI chain test.
TypedObject* TypedObject::FUN_1401c8930(const TypeInfo* wanted)
{
    return IsKindOfType(wanted) ? this : 0;
}
}   // namespace f4m_1401c8930

// @f4 0x1401c8980
namespace f4m_1401c8980 {
typedef uint64_t (*StoredCallback1)(uint64_t);

int64_t * FUN_1401c8980(int64_t argument1,int64_t *argument2)

{
  bool value1;
  int64_t value2;
  int64_t *value3;
  
  if (argument2 == (int64_t *)0x0) {
    return (int64_t *)0x0;
  }
  value2 = (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x10)))((uint64_t)(argument2));
  do {
    if (value2 == 0) {
      value1 = false;
finish:
      value3 = (int64_t *)0x0;
      if (value1) {
        value3 = argument2;
      }
      return value3;
    }
    if (value2 == argument1) {
      value1 = true;
      goto finish;
    }
    value2 = *(int64_t *)(value2 + 8);
  } while( true );
}
}   // namespace f4m_1401c8980

// @f4 0x1401c8af0
namespace f4m_1401c8af0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1401c8af0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1401c8af0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1401c8af0::FUN_1401c8af0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1401c8af0

// @f4 0x1401c8c10
namespace f4m_1401c8c10 {
extern "C" {
    int32_t FUN_141b42170(void* param_rcx);
}

extern "C" bool FUN_1401c8c10(void* param_rcx)
{
    void* target = (void*)((uintptr_t)param_rcx + 0x78);
    int32_t result = FUN_141b42170(target);

    return (result != 0);
}
}   // namespace f4m_1401c8c10

// @f4 0x1401c8dd0
namespace f4m_1401c8dd0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1401c8dd0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1401c8dd0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1401c8dd0

// @f4 0x1401c8e20
namespace f4m_1401c8e20 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_spExtraDataList;
};

class NiAVObject : public NiObjectNET
{
public:
    void SetLocalTransform(const NiTransform& arTrans);

    void* m_pkParent;
    NiTransform m_kLocal;
};

// src: PC_PDB_2019 0x1401c8e20
void NiAVObject::SetLocalTransform(const NiTransform& arTrans)
{
    m_kLocal = arTrans;
}
}   // namespace f4m_1401c8e20

// @f4 0x1401c8eb0
namespace f4m_1401c8eb0 {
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
    void* unk48;
};

void FUN_1401c8eb0(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace f4m_1401c8eb0

// @f4 0x1401c8ec0
namespace f4m_1401c8ec0 {
struct Object;

struct Object
{
	char pad00[0x68];
	float f68;
	float f6c;
	float f70;
};



void FUN_1401c8ec0(Object* apThis, float afArg1)
{
	apThis->f70 = afArg1;
	apThis->f6c = afArg1;
	apThis->f68 = afArg1;
}
}   // namespace f4m_1401c8ec0

// @f4 0x1401c8ed0
namespace f4m_1401c8ed0 {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0(uint64_t* a, uint64_t* b) {
    const uint64_t first = a[0];
    const uint64_t second = b[0];
    b[0] = first;
    a[0] = second;
}
}   // namespace f4m_1401c8ed0

// @f4 0x1401c8ee0
namespace f4m_1401c8ee0 {
struct Array
{
    void* vptr;
    void** base;
    unsigned short maxSize;
    unsigned short size;
    unsigned short elemSize;
    unsigned short growBy;
};

// src: PC_PDB_2019 0x1401c8ee0
void FUN_1401c8ee0(Array* self)
{
    if (self->size <= 0) return;
    void** base = self->base;
    do {
        bool b = base[self->size - 1] != 0; if (b & b) return;
        --self->size;
    } while (self->size);
}
}   // namespace f4m_1401c8ee0

// @f4 0x1401c8f10
namespace f4m_1401c8f10 {
// The interface held at 0x68 (virtual 0x38).
class FUN_1401c8f10_Interface
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();    virtual void Run();
};

// Reasoned: forwards to the interface member at 0x68.
struct FUN_1401c8f10_Owner
{
    void FUN_1401c8f10();

    uint8_t           unk00[0x68];
    FUN_1401c8f10_Interface part; // 0x68
};

void FUN_1401c8f10_Owner::FUN_1401c8f10()
{
    part.Run();
}
}   // namespace f4m_1401c8f10

// @f4 0x1401c8f20
namespace f4m_1401c8f20 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401c8f20 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1401c8f20(Owner_1401c8f20* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401c8f20

// @f4 0x1401c8f40
namespace f4m_1401c8f40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1401c8f40(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401c8f40

// @f4 0x1401c8f70
namespace f4m_1401c8f70 {
// Returns the pointer stored in the given slot.
void* FUN_1401c8f70(void* const* slot)
{
    return *slot;
}
}   // namespace f4m_1401c8f70

// @f4 0x1401c8f80
namespace f4m_1401c8f80 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401c8f80(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401c8f80

// @f4 0x1401c8fa0
namespace f4m_1401c8fa0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401c8fa0(void **item);
};

bool HolderStub::FUN_1401c8fa0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401c8fa0

// @f4 0x1401c8fe0
namespace f4m_1401c8fe0 {
extern "C" void FUN_141ba68d0(void* self);
extern "C" void FUN_141b8fdd0(void* self);
extern "C" void* DAT_142c5dc58;

struct BSAttachRefController_1401c8fe0 {
    void* vtable;
    uint64_t unk08;
    uint16_t flags10;
    uint8_t unk12[0x36];
    uint16_t field48;
    uint8_t unk4a[0x42];
    float field8c;
    void* field90;
    void* field98;
};

extern "C" BSAttachRefController_1401c8fe0* FUN_1401c8fe0(BSAttachRefController_1401c8fe0* self)
{
    void* vtable = &DAT_142c5dc58;
    uint16_t zero = 0;
    FUN_141ba68d0(self);
    uint16_t* pfield48 = &self->field48;
    void** pfield90 = &self->field90;
    void** pfield98 = &self->field98;
    float* pfield8c = &self->field8c;
    self->vtable = vtable;
    *pfield48 = zero;
    *pfield90 = nullptr;
    *pfield98 = nullptr;
    *pfield8c = 1.0f;
    FUN_141b8fdd0(&self->field48 + 4);
    self->field48 = zero;
    self->flags10 &= 0xffbf;
    return self;
}
}   // namespace f4m_1401c8fe0
