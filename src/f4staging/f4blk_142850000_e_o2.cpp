// src/f4staging/f4blk_142850000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14285e8f0
namespace f4m_14285e8f0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14285e8f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14285e8f0

// @f4 0x14285e980
namespace f4m_14285e980 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14285e980(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14285e980

// @f4 0x14285e9a0
namespace f4m_14285e9a0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14285e9a0(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14285e9a0

// @f4 0x14285e9d0
namespace f4m_14285e9d0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_14285e9d0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_14285e9d0

// @f4 0x14285ea60
namespace f4m_14285ea60 {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t FUN_14285ea60(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.  src: reasoned name
int32_t BSTPointerArray::FUN_14285ea60(void* const& item, uint32_t startIndex) const
{
    int32_t index = -1;
    for (uint32_t i = startIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14285ea60

// @f4 0x14285eab0
namespace f4m_14285eab0 {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_14285eab0(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14285eab0

// @f4 0x14285eb00
namespace f4m_14285eb00 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14285eb00: construct the array allocator and base, then return it.
void* FUN_14285eb00(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14285eb00

// @f4 0x14285eb20
namespace f4m_14285eb20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14285eb20: construct the array allocator and base, then return it.
void* FUN_14285eb20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14285eb20

// @f4 0x14285eb60
namespace f4m_14285eb60 {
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

// The member at +0x10: a word cleared on construction; FUN_141bb7450 takes a cleared entry from the shared queue.
struct EntryQueueRef
{
	int m_unk00;  // 00

	ListEntry* FUN_141bb7450();
};

// An owner with a current entry at +0x18, built by FUN_14285eb60.
struct CurrentEntryHolder
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryQueueRef m_queue;  // 10
	ListEntry* m_current;  // 18

	CurrentEntryHolder* FUN_14285eb60(const NiPointer<NiRefObject>* a_object);
};

// Clears the first fields, takes a fresh entry as the current one and gives it a counted reference to a_object.
CurrentEntryHolder* CurrentEntryHolder::FUN_14285eb60(const NiPointer<NiRefObject>* a_object)
{
	m_queue.m_unk00 = 0;
	m_unk00 = 0;
	m_unk08 = 0;
	ListEntry* entry = m_queue.FUN_141bb7450();
	m_current = entry;
	NiRefObject* old = entry->m_object10.m_object;
	NiRefObject* object = a_object->m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		entry->m_object10.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	return this;
}
}   // namespace f4m_14285eb60

// @f4 0x14285ebf0
namespace f4m_14285ebf0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14285ebf0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_14285ebf0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14285ebf0

// @f4 0x14285ec30
namespace f4m_14285ec30 {
struct BSPortal;  // BSPortal
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPortal*, BSTArrayHeapAllocator>
struct BSPortalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14285ec30();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPortalPtrArray::FUN_14285ec30()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14285ec30

// @f4 0x14285ec90
namespace f4m_14285ec90 {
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

// An owner whose current entry sits at +0x18 and whose list is at +0x10.
struct CurrentEntryOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10
	ListEntry* m_current;  // 18

	void* FUN_14285ec90();
	void* FUN_14285f5a0();
};

// Drops the current entry's pointer at +0x10 (set to null, the old object released), hands the entry to the list at
// +0x10, then FUN_14285f5a0 on this.
void* CurrentEntryOwner::FUN_14285ec90()
{
	ListEntry* entry = m_current;
	NiRefObject* old = entry->m_object10.m_object;
	if (old) {
		entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.FUN_141bb7480(entry);
	return FUN_14285f5a0();
}
}   // namespace f4m_14285ec90

// @f4 0x14285ed10
namespace f4m_14285ed10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14285ed10(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_14285ed10

// @f4 0x14285edd0
namespace f4m_14285edd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_14285aac0(void*, int);

void* FUN_14285edd0(void* apArg1, int apArg2)
{
    FUN_14285aac0(apArg1, apArg2);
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
}   // namespace f4m_14285edd0

// @f4 0x14285ee70
namespace f4m_14285ee70 {
// Allocates one list node from the owner's pool at +0x10.  src: reasoned name
extern "C" void* FUN_141bb7450(void* pool);

// Reference-counted value held by a node.  src: reasoned name
struct Ref {
    void** vtable;      // +0
    volatile long refs; // +8
};

struct RefVtbl {
    void* pad000;
    void (*release)(Ref* self);     // +8
};

// Doubly-linked list node.  src: reasoned name
struct Node {
    Node* next;         // +0
    Node* prev;         // +8
    Ref* value;         // +0x10
};

// Owner of the linked list.  src: reasoned name
struct Owner {
    Node* head;         // +0
    Node* tail;         // +8
    uint32_t count;     // +0x10
    char pad014[4];
    char pool[0x10];    // +0x14 (allocator state starts at +0x10)
};

// Pushes a new node holding the value onto the front of the list.  src: reasoned name
void FUN_14285ee70(Owner* self, Ref** value)
{
    Node* node = (Node*)FUN_141bb7450((char*)self + 0x10);

    Ref* old = node->value;
    Ref* nv = *value;
    if (old != nv) {
        if (nv)
            _InterlockedIncrement(&nv->refs);
        node->value = nv;
        if (old) {
            long refs = _InterlockedDecrement(&old->refs);
            if (refs == 0)
                ((RefVtbl*)old->vtable)->release(old);
        }
    }

    node->prev = 0;
    node->next = self->head;
    if (self->head)
        self->head->prev = node;
    else
        self->tail = node;
    self->count++;
    self->head = node;
}
}   // namespace f4m_14285ee70

// @f4 0x14285ef60
namespace f4m_14285ef60 {
struct RefObject {
    virtual void slot0();
    virtual void DeleteThis();
    long refCount;
};

struct ListNode {
    ListNode* next;
    ListNode* previous;
    RefObject* item;
};

struct List {
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

extern ListNode* FUN_141bb7450(unsigned int* pool);

// Appends a node holding a counted reference to the list.
void FUN_14285ef60(List* list, RefObject** value)
{
    ListNode* node = FUN_141bb7450(&list->count);
    RefObject* old = node->item;
    RefObject* item = *value;
    if (old != item) {
        if (item) {
            _InterlockedIncrement(&item->refCount);
        }
        node->item = item;
        if (old) {
            unsigned int newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0) {
                old->DeleteThis();
            }
        }
    }
    node->next = 0;
    node->previous = list->tail;
    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    ++list->count;
    list->tail = node;
}
}   // namespace f4m_14285ef60

// @f4 0x14285eff0
namespace f4m_14285eff0 {
struct Member_FUN_14285eff0 {
    void* value;
};

struct Object_FUN_14285eff0 {
    void* unk00;
    uint32_t kind;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    Member_FUN_14285eff0 member;
};

struct Node_FUN_14285eff0 {
    Node_FUN_14285eff0* next;
    void* unk08;
    Object_FUN_14285eff0* object;
};

struct Manager_FUN_14285eff0 {
    void* unk00;
};

typedef void (*Hook_FUN_14285eff0)(Object_FUN_14285eff0*);
extern Hook_FUN_14285eff0 DAT_146721a68;

void FUN_14285f0e0(Manager_FUN_14285eff0* self);
void FUN_1428b9b50(Member_FUN_14285eff0* member, void* arg);
void FUN_14285f7b0(Manager_FUN_14285eff0* self, Object_FUN_14285eff0* object, Node_FUN_14285eff0* node);

void FUN_14285eff0(Manager_FUN_14285eff0* self, Node_FUN_14285eff0** list, void* arg) {
    FUN_14285f0e0(self);
    while (*list) {
        Node_FUN_14285eff0* node = *list;
        *list = node->next;
        Object_FUN_14285eff0* object = node->object;
        if (object) {
            FUN_1428b9b50(&object->member, arg);
            if (object->kind == 1 && DAT_146721a68) {
                DAT_146721a68(object);
            }
            FUN_14285f7b0(self, object, node);
        }
    }
}
}   // namespace f4m_14285eff0
