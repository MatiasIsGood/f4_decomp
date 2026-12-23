// src/f4staging/f4blk_141ca0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>

// @f4 0x141cab070
namespace f4m_141cab070 {
// src: PC_PDB_2019 0x141cab070

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    float x, y, z;
};
extern "C" const NiPoint3 DAT_145c08da0;
class NiBound
{
public:
    NiBound() : m_kCenter(DAT_145c08da0), m_iRadiusAsInt(0) {}
    void Set(const NiPoint3& center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class BSMultiBoundShape
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool GetNiBound(NiBound*);
};
template<class T> class NiPointer
{
public:
    T* ptr;
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};
class BSMultiBound
{
public:
    unsigned char prefix[0x18];
    NiPointer<BSMultiBoundShape> spShape;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeBound[0xa8];
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
    T& operator[](unsigned int i) const { return data[i]; }
};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeTail[8];
};
class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
    unsigned char boundTail[8];
};
template<class T> class NiTPointerList
{
public:
    struct Item { Item* next; Item* prev; T element; };
    Item* head;
    Item* tail;
    unsigned int size;
    T& GetNext(Item*& pos) const
    {
        T& value = pos->element;
        pos = pos->next;
        return value;
    }
};
class BSPortal;
class BSOcclusionShape;
class BSLight;
template<class T, class Alloc> class BSTArray : public Alloc, public BSTArrayBase {};
class BSMultiBoundRoom : public BSMultiBoundNode
{
public:
    virtual void UpdateWorldBound();
    NiTPointerList<BSPortal*> kPortalList;
    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<NiPointer<BSMultiBound> > kJoinedMultiBoundList;
    BSTArray<BSLight*,BSTArrayHeapAllocator> kLights;
};
static_assert(sizeof(BSMultiBoundRoom) == 0x1b0, "BSMultiBoundRoom layout");
void BSMultiBoundRoom::UpdateWorldBound()
{
    if (spMultiBound && spMultiBound->spShape)
    {
        spMultiBound->spShape->GetNiBound(&worldBound);
        if (kJoinedMultiBoundList.size)
        {
            NiTPointerList<NiPointer<BSMultiBound> >::Item* pos = kJoinedMultiBoundList.head;
            while (pos)
            {
                NiPointer<BSMultiBound>& joined = kJoinedMultiBoundList.GetNext(pos);
                BSMultiBoundShape* shape = joined->spShape;
                NiBound kjbound;
                shape->GetNiBound(&kjbound);
                worldBound.Merge(&kjbound);
            }
        }
        return;
    }

    unsigned int count = children.freeIndex;
    worldBound.m_iRadiusAsInt = 0;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
        {
            worldBound.Set(child->worldBound.m_kCenter, child->worldBound.m_fRadius);
            ++i;
            break;
        }
    }
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
            worldBound.Merge(&child->worldBound);
    }
}
}   // namespace f4m_141cab070

// @f4 0x141cab220
namespace f4m_141cab220 {
void FUN_141b99210();

void FUN_141cab220(void)
{
    FUN_141b99210();
    return;
}
}   // namespace f4m_141cab220

