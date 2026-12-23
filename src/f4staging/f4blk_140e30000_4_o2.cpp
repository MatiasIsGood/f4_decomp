// src/f4staging/f4blk_140e30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x140e34070
namespace f4m_140e34070 {
struct ObjectstoAcquire;  // ObjectstoAcquire
class ScrapHeap;

// BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>
struct ObjectstoAcquireArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ObjectstoAcquireArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ObjectstoAcquire) */);
}
}   // namespace f4m_140e34070

// @f4 0x140e340b0
namespace f4m_140e340b0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, uint32_t* apFence) throw();

struct Record_140080790
{
    volatile long refCount;

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }
};
void ClearEmbeddedList(Record_140080790* p) throw();

struct ObjectstoAcquire
{
    char pad00[0x18];
    Record_140080790* pList;
    char pad20[8];
};

template <class T, class A> class BSTArray;

template <>
class BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140e340b0
void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::Clear(bool abFreeMemory)
{
    ObjectstoAcquire* items = (ObjectstoAcquire*)data;
    if (items)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t remaining = n;
            ObjectstoAcquire* it = items;
            do
            {
                Record_140080790* p = it->pList;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                {
                    ClearEmbeddedList(p);
                    delete p;
                }
                ++it;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140e340b0

// @f4 0x140e34170
namespace f4m_140e34170 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void FUN_141b111f0(Object*);

void FUN_140e34170(Object* apArg1, unsigned char apArg2)
{
    Object3* value8 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    Object4* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_140e34170

// @f4 0x140e34200
namespace f4m_140e34200 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);

struct Record_140080790 {
    long refs;
};
extern void FUN_140080790(Record_140080790*);

struct ObjectstoAcquire {
    unsigned handle;
    unsigned char state[20];
    Record_140080790* records;
    unsigned char acquisitionState[8];

    ~ObjectstoAcquire() {
        Record_140080790* old = records;
        if (old && !_InterlockedDecrement(&old->refs)) {
            FUN_140080790(old);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, old, false);
        }
    }
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140e34200
void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectstoAcquire* items = static_cast<ObjectstoAcquire*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~ObjectstoAcquire();
}
}   // namespace f4m_140e34200

// @f4 0x140e34290
namespace f4m_140e34290 {
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class EquippedItemData : public NiRefObject {};
class TESForm;
class BGSEquipSlot;

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = instanceData;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    EquippedItemData* data;

    ~EquippedItem() throw() {
        EquippedItemData* old = data;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140e34290
void BSTArray<EquippedItem, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    EquippedItem* item = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~EquippedItem();
}
}   // namespace f4m_140e34290

// @f4 0x140e34400
namespace f4m_140e34400 {
struct RefTarget_140e34400 {
    void* unk00;                         
    long refCount;                       
};

struct Element_140e34400 {
    void* unk00;                         
    void* unk08;                         
    uint64_t unk10;                      
    uint32_t unk18;                      
    uint32_t unk1c;                      
    RefTarget_140e34400* ref;            
};

struct Object_140e34400 {
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase base;                   
};

extern "C" bool FUN_141b10e10(BSTArrayBase* arrayBase, BSTArrayBase::IAllocatorFunctor& functor,
                              void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

extern "C" void FUN_1402f7bf0(Element_140e34400* destination, Element_140e34400* source);

bool FUN_140e34400(Object_140e34400* array, uint32_t index, Element_140e34400* source)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool result = FUN_141b10e10(&array->base, functor, array->allocator.data,
                                array->allocator.capacity, index, sizeof(Element_140e34400));
    if (result) {
        Element_140e34400* element = (Element_140e34400*)array->allocator.data + index;
        if (element != 0) {
            FUN_1402f7bf0(element, source);
            element->unk10 = source->unk10;
            element->unk18 = source->unk18;
            element->ref = source->ref;
            RefTarget_140e34400* retained = source->ref;
            if (retained)
                _InterlockedIncrement(&retained->refCount);
            element->ref = retained;
        }
    }
    return result;
}
}   // namespace f4m_140e34400

// @f4 0x140e344c0
namespace f4m_140e344c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140e344c0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140e344c0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 40);
}
}   // namespace f4m_140e344c0

// @f4 0x140e34540
namespace f4m_140e34540 {
struct EquippedItem;  // EquippedItem

// BSTArray<EquippedItem, BSTArrayHeapAllocator>
struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EquippedItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 40  /* sizeof(EquippedItem) */);
}
}   // namespace f4m_140e34540

