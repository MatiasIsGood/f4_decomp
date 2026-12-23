// src/f4staging/f4blk_140f10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140f1b060
namespace f4m_140f1b060 {
extern bool DAT_145ac8e9d;
extern long DAT_145ac9308;
extern uint32_t DAT_145ac930c;
extern uint32_t DAT_145ac9310;

bool FUN_140f1b060(uint32_t& index)
{
    if (DAT_145ac8e9d)
        return false;

    const uint32_t reservedCount = static_cast<uint32_t>(_InterlockedIncrement(&DAT_145ac9308));
    const uint32_t capacity = DAT_145ac9310;
    const bool reserved = reservedCount <= capacity;
    if (reserved)
        index = (DAT_145ac930c - 1 + reservedCount) % capacity;
    else
        _InterlockedDecrement(&DAT_145ac9308);
    return reserved;
}
}   // namespace f4m_140f1b060

// @f4 0x140f1b0c0
namespace f4m_140f1b0c0 {
// src: reasoned - address of subobject at 0x80
void* FUN_140f1b0c0(void* self)
{
    return (char*)self + 0x80;
}
}   // namespace f4m_140f1b0c0

// @f4 0x140f1b0d0
namespace f4m_140f1b0d0 {
// src: reasoned - address of subobject at 0x80
void* FUN_140f1b0d0(void* self)
{
    return (char*)self + 0x80;
}
}   // namespace f4m_140f1b0d0

// @f4 0x140f1b0e0
namespace f4m_140f1b0e0 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	float f8;
	unsigned char uc;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159(float);
	char pad08[0x2f8];
	unsigned __int64 u300;
};

extern unsigned __int64 DAT_1458cee98;
void FUN_140e44890(unsigned __int64, unsigned int);
void FUN_140d7c740(Type1_0*, float);
void FUN_140d87fe0(Type1_0*);
void FUN_140f0bd00(unsigned __int64, Type1_0*, unsigned int, float);
Type1_0* FUN_140e147e0(Type1_0*, float);

Type1_0* FUN_140f1b0e0(Object* apThis, unsigned int auiArg1)
{
	Type1_0* v0 = apThis->p0;
	if (v0)
	{
	unsigned __int64 v1 = v0->u300;
	if (v1)
	{
	if (apThis->uc)
	{
	FUN_140e44890(v1, (unsigned int)auiArg1 | 0xffffffff);
	FUN_140d7c740(apThis->p0, apThis->f8);
	}
	apThis->p0->V159(apThis->f8);
	FUN_140d87fe0(apThis->p0);
	FUN_140f0bd00(DAT_1458cee98, apThis->p0, 0, 0.0f);
	return FUN_140e147e0(apThis->p0, 0.0f);

	}
	}
	return v0;
}
}   // namespace f4m_140f1b0e0

// @f4 0x140f1b160
namespace f4m_140f1b160 {
struct vc0 {
    virtual void s0();
    virtual __int64 s1();
};

void FUN_14000ac90(__int64, __int64);
__int64 FUN_140d24430(__int64);
__int64 FUN_140fc7320(__int64, float, __int64);
static __forceinline void Help_1(unsigned int& v1052, __int64& t9, __int64& v1051, __int64& v1029)
{
    v1052 = (unsigned int)((int)(-1));
    t9 = (__int64)((__int64)&*(int*)((char*)(v1051) + 8));
    v1029 = (unsigned int)_InterlockedDecrement((long*)(t9));
}

__int64 FUN_140f1b160(__int64 a0)
{
    __int64 v1003;
    
    __int64 v1005;
    unsigned int v1006;
    
    int v_lh0;
    __int64 v1007;
    __int64 v1021;
    __int64 v1022;
    
    __int64 v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1054;
    
    unsigned int t11;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    __int64 v1004;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)&v_lh0);
    v1006 = (unsigned int)(*(int*)(56 + (char*)(v1003)));
    {
      __int64 v_lh1;
    v_lh1 = (__int64)((__int64)0);
    v_lh0 = (int)(v1006);
    v1007 = (__int64)((__int64)&v_lh1);
    FUN_14000ac90((__int64)(v1005), (__int64)(v1007));
    v1021 = (__int64)(v_lh1);
    }
    v1022 = (__int64)(*(__int64*)((char*)(v1004)));
    float v1023;
    v1023 = (float)(*(float*)((char*)(v1004) + 8));
    v1024 = (__int64)(v1021);
    v1029 = (__int64)FUN_140fc7320((__int64)(v1022), (float)(v1023), (__int64)(v1024));
    if ((unsigned char)*(unsigned char*)((char*)(v1004) + 12) != (unsigned char)0) {
        v1038 = (__int64)(*(__int64*)((char*)(v1004)));
        v1029 = (__int64)FUN_140d24430((__int64)(v1038));
    }
    if (v1021 != (__int64)0) {
        __int64 t9;
        v1051 = (__int64)(v1021 + (__int64)32);
        Help_1(v1052, t9, v1051, v1029);
        t11 = (unsigned int)((int)(v1029) & (unsigned int)1023);
        if (t11 == (unsigned int)0) {
            v1054 = (__int64)(*(__int64*)((char*)(v1051)));
            v1029 = (__int64)((vc0*)(v1051))->s1();
        }
    }
    return (__int64)(v1029);
}
}   // namespace f4m_140f1b160