// @f4 0x141cab230
namespace f4m_141cab230 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141cab230: construct the array allocator and base, then return it.
void* FUN_141cab230(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141cab230

// @f4 0x141cab2e0
namespace f4m_141cab2e0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cab2e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_141cab2e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cab2e0

// @f4 0x141cab350
namespace f4m_141cab350 {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode_141cab350
{
    ListNode_141cab350* next;
    void* data;
    ListNode_141cab350* link;
};

struct NodeAllocator;

void FUN_141bb7480(NodeAllocator* allocator, ListNode_141cab350* node);

struct NodeList_141cab350
{
    ListNode_141cab350* head;
    ListNode_141cab350* tail;
    unsigned int count;
};

void FUN_141cab350(NodeList_141cab350* list)
{
    ListNode_141cab350* node = list->head;
    while (node)
    {
        ListNode_141cab350* cur = node;
        node = node->next;
        cur->link = 0;
        FUN_141bb7480(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace f4m_141cab350

// @f4 0x141cab3b0
namespace f4m_141cab3b0 {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode_141cab3b0
{
    ListNode_141cab3b0* next;
    void* data;
    ListNode_141cab3b0* link;
};

struct NodeAllocator;

void FUN_141bb7480(NodeAllocator* allocator, ListNode_141cab3b0* node);

struct NodeList_141cab3b0
{
    ListNode_141cab3b0* head;
    ListNode_141cab3b0* tail;
    unsigned int count;
};

void FUN_141cab3b0(NodeList_141cab3b0* list)
{
    ListNode_141cab3b0* node = list->head;
    while (node)
    {
        ListNode_141cab3b0* cur = node;
        node = node->next;
        cur->link = 0;
        FUN_141bb7480(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace f4m_141cab3b0

// @f4 0x141cab420
namespace f4m_141cab420 {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode_141cab420
{
    ListNode_141cab420* next;
    void* data;
    ListNode_141cab420* link;
};

struct NodeAllocator;

void FUN_141bb7480(NodeAllocator* allocator, ListNode_141cab420* node);

struct NodeList_141cab420
{
    ListNode_141cab420* head;
    ListNode_141cab420* tail;
    unsigned int count;
};

void FUN_141cab420(NodeList_141cab420* list)
{
    ListNode_141cab420* node = list->head;
    while (node)
    {
        ListNode_141cab420* cur = node;
        node = node->next;
        cur->link = 0;
        FUN_141bb7480(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace f4m_141cab420

// @f4 0x141cab480
namespace f4m_141cab480 {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode_141cab480
{
    ListNode_141cab480* next;
    void* data;
    ListNode_141cab480* link;
};

struct NodeAllocator;

void FUN_141bb7480(NodeAllocator* allocator, ListNode_141cab480* node);

struct NodeList_141cab480
{
    ListNode_141cab480* head;
    ListNode_141cab480* tail;
    unsigned int count;
};

void FUN_141cab480(NodeList_141cab480* list)
{
    ListNode_141cab480* node = list->head;
    while (node)
    {
        ListNode_141cab480* cur = node;
        node = node->next;
        cur->link = 0;
        FUN_141bb7480(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace f4m_141cab480

// @f4 0x141cab4f0
namespace f4m_141cab4f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141caab20(void*, int);

void* FUN_141cab4f0(void* apArg1, int apArg2)
{
    FUN_141caab20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cab4f0

// @f4 0x141cab580
namespace f4m_141cab580 {
extern "C" void* FUN_141bb7450(void* self);

struct List_141cab580 {
    void* head;
    void* tail;
    uint32_t count;
    uint32_t pad14;
};

struct Node_141cab580 {
    Node_141cab580* next;
    Node_141cab580* prev;
    void* value;
};

extern "C" void FUN_141cab580(List_141cab580* self, void** value)
{
    Node_141cab580* node = static_cast<Node_141cab580*>(FUN_141bb7450(reinterpret_cast<uint8_t*>(self) + 0x10));
    node->value = *value;
    node->next = nullptr;
    node->prev = static_cast<Node_141cab580*>(self->tail);
    if (self->tail != nullptr) {
        static_cast<Node_141cab580*>(self->tail)->next = node;
    } else {
        self->head = node;
    }
    self->count++;
    self->tail = node;
}
}   // namespace f4m_141cab580

// @f4 0x141cab5e0
namespace f4m_141cab5e0 {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cab5e0

// @f4 0x141cab610
namespace f4m_141cab610 {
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

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (FUN_141bb7480).
struct EntryList
{
	void* m_head;  // 00

	void FUN_141bb7480(ListEntry* a_entry);
};

struct EntryListOwner_141cab610
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10

	void FUN_141cab610(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner_141cab610::FUN_141cab610(ListEntry* a_entry)
{
	NiRefObject* old = a_entry->m_object10.m_object;
	if (old) {
		a_entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.FUN_141bb7480(a_entry);
}
}   // namespace f4m_141cab610

// @f4 0x141cab6a0
namespace f4m_141cab6a0 {
struct NiRTTI;
extern const NiRTTI DAT_145fff0b8;

class BSMultiBoundRoom {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundRoom::GetRTTI() const
{
    return &DAT_145fff0b8;
}
}   // namespace f4m_141cab6a0

// @f4 0x141cab6b0
namespace f4m_141cab6b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* FUN_141bb7450(void*) throw();

void FUN_141cab6b0(Object* apArg1)
{
    FUN_141bb7450(&apArg1->m10);
}
}   // namespace f4m_141cab6b0

// @f4 0x141cab6c0
namespace f4m_141cab6c0 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* FUN_141cab6c0(Obj* self) { return self->m_value; }
}   // namespace f4m_141cab6c0

// @f4 0x141cab6d0
namespace f4m_141cab6d0 {
class BSOcclusionShape;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class NiTPointerAllocator {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape*> ShapeList;

// src: PC_PDB_2019 0x141cab6d0
template <>
BSOcclusionShape* ShapeList::Remove(BSOcclusionShape* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace f4m_141cab6d0

// @f4 0x141cab720
namespace f4m_141cab720 {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode_141cab720
{
    ListNode_141cab720* next;
    void* data;
    ListNode_141cab720* link;
};

struct NodeAllocator;

void FUN_141bb7480(NodeAllocator* allocator, ListNode_141cab720* node);

struct NodeList_141cab720
{
    ListNode_141cab720* head;
    ListNode_141cab720* tail;
    unsigned int count;
};

void FUN_141cab720(NodeList_141cab720* list)
{
    ListNode_141cab720* node = list->head;
    while (node)
    {
        ListNode_141cab720* cur = node;
        node = node->next;
        cur->link = 0;
        FUN_141bb7480(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace f4m_141cab720

// @f4 0x141cab780
namespace f4m_141cab780 {
// Ref-counted object; the release path is the engine's
// DecRefCount(): atomic decrement, DeleteThis() at zero.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08

    void DecRefCount()
    {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0)
            DeleteThis();
    }
};

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_spObject;  // +0x10
};

// Node storage of the list.
struct NiTListPool
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTList
{
    NiTListItem* m_pkFirst;   // +0x00
    NiTListItem* m_pkLast;    // +0x08
    NiTListPool m_kPool;      // +0x10
};

extern void FUN_141bb7480(NiTListPool* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void FUN_141cab780(NiTList* list)
{
    NiTListItem* next = list->m_pkFirst;
    while (next)
    {
        NiTListItem* item = next;
        next = next->m_pkNext;

        if (item->m_spObject)
        {
            NiRefObject* object = item->m_spObject;
            item->m_spObject = 0;
            object->DecRefCount();
        }

        FUN_141bb7480(&list->m_kPool, item);
    }

    list->m_kPool.m_uiCount = 0;
    list->m_pkFirst = 0;
    list->m_pkLast = 0;
}
}   // namespace f4m_141cab780

// @f4 0x141cab7f0
namespace f4m_141cab7f0 {
struct ListItem;

// Node of a doubly linked pointer list (NiTPointerList layout).
struct ListNode
{
    ListNode* next;
    ListNode* prev;  // 0x08
    ListItem* item;  // 0x10
};

// The list's node allocator; the element count is its first field.
struct NodeAllocator
{
    uint32_t count;
};

// Doubly linked list of item pointers.
struct PointerList
{
    ListNode* head;
    ListNode* tail;           // 0x08
    NodeAllocator allocator;  // 0x10

    ListItem* FUN_141cab7f0();
};

void FUN_141bb7480(NodeAllocator* allocator, ListNode* node);

// Unlinks the first node, returns it to the allocator and hands back its item.
ListItem* PointerList::FUN_141cab7f0()
{
    ListNode* node = head;
    head = node->next;
    if (head)
        head->prev = 0;
    else
        tail = 0;
    ListItem* item = node->item;
    node->item = 0;
    FUN_141bb7480(&allocator, node);
    --allocator.count;
    return item;
}
}   // namespace f4m_141cab7f0

// @f4 0x141cab840
namespace f4m_141cab840 {
class BSOcclusionShape;

typedef void* NiTListIterator;

class BSPointerAllocator
{
public:
    void Deallocate(void* apMemory);

    uint32_t m_uiCount;     // 0x00 (list count lives in the allocator base)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T RemovePos(NiTListIterator& kPos);

    NiTListItem<T>* m_pkHead;       // 0x00
    NiTListItem<T>* m_pkTail;       // 0x08
    TheAllocator m_kAllocator;      // 0x10

    void FreeNode(NiTListItem<T>* pkNode)
    {
        pkNode->m_element = 0;
        m_kAllocator.Deallocate(pkNode);
        --m_kAllocator.m_uiCount;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = pkNode->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = pkNode->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }
};

// src: PC_PDB_2019 0x141cab840
template <>
BSOcclusionShape* NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape*>::RemovePos(NiTListIterator& kPos)
{
    NiTListItem<BSOcclusionShape*>* pkPos = (NiTListItem<BSOcclusionShape*>*)kPos;
    if (pkPos == m_pkHead)
    {
        kPos = pkPos->m_pkNext;
        return RemoveHead();
    }
    if (pkPos == m_pkTail)
    {
        kPos = 0;
        return RemoveTail();
    }
    NiTListItem<BSOcclusionShape*>* pkPrev = pkPos->m_pkPrev;
    NiTListItem<BSOcclusionShape*>* pkNext = pkPos->m_pkNext;
    kPos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    BSOcclusionShape* element = pkPos->m_element;
    FreeNode(pkPos);
    return element;
}
}   // namespace f4m_141cab840

// @f4 0x141cab910
namespace f4m_141cab910 {
struct Node
{
    Node* next;
    Node* prev;
    void* value;
};

struct List
{
    Node* first;
    Node* last;
    uint32_t count;
};

void FUN_141bb7480(uint32_t* count, Node* node);

void* FUN_141cab910(List* list)
{
    Node* node = list->last;
    Node* prev = node->prev;
    list->last = prev;
    if (prev)
        prev->next = nullptr;
    else
        list->first = nullptr;
    void* value = node->value;
    node->value = nullptr;
    FUN_141bb7480(&list->count, node);
    --list->count;
    return value;
}
}   // namespace f4m_141cab910

// @f4 0x141cab970
namespace f4m_141cab970 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);
struct Clone;struct Transform {unsigned x,y,z,w;};
struct Object {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void SetTransform(const Transform*);void* field8;void* field10;void* field18;Transform transform;unsigned field30,field34,field38;Object* FUN_141cabc10();void FUN_141cc2c20(Object*,Clone*);Object* FUN_141cab970(Clone*);};
Object* Object::FUN_141cab970(Clone* clone){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);Object* result=(Object*)DAT_1438cc980.Allocate(0x40,16,true);if(result)result=result->FUN_141cabc10();else result=0;FUN_141cc2c20(result,clone);result->SetTransform(&transform);result->field30=field30;result->field34=field34;result->field38=field38;return result;}
}   // namespace f4m_141cab970

// @f4 0x141caba20
namespace f4m_141caba20 {
extern "C" void FUN_141cc2c20(void* self);

struct VTable_141caba20 {
    uint64_t unk_field_1[48];
    void (*func180)(void* self, void* arg);
};

struct Obj_141caba20 {
    uint64_t unk_field_2[6];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" void FUN_141caba20(Obj_141caba20* self, void* other)
{
    FUN_141cc2c20(self);
    VTable_141caba20* vt = *reinterpret_cast<VTable_141caba20**>(other);
    vt->func180(other, reinterpret_cast<uint8_t*>(self) + 0x20);
    Obj_141caba20* o = reinterpret_cast<Obj_141caba20*>(other);
    o->unk30 = self->unk30;
    o->unk34 = self->unk34;
    o->unk38 = self->unk38;
}
}   // namespace f4m_141caba20

// @f4 0x141caba70
namespace f4m_141caba70 {
// Reads an axis-aligned multi-bound: its base shape data, then its position and its extent.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void FUN_141b8f960(NiStream& stream);   // reads the point

    float x;
    float y;
    float z;
};

// src: RTTI (BSMultiBoundShape)
class BSMultiBoundShape
{
public:
    void FUN_141cc2bb0(NiStream& stream);   // BSMultiBoundShape::LoadBinary, the base class's own

    unsigned char unknown000[0x20];
};

// src: RTTI (BSMultiBoundAABB); its fields as the NIF format names them (NifTools nif.xml).
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    void FUN_141caba70(NiStream& stream);

    NiPoint3 position;
    unsigned char unknown02C[0x4];
    NiPoint3 extent;
};

void BSMultiBoundAABB::FUN_141caba70(NiStream& stream)
{
    BSMultiBoundShape::FUN_141cc2bb0(stream);
    position.FUN_141b8f960(stream);
    extent.FUN_141b8f960(stream);
}
}   // namespace f4m_141caba70

// @f4 0x141cabab0
namespace f4m_141cabab0 {
void FUN_141cc2bc0();

void FUN_141cabab0(void)
{
    FUN_141cc2bc0();
    return;
}
}   // namespace f4m_141cabab0

// @f4 0x141cabac0
namespace f4m_141cabac0 {
unsigned char FUN_141cc2bd0();

bool FUN_141cabac0()
{
    unsigned char result = FUN_141cc2bd0();
    return result != 0;
}
}   // namespace f4m_141cabac0

// @f4 0x141cabae0
namespace f4m_141cabae0 {
struct Object;

struct Member20_Object
{
	char data[0x10];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
	Member30_Object k30;
};

void FUN_141cc2bf0();
void FUN_141b8f9f0(void*, unsigned __int64);

void FUN_141cabae0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141cc2bf0();
	FUN_141b8f9f0(&apThis->k20, auiArg1);
	FUN_141b8f9f0(&apThis->k30, auiArg1);
}
}   // namespace f4m_141cabae0

// @f4 0x141cabbb0
namespace f4m_141cabbb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Object_141cabbb0
{
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }
    char data[0x40];
};

Object_141cabbb0* FUN_141cabc10(void* memory);

Object_141cabbb0* FUN_141cabbb0()
{
    void* memory = new Object_141cabbb0;
    if (memory)
        return FUN_141cabc10(memory);
    return 0;
}
}   // namespace f4m_141cabbb0

// @f4 0x141cabc10
namespace f4m_141cabc10 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	float f20;
	float f24;
	float f28;
	char pad2c[0x4];
	float f30;
	float f34;
	float f38;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void* DAT_142c5b038[];
void FUN_141cc2c50();

Object* FUN_141cabc10(Object* apThis)
{
	FUN_141cc2c50();
	apThis->pVtable = DAT_142c5b038;
	apThis->f20 = DAT_145c08da0;
	apThis->f24 = DAT_145c08da4;
	apThis->f28 = DAT_145c08da8;
	apThis->f30 = DAT_145c08da0;
	float v0 = DAT_145c08da4;
	apThis->f34 = v0;
	apThis->f38 = DAT_145c08da8;
	return apThis;
}
}   // namespace f4m_141cabc10

// @f4 0x141cabc90
namespace f4m_141cabc90 {
class BSMultiBoundAABB;

unsigned int FUN_141cabc90(const BSMultiBoundAABB*)
{
    return 0x1u;
}
}   // namespace f4m_141cabc90

// @f4 0x141cabca0
namespace f4m_141cabca0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To20And4To24And8To28(uint32_t* dest, const uint32_t* src) {
    dest[8] = src[0];
    dest[9] = src[1];
    dest[10] = src[2];
}
}   // namespace f4m_141cabca0

// @f4 0x141cabcc0
namespace f4m_141cabcc0 {
// src: PC_PDB_2019 (BSMultiBoundShape; only its size matters here)
class BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundShape();

    unsigned char pad_0008[0x20 - 0x8];
};

// src: PC_PDB_2019 (BSMultiBoundAABB: an axis-aligned box given by its centre and half extents, 0x40 bytes)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    void GetVertices(NiPoint3* apPoints) const;

    NiPoint3A Center;        // +0x20
    NiPoint3A HalfExtents;   // +0x30
};

// BSMultiBoundAABB::GetVertices: writes the box's eight corners.
// src: PC_PDB_2019 0x141cabcc0
void BSMultiBoundAABB::GetVertices(NiPoint3* apPoints) const
{
    float fMaxX = Center.x + HalfExtents.x;
    float fMinX = Center.x - HalfExtents.x;
    float fMaxY = Center.y + HalfExtents.y;
    float fMinY = Center.y - HalfExtents.y;
    float fMaxZ = Center.z + HalfExtents.z;
    float fMinZ = Center.z - HalfExtents.z;

    apPoints[0].x = fMaxX;
    apPoints[0].y = fMaxY;
    apPoints[0].z = fMaxZ;
    apPoints[1].x = fMaxX;
    apPoints[1].y = fMaxY;
    apPoints[1].z = fMinZ;
    apPoints[2].x = fMaxX;
    apPoints[2].y = fMinY;
    apPoints[2].z = fMaxZ;
    apPoints[3].x = fMaxX;
    apPoints[3].y = fMinY;
    apPoints[3].z = fMinZ;
    apPoints[4].x = fMinX;
    apPoints[4].y = fMaxY;
    apPoints[4].z = fMaxZ;
    apPoints[5].x = fMinX;
    apPoints[5].y = fMaxY;
    apPoints[5].z = fMinZ;
    apPoints[6].x = fMinX;
    apPoints[6].y = fMinY;
    apPoints[6].z = fMaxZ;
    apPoints[7].x = fMinX;
    apPoints[7].y = fMinY;
    apPoints[7].z = fMinZ;
}
}   // namespace f4m_141cabcc0

// @f4 0x141cabd90
namespace f4m_141cabd90 {
// src: PC_PDB_2019 0x141cabd90

using namespace DirectX;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};

class BSMultiBoundShape
{
public:
    enum BSMBIntersectResult { None, Partial, ContainsTarget };
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
private:
    unsigned char state[0x10];
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual BSMBIntersectResult CheckBound(const NiBound& aTargetBound) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};
static_assert(sizeof(BSMultiBoundAABB) == 0x40, "BSMultiBoundAABB layout");

inline XMVECTOR RepeatXInW(FXMVECTOR v)
{
    XMVECTORI32 lanes = {v.m128_i32[0], v.m128_i32[1], v.m128_i32[2], v.m128_i32[0]};
    return lanes.v;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundAABB::CheckBound(const NiBound& aTargetBound) const
{
    XMVECTOR extents = _mm_loadu_ps(reinterpret_cast<const float*>(&HalfExtents));
    XMVECTOR bound = _mm_loadu_ps(reinterpret_cast<const float*>(&aTargetBound));
    XMVECTOR radius = XMVectorSplatW(bound);
    XMVECTOR center = _mm_loadu_ps(reinterpret_cast<const float*>(&Center));
    XMVECTOR offset = XMVectorAbs(XMVectorSubtract(bound, center));

    XMVECTOR inner = XMVectorSubtract(offset, XMVectorSubtract(extents, radius));
    XMVECTOR outer = XMVectorSubtract(offset, XMVectorAdd(extents, radius));
    inner = RepeatXInW(inner);
    outer = RepeatXInW(outer);
    uint32_t innerFlags = XMVector4GreaterR(inner, XMVectorZero());
    uint32_t outerFlags = XMVector4GreaterR(outer, XMVectorZero());
    if ((innerFlags & XM_CRMASK_CR6FALSE) != 0)
        return ContainsTarget;
    return (outerFlags & XM_CRMASK_CR6FALSE) != 0 ? Partial : None;
}
}   // namespace f4m_141cabd90