// @f4 0x140e34610
namespace f4m_140e34610 {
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

void FUN_140e34810(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void FUN_140e34610(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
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
                FUN_140e34810(second, 0);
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
            FUN_140e34810(node, 0);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140e34610

// @f4 0x140e34740
namespace f4m_140e34740 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Released_140e34740
{
    virtual void* DeleteThis(uint32_t flags);
    volatile long refCount;
};

struct Counted_140e34740
{
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct Entry_140e34740
{
    void* pad00;
    Released_140e34740* object;     // 0x08
    char pad10[0x10];
    Counted_140e34740* counted;     // 0x20
};

struct Slot_140e34740
{
    Released_140e34740* object;
    char pad08[0x10];
    Counted_140e34740* counted;
    char pad20[8];
};

class EntryArray_140e34740
{
public:
    Entry_140e34740* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    BSTArrayBase base;          // 0x10

    void FUN_140e34290(uint32_t index, uint32_t count);
    void FUN_140e34740(uint32_t index, uint32_t count);
};

void EntryArray_140e34740::FUN_140e34740(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            if (base.size)
            {
                Slot_140e34740* it = reinterpret_cast<Slot_140e34740*>(reinterpret_cast<char*>(data) + 8);
                uint64_t i = base.size;
                do
                {
                    Counted_140e34740* counted = it->counted;
                    if (counted && AtomicDecrement(&counted->refCount) == 0)
                        counted->Destroy();
                    Released_140e34740* object = it->object;
                    if (object && AtomicDecrement(&object->refCount) == 0)
                        object->DeleteThis(1);
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    FUN_140e34290(index, count);
    base.MoveItems(data, index, index + count, base.size - index - count, sizeof(Entry_140e34740));
    base.size -= count;
}
}   // namespace f4m_140e34740

// @f4 0x140e34810
namespace f4m_140e34810 {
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

void FUN_140e34810(void** self, void (*fn)(void*, void*), void* ctx) {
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
                    FUN_140e34810(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140e34810

// @f4 0x140e34a20
namespace f4m_140e34a20 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e34a20(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e34a20

// @f4 0x140e34a70
namespace f4m_140e34a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e34a70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e34a70

// @f4 0x140e34ac0
namespace f4m_140e34ac0 {
// src: reasoned - clear the global flag byte at DAT_145ac7448
extern "C" char DAT_145ac7448;

void FUN_140e34ac0()
{
    DAT_145ac7448 = 0;
}
}   // namespace f4m_140e34ac0

// @f4 0x140e34ad0
namespace f4m_140e34ad0 {
// The "was empty" flag.  src: reasoned name
extern "C" uint8_t DAT_145ac7449;

// The reset counter.  src: reasoned name
extern "C" uint32_t DAT_145ac7510;

// The remembered empty state.  src: reasoned name
extern "C" bool DAT_143794c98;

// Clears the state and remembers whether it was already empty.
// src: reasoned name
void FUN_140e34ad0()
{
    DAT_143794c98 = DAT_145ac7449 == 0;

    DAT_145ac7510 = 0;
    DAT_145ac7449 = 0;
}
}   // namespace f4m_140e34ad0

// @f4 0x140e34b00
namespace f4m_140e34b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    Object2* m10;
    unsigned char m18;
    uint8_t pad19[0x3f];
    void* m58;
    uint8_t pad60[0x8];
    unsigned char m68;
    uint8_t pad69[0xf];
    void* m78;
    Object3* m80;
};

struct Object2
{
    uint8_t pad0[0x308];
    unsigned char m308;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1400aa8e0(void*);
void FUN_140e21760(void*);
void FUN_140e218b0(void*);
void FUN_140e33720(void*);
void FUN_140e605f0(void*);
void FUN_140e611a0(Object*, void*);
void FUN_140e65f50(void*, bool);
void FUN_140e6a160(void*);
void FUN_140e70e40(Object*);
void FUN_140e84950(void*);
void FUN_140e91e50(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

static inline void free_memory(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140e34b00(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        FUN_140e65f50(&apArg1->m10->m308, true);
        void* highData = apArg1->m10;
        if (highData != 0)
        {
            FUN_140e6a160(highData);
            free_memory(highData);
        }
    }
    if (apArg1->m8 != 0)
    {
        FUN_140e611a0(apArg1, apArg1->m8);
        FUN_140e70e40(apArg1);
        void* middleData = apArg1->m8;
        if (middleData != 0)
        {
            FUN_140e84950(middleData);
            free_memory(middleData);
        }
    }
    void* baseData = apArg1->m0;
    if (baseData != 0)
    {
        free_memory(baseData);
    }
    FUN_140e218b0(&apArg1->m18);
    FUN_140e605f0(apArg1);
    void* cached = apArg1->m58;
    if (cached != 0)
    {
        FUN_140e91e50(cached);
        free_memory(cached);
        (&apArg1->m58)[0] = 0;
    }
    if (apArg1->m80 != 0)
    {
        void* next;
        do
        {
            Object3* node = apArg1->m80;
            next = node->m8;
            (&node->m8)[0] = 0;
            void* listNode = apArg1->m80;
            if (listNode != 0)
            {
                FUN_1400aa8e0(listNode);
                free_memory(listNode);
            }
            (&apArg1->m80)[0] = (Object3*)next;
        } while (next != 0);
    }
    (&apArg1->m78)[0] = 0;
    FUN_140e33720(&apArg1->m68);
    FUN_140e21760(&apArg1->m18);
}
}   // namespace f4m_140e34b00

// @f4 0x140e34d00
namespace f4m_140e34d00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Counter_140e34d00 {
    Counter_140e34d00() : value(0) {}

    uint32_t value;
};

struct Part1_140e34d00 {
    uint8_t unk00[0x4c0];
};

struct Part2_140e34d00 {
    uint8_t unk00[0x5a0];
};

struct Part3_140e34d00 {
    uint8_t unk00[0x60];
};

// Lazily created sub-objects.
struct Holder_140e34d00 {
    Counter_140e34d00* counter;     // 0x00
    Part1_140e34d00* part1;         // 0x08
    Part2_140e34d00* part2;         // 0x10
    uint8_t unk18[0x40];
    Part3_140e34d00* part3;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ready;                  // 0xdf
};

Part1_140e34d00* FUN_140e83fb0(void* memory);
Part2_140e34d00* FUN_140e690c0(void* memory);
Part3_140e34d00* FUN_140e91da0(void* memory);

void FUN_140e34d00(Holder_140e34d00* holder)
{
    holder->ready = 0;
    if (holder->counter == 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 4, 0, false);
        holder->counter = memory ? new (memory) Counter_140e34d00 : 0;
    }
    if (holder->part1 == 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x4c0, 0, false);
        holder->part1 = memory ? FUN_140e83fb0(memory) : 0;
    }
    if (holder->part2 == 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x5a0, 0, false);
        holder->part2 = memory ? FUN_140e690c0(memory) : 0;
    }
    if (holder->part3 == 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
        holder->part3 = memory ? FUN_140e91da0(memory) : 0;
    }
}
}   // namespace f4m_140e34d00

// @f4 0x140e34fd0
namespace f4m_140e34fd0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Counter_140e34fd0 {
    Counter_140e34fd0() : value(0) {}

    uint32_t value;
};

struct Part1_140e34fd0 {
    uint8_t unk00[0x4c0];
};

struct Part2_140e34fd0 {
    uint8_t unk00[0x5a0];
};

struct Part3_140e34fd0 {
    uint8_t unk00[0x60];
};

// Lazily created sub-objects.
struct Holder_140e34fd0 {
    Counter_140e34fd0* counter;     // 0x00
    Part1_140e34fd0* part1;         // 0x08
    Part2_140e34fd0* part2;         // 0x10
    uint8_t unk18[0x40];
    Part3_140e34fd0* part3;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ready;                  // 0xdf
};

void FUN_140e6a160(Part2_140e34fd0* part);
void FUN_140e84950(Part1_140e34fd0* part);
void FUN_140e91e50(Part3_140e34fd0* part);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140e34fd0(Holder_140e34fd0* holder)
{
    Part2_140e34fd0* part2 = holder->part2;
    holder->ready = 2;
    if (part2) {
        FUN_140e6a160(part2);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, part2, false);
        holder->part2 = 0;
    }
    Part1_140e34fd0* part1 = holder->part1;
    if (part1) {
        FUN_140e84950(part1);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, part1, false);
        Part3_140e34fd0* part3 = holder->part3;
        holder->part1 = 0;
        if (part3) {
            FUN_140e91e50(part3);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, part3, false);
        }
        holder->part3 = 0;
    }
    if (holder->counter == 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 4, 0, false);
        holder->counter = memory ? new (memory) Counter_140e34fd0 : 0;
    }
}
}   // namespace f4m_140e34fd0