// @f4 0x140f1b390
namespace f4m_140f1b390 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void FUN_140f1b840(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_140f1b390(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                FUN_140f1b840(second, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            FUN_140f1b840(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140f1b390

// @f4 0x140f1b4c0
namespace f4m_140f1b4c0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// A handle to an actor (BSPointerHandle<Actor>).  src: PC_PDB_2019 (class name)
class ActorHandle {
public:
    ActorHandle() : uiHandle(0) {}

    bool operator==(const ActorHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const ActorHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ActorHandle> ActorHandleList;
typedef void (*ActorHandleListFunc)(ActorHandleList* apNode, void* apArg);

// BSSimpleList<BSPointerHandle<Actor>>::RemoveAll (bound in the shared symbol map)
void FUN_140f1b910(ActorHandleList* apList, ActorHandleListFunc apFunc, void* apArg);

// BSSimpleList<BSPointerHandle<Actor>>::RemoveAll (bound in the shared symbol map)
void FUN_140f1b910(ActorHandleList* apList, ActorHandleListFunc apFunc, void* apArg);

// Frees a node taken out of the list: through the caller's function, or by emptying and deleting it.
static inline void FreeNode(ActorHandleList* apNode, ActorHandleListFunc apFunc, void* apArg)
{
    if (apFunc) {
        apFunc(apNode, apArg);
    } else {
        FUN_140f1b910(apNode, nullptr, nullptr);
        MemoryManager::GetSingleton().Deallocate(apNode, false);
    }
}

// BSSimpleList<BSPointerHandle<Actor>>::Remove
// src: PC_PDB_2019 0x140f1b4c0
void FUN_140f1b4c0(ActorHandleList* apList, const ActorHandle& arItem, ActorHandleListFunc apFunc, void* apArg)
{
    if (!arItem) {
        return;
    }
    if (!apList->m_pkNext && !apList->m_item) {
        return;
    }

    ActorHandleList* pPrev = apList;
    ActorHandleList* pNode = apList;
    for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem) {
            break;
        }
    }
    if (!pNode) {
        return;
    }

    if (pNode == apList) {
        ActorHandleList* pNext = apList->m_pkNext;
        if (pNext) {
            apList->m_pkNext = pNext->m_pkNext;
            apList->m_item = pNext->m_item;
            pNext->m_pkNext = nullptr;
            if (apFunc) {
                apFunc(pNext, apArg);
            } else {
                FUN_140f1b910(pNext, nullptr, nullptr);
                MemoryManager::GetSingleton().Deallocate(pNext, false);
            }
        } else {
            apList->m_item = ActorHandle();
        }
    } else {
        pPrev->m_pkNext = pNode->m_pkNext;
        pNode->m_pkNext = nullptr;
        if (apFunc) {
            apFunc(pNode, apArg);
        } else {
            FUN_140f1b910(pNode, nullptr, nullptr);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
    }
}
}   // namespace f4m_140f1b4c0

// @f4 0x140f1b5f0
namespace f4m_140f1b5f0 {
extern void FUN_140f1aa10(uint8_t*, uint32_t, uint32_t);

// src: REASONED destroys the selected elements before moving the survivors and updating the count.
void DestroyAndEraseRangeOfItemSize18(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    if (count == entries->size) {
        if (heap->data) {
            FUN_140f1aa10(fields, 0, entries->size);
            entries->size = 0;
        }
        return;
    }
    FUN_140f1aa10(fields, first, count);
    uint32_t remaining = entries->size - first - count;
    entries->MoveItems(heap->data, first, first + count, remaining, 0x18);
    entries->size -= count;
}
}   // namespace f4m_140f1b5f0

// @f4 0x140f1b680
namespace f4m_140f1b680 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void FUN_140f1b680(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_140f1b680

// @f4 0x140f1b770
namespace f4m_140f1b770 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// Singly linked list node: the head node is embedded, the rest are heap nodes.
struct SimpleList
{
    typedef void (*DisposeFunc)(SimpleList* node, void* context);

    void* item;
    SimpleList* next;

    void FUN_140f1b770(DisposeFunc dispose, void* context);
};

// Unlinks every node after the head, handing each to the dispose callback or freeing it, then clears the head item.
void SimpleList::FUN_140f1b770(DisposeFunc dispose, void* context)
{
    while (next)
    {
        SimpleList* following = next->next;
        next->next = 0;
        if (dispose)
        {
            dispose(next, context);
        }
        else
        {
            SimpleList* node = next;
            if (node)
            {
                node->FUN_140f1b770(0, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, node, false);
            }
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_140f1b770

// @f4 0x140f1b840
namespace f4m_140f1b840 {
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

void FUN_140f1b840(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_140f1b840(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140f1b840

// @f4 0x140f1b910
namespace f4m_140f1b910 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct ListNode;
typedef void (*NodeCallback)(ListNode* node, void* context);

struct ListNode {
    void FUN_140f1b910(NodeCallback callback, void* context);

    uint32_t count;
    ListNode* next;
};

// Detaches every node, handing each to the callback or destroying it.
void ListNode::FUN_140f1b910(NodeCallback callback, void* context) {
    while (next) {
        ListNode* after = next->next;
        next->next = 0;
        if (callback) {
            callback(next, context);
        } else {
            ListNode* node = next;
            if (node) {
                node->FUN_140f1b910(0, 0);
                GetMemoryManager().Deallocate(node, false);
            }
        }
        next = after;
    }
    count = 0;
}
}   // namespace f4m_140f1b910

// @f4 0x140f1b9d0
namespace f4m_140f1b9d0 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140f1b9d0 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void FUN_140f1b5f0(uint32_t a_index, uint32_t a_count);
	EntryIterator FUN_140f1b9d0(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140f1b9d0::FUN_140f1b9d0(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	FUN_140f1b5f0(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140f1b9d0

// @f4 0x140f1ba60
namespace f4m_140f1ba60 {
class SyncQueueObj;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140f1ba60
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140f1ba60

// @f4 0x140f1bad0
namespace f4m_140f1bad0 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140f1bad0 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void FUN_140f1bb60(uint32_t a_index, uint32_t a_count);
	EntryIterator FUN_140f1bad0(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140f1bad0::FUN_140f1bad0(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	FUN_140f1bb60(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140f1bad0

// @f4 0x140f1bb60
namespace f4m_140f1bb60 {
extern void FUN_140f1aa10(void* self, uint32_t index, uint32_t count);

void FUN_140f1bb60(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_140f1aa10(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x18);
    base->size -= count;
}
}   // namespace f4m_140f1bb60

// @f4 0x140f1bbe0
namespace f4m_140f1bbe0 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_140f1bc50(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_140f1bbe0(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_140f1bbe0(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_140f1bc50(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140f1bbe0

// @f4 0x140f1bc50
namespace f4m_140f1bc50 {
struct _140f1bc50_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _140f1bc50_Ptr {
    _140f1bc50_Ref* p;
    ~_140f1bc50_Ptr() {
        _140f1bc50_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _140f1bc50_Arr {
    _140f1bc50_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _140f1bc50_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _140f1bc50_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_140f1bc50_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_140f1bc50

// @f4 0x140f1bd10
namespace f4m_140f1bd10 {
// Removes the first item of a simple list of actor handles whose head node is kept in place: the second node's link
// and item move into the head, and that node goes to the given deallocation function (with its argument) or, without
// one, is destroyed and its memory returned to the heap. An empty list just clears the head's item.
// Names from the PDB (src: PDB 1.10.155): BSSimpleList with m_item, m_pkNext, RemoveHead and RemoveAll,
// BSPointerHandle and BSUntypedPointerHandle with iBits, MemoryManager::UpdateInitState (in a comment).
// MemoryManager::Deallocate is bound by name from the shared symbol map. The list and handle are private stand-ins
// until include/ has them.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void FUN_141b0f450(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class Actor;   // src: RTTI

// src: PDB 1.10.155 (member and special members)
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    uint32_t iBits;
};

// src: PDB 1.10.155 (the typed handle declares its own assignment)
template <class T>
class BSPointerHandle : public BSUntypedPointerHandle
{
public:
    const BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iBits = other.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (members and methods)
template <class T>
class BSSimpleList
{
public:
    typedef void (*DeallocateFunction)(BSSimpleList* node, void* argument);

    ~BSSimpleList() { FUN_140f1b910(0, 0); }

    void FUN_140f1b910(DeallocateFunction deallocate, void* argument);   // RemoveAll (src: PDB 1.10.155)
    void RemoveHead(DeallocateFunction deallocate, void* argument);

    T             m_item;
    BSSimpleList* m_pkNext;
};

template <>
void BSSimpleList<BSPointerHandle<Actor> >::RemoveHead(DeallocateFunction deallocate, void* argument)
{
    BSSimpleList* second = m_pkNext;
    if (second)
    {
        m_pkNext = second->m_pkNext;
        m_item = second->m_item;
        second->m_pkNext = 0;
        if (deallocate)
        {
            deallocate(second, argument);
        }
        else
        {
            second->~BSSimpleList();
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        m_item = BSPointerHandle<Actor>();
    }
}
}   // namespace f4m_140f1bd10

// @f4 0x140f1bda0
namespace f4m_140f1bda0 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_140f1bda0(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140f1bda0

// @f4 0x140f1be20
namespace f4m_140f1be20 {
// One 32-entry block of a ChunkedQueue140f1be20.
struct ChunkedQueueBlock140f1be20 {
    uint32_t items[32];
    ChunkedQueueBlock140f1be20* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator140f1be20 {
    void* FUN_141b138a0(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue140f1be20 {
    ChunkedQueueAllocator140f1be20 allocator;
    ChunkedQueueBlock140f1be20** tailLink;
    ChunkedQueueBlock140f1be20* writeBlock;
    ChunkedQueueBlock140f1be20* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock140f1be20* headBlock;
    uint32_t count;

    uint32_t* AddEntry_140f1be20();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue140f1be20::AddEntry_140f1be20()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock140f1be20* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock140f1be20*>(allocator.FUN_141b138a0(sizeof(ChunkedQueueBlock140f1be20)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace f4m_140f1be20

// @f4 0x140f1bed0
namespace f4m_140f1bed0 {
extern "C" __declspec(dllimport) void __stdcall ResetEvent(void* event);

extern uint8_t DAT_145ac8e9d;
extern uint32_t DAT_145ac9308;
extern uint32_t DAT_145ac930c;
extern uint32_t DAT_145ac9310;
extern void* DAT_145ac9318;
extern void* DAT_145ac9320;
__forceinline void Help_1()
{
    DAT_145ac9308 = 0;
}

static inline void Help_2()
{
    ResetEvent(DAT_145ac9318);
    ResetEvent(DAT_145ac9320);
}

static inline void Help_3()
{
    DAT_145ac9308 = 0;
}

void FUN_140f1bed0()
{
    if (DAT_145ac8e9d == 0) {
        {
            Help_3();
        }
    } else {
        if (DAT_145ac9310 != 0) {
            DAT_145ac930c = (DAT_145ac9308 + DAT_145ac930c) % DAT_145ac9310;
        } else {
            DAT_145ac930c = 0;
        }
    }

    ResetEvent(DAT_145ac9318);
    ResetEvent(DAT_145ac9320);
    DAT_145ac8e9d = 0;
}
}   // namespace f4m_140f1bed0
