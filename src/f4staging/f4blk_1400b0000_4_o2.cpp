// src/f4staging/f4blk_1400b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1400b4060
namespace f4m_1400b4060 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void*, void*);
extern void FUN_141b0f2e0(void*, void*, int);
extern void FUN_141b41e60(void*);

struct S { long ref; char pad[8]; };

void FUN_1400b4060(S* p)
{
    if (!p)
        return;
    if (_InterlockedDecrement(&p->ref) == 0) {
        FUN_141b41e60((char*)p + 8);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
}
}   // namespace f4m_1400b4060

// @f4 0x1400b41a0
namespace f4m_1400b41a0 {
struct ListNode {
    void* item;
    ListNode* next;
};

void FUN_1400aa700(ListNode* node);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void FUN_1400b41a0(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            FUN_1400aa700(second);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        FUN_1400aa700(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_1400b41a0

// @f4 0x1400b42d0
namespace f4m_1400b42d0 {
struct ListNode {
    void* item;
    ListNode* next;
};

void FUN_1400aa7a0(ListNode* node);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void FUN_1400b42d0(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            FUN_1400aa7a0(second);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        FUN_1400aa7a0(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_1400b42d0

// @f4 0x1400b4400
namespace f4m_1400b4400 {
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

void FUN_1400b4b70(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_1400b4400(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                FUN_1400b4b70(second, 0);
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
            FUN_1400b4b70(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1400b4400

// @f4 0x1400b4530
namespace f4m_1400b4530 {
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

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle() : uiHandle(0) {}

    bool operator==(const ObjectRefHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const ObjectRefHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

typedef BSSimpleList<ObjectRefHandle> RefHandleList;
typedef void (*RefHandleListFunc)(RefHandleList* apNode, void* apArg);

// BSSimpleList<BSPointerHandle<TESObjectREFR>>::RemoveAll (bound in the shared symbol map)
void FUN_1400b4c40(RefHandleList* apList, RefHandleListFunc apFunc, void* apArg);

// BSSimpleList<BSPointerHandle<TESObjectREFR>>::Remove
// src: PC_PDB_2019 0x1400b4530
void FUN_1400b4530(RefHandleList* apList, const ObjectRefHandle& arItem, RefHandleListFunc apFunc, void* apArg)
{
    if (!arItem) {
        return;
    }
    if (!apList->m_pkNext && !apList->m_item) {
        return;
    }

    RefHandleList* pPrev = apList;
    RefHandleList* pNode = apList;
    for (; pNode; pPrev = pNode, pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem) {
            break;
        }
    }
    if (!pNode) {
        return;
    }

    if (pNode == apList) {
        RefHandleList* pNext = apList->m_pkNext;
        if (pNext) {
            apList->m_pkNext = pNext->m_pkNext;
            apList->m_item = pNext->m_item;
            pNext->m_pkNext = nullptr;
            if (apFunc) {
                apFunc(pNext, apArg);
            } else {
                FUN_1400b4c40(pNext, nullptr, nullptr);
                MemoryManager::GetSingleton().Deallocate(pNext, false);
            }
        } else {
            apList->m_item = ObjectRefHandle();
        }
    } else {
        pPrev->m_pkNext = pNode->m_pkNext;
        pNode->m_pkNext = nullptr;
        if (apFunc) {
            apFunc(pNode, apArg);
        } else {
            FUN_1400b4c40(pNode, nullptr, nullptr);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
    }
}
}   // namespace f4m_1400b4530

// @f4 0x1400b4660
namespace f4m_1400b4660 {
void FUN_1400b4660(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1400b4660

// @f4 0x1400b46c0
namespace f4m_1400b46c0 {
void FUN_1400b46c0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1400b46c0

// @f4 0x1400b4720
namespace f4m_1400b4720 {
void FUN_1400b4720(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1400b4720

// @f4 0x1400b4780
namespace f4m_1400b4780 {
extern void FUN_141b10d10(BSTArrayBase*, void*, unsigned, unsigned, unsigned, unsigned);

class BGSKeyword;
class ExtraLinkedRefChildren {
public:
    struct LinkedRefChild {
        BGSKeyword* keyword;
        unsigned childHandle;
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template <>
// src: PC_PDB_2019 0x1400b4780
void BSTArray<ExtraLinkedRefChildren::LinkedRefChild, BSTSmallArrayHeapAllocator<16> >::Remove(
    unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        if (GetData())
            size = 0;
    } else {
        const unsigned remaining = size - aiIndex - aiHowMany;
        FUN_141b10d10(this, GetData(), aiIndex, aiIndex + aiHowMany,
                      remaining, sizeof(ExtraLinkedRefChildren::LinkedRefChild));
        size -= aiHowMany;
    }
}
}   // namespace f4m_1400b4780

// @f4 0x1400b4800
namespace f4m_1400b4800 {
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
void FUN_1400b4800(RefArray* array, uint32_t index, uint32_t count)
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
}   // namespace f4m_1400b4800

// @f4 0x1400b48f0
namespace f4m_1400b48f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct ListNode_1400b48f0
{
    void* item;      // 00
    ListNode_1400b48f0* next;  // 08

    void FUN_1400b48f0(void (*a_func)(ListNode_1400b48f0*, void*), void* a_context);
};

void ListNode_1400b48f0::FUN_1400b48f0(void (*a_func)(ListNode_1400b48f0*, void*), void* a_context)
{
    while (next) {
        ListNode_1400b48f0* node = next;
        ListNode_1400b48f0* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode_1400b48f0* doomed = next) {
            doomed->FUN_1400b48f0(0, 0);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_1400b48f0

// @f4 0x1400b49c0
namespace f4m_1400b49c0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_1400ad970(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_1400b49c0(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_1400ad970(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_1400b49c0

// @f4 0x1400b4a50
namespace f4m_1400b4a50 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_1400ad9d0(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_1400b4a50(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_1400ad9d0(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_1400b4a50

// @f4 0x1400b4ae0
namespace f4m_1400b4ae0 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_1400ada30(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_1400b4ae0(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_1400ada30(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_1400b4ae0

// @f4 0x1400b4b70
namespace f4m_1400b4b70 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int32_t* a_state);

struct ListNode_1400b4b70
{
    void* item;      // 00
    ListNode_1400b4b70* next;  // 08

    void FUN_1400b4b70(void (*a_func)(ListNode_1400b4b70*, void*), void* a_context);
};

void ListNode_1400b4b70::FUN_1400b4b70(void (*a_func)(ListNode_1400b4b70*, void*), void* a_context)
{
    while (next) {
        ListNode_1400b4b70* node = next;
        ListNode_1400b4b70* following = node->next;
        node->next = 0;
        if (a_func) {
            a_func(next, a_context);
        } else if (ListNode_1400b4b70* doomed = next) {
            doomed->FUN_1400b4b70(0, 0);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_1400b4b70

// @f4 0x1400b4d00
namespace f4m_1400b4d00 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1400b4d00(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1400b4d00(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1400b4d00

// @f4 0x1400b4da0
namespace f4m_1400b4da0 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct FACTION_RANK
{
    uint64_t unk00;
    uint64_t unk08;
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
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1400b4da0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<FACTION_RANK>);
}   // namespace f4m_1400b4da0

// @f4 0x1400b4e40
namespace f4m_1400b4e40 {
struct LinkedRefChild_1400b4e40
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator_1400b4e40
{
    explicit BSTArrayIterator_1400b4e40(LinkedRefChild_1400b4e40* p) : ptr(p) {}
    BSTArrayIterator_1400b4e40(const BSTArrayIterator_1400b4e40& other) : ptr(other.ptr) {}
    LinkedRefChild_1400b4e40* ptr;
};

struct SmallArray_1400b4e40
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRefChild_1400b4e40* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRefChild_1400b4e40* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRefChild_1400b4e40*)&heapData;
        return heapData;
    }
    BSTArrayIterator_1400b4e40 FUN_1400b4e40(BSTArrayIterator_1400b4e40 aWhere);
};

void FUN_1400b4780(SmallArray_1400b4e40* self, uint32_t index, uint32_t count);

BSTArrayIterator_1400b4e40 SmallArray_1400b4e40::FUN_1400b4e40(BSTArrayIterator_1400b4e40 aWhere)
{
    BSTArrayIterator_1400b4e40 where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    FUN_1400b4780(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator_1400b4e40(0);
    return BSTArrayIterator_1400b4e40(Data() + index);
}
}   // namespace f4m_1400b4e40

// @f4 0x1400b4ed0
namespace f4m_1400b4ed0 {
// src: PC_PDB_2019 0x1400b4ed0
class RefrInteraction;
// src: PC_PDB_2019 0x1400b4ed0
struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object.
// src: PC_PDB_2019 BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>
template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* pPtr;  // 00
};

// A position in an array whose elements may not be changed through it.
// src: PC_PDB_2019 BSTArrayConstIterator<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount> >
template <class T>
class BSTArrayConstIterator
{
public:
	BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
	BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}

	const T* pCurrent;  // 00
};

// The number of elements from one position to another.
template <class T>
inline ptrdiff_t operator-(BSTArrayConstIterator<T> aLeft, BSTArrayConstIterator<T> aRight)
{
	return aLeft.pCurrent - aRight.pCurrent;
}

// A position in an array.
// src: PC_PDB_2019 BSTArrayIterator<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount> >
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
	BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
	BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
};

// The engine's dynamic array: the allocator's block, then the element count.
// src: PC_PDB_2019 0x1400b4ed0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<T> iterator;

	// src: PC_PDB_2019 0x1400b4800
	void Remove(uint32_t aiIndex, uint32_t aiHowMany);

	// The first element of the block.
	T* GetData() { return static_cast<T*>(this->data); }
	// The position of the first element.
	iterator begin() { return iterator(GetData()); }

	// Removes the element at a position and returns the position of the element that followed it, or an empty
	// position when the array is left with no elements.
	// src: PC_PDB_2019 0x1400b4ed0
	iterator RemoveAt(iterator aWhere)
	{
		uint32_t index = static_cast<uint32_t>(aWhere - begin());
		Remove(index, 1);
		if (this->size == 0)
			return iterator(0);
		return iterator(GetData() + index);
	}
};

template BSTArrayIterator<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> >
BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(
	BSTArrayIterator<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> > aWhere);
}   // namespace f4m_1400b4ed0

// @f4 0x1400b4f40
namespace f4m_1400b4f40 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400b4f40(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESFormPtrArray::FUN_1400b4f40(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(TESForm*));
    size -= count;
}
}   // namespace f4m_1400b4f40

// @f4 0x1400b4fa0
namespace f4m_1400b4fa0 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1400b4fa0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSKeywordPtrArray::FUN_1400b4fa0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSKeyword*));
    size -= count;
}
}   // namespace f4m_1400b4fa0
