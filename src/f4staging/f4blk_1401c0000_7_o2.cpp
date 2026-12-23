// src/f4staging/f4blk_1401c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1401c7050
namespace f4m_1401c7050 {
struct Node_1401c7050;
struct Leaf_1401c7050;

class Object_1401c7050 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1401c7050* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1401c7050* unk40();
};

struct Node_1401c7050 {
    uint8_t unk00[0x128];
    Object_1401c7050** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

extern void* DAT_1458d4660;

void FUN_140181e20(void* manager, Leaf_1401c7050* leaf);

int FUN_1401c7050(Object_1401c7050* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401c7050* leaf = object->unk40()) {
            FUN_140181e20(DAT_1458d4660, leaf);
        } else if (Node_1401c7050* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401c7050* child = node->children[i];
                result = FUN_1401c7050(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c7050

// @f4 0x1401c7120
namespace f4m_1401c7120 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1401c5700(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1401c7120(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1401c5700(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1401c7120(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401c7120

// @f4 0x1401c7230
namespace f4m_1401c7230 {
void FUN_1402f7b50(void* apThis);

void* FUN_1401c7230(void* apThis)
{
	FUN_1402f7b50(apThis);
	return apThis;
}
}   // namespace f4m_1401c7230

// @f4 0x1401c7250
namespace f4m_1401c7250 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1402f7b50(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_1401c7250(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_1402f7b50(auiArg0, apArg1->u0, apArg1->u8);
	return auiArg0;
}
}   // namespace f4m_1401c7250

// @f4 0x1401c7270
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401c7270 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1401c7270(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401c7270
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c72e0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401c72e0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1401c72e0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401c72e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401c7580
namespace f4m_1401c7580 {
class TESForm;
class TESObjectREFR;
class BGSArtObject;
class NiAVObject;
class TESEffectShader;
class OwnedController;

struct RefCountedNiObject {
    char pad00[8];
    volatile long refCount;
};

struct BSPointerHandleTESObjectREFR {
    uint64_t value;
};

extern "C" uint32_t FUN_14000a8a0(BSPointerHandleTESObjectREFR* result, TESObjectREFR* target);
extern "C" void FUN_140c7d550(OwnedController* controller, TESObjectREFR* target);
extern "C" void FUN_140c7d460(OwnedController* controller);

extern uint32_t DAT_1438cce04;
extern void* DAT_142c5d9b8;

class ReferenceEffectController {
public:
    void* vtable;
};

class OwnedController : public ReferenceEffectController {
public:
    OwnedController(TESObjectREFR* apTarget, BGSArtObject* apArt, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride);

    TESEffectShader* pShader;
    BGSArtObject* pArt;
    NiAVObject* spAttachRootOverride;
    BSPointerHandleTESObjectREFR hTarget;
    BSPointerHandleTESObjectREFR hFacingTarget;
};

// src: PC_PDB_2019 0x1401c7580
OwnedController::OwnedController(TESObjectREFR* apTarget, BGSArtObject* apArt, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride)
{
    ReferenceEffectController::vtable = &DAT_142c5d9b8;
    pShader = nullptr;
    pArt = apArt;
    spAttachRootOverride = apAttachRootOverride;
    if (apAttachRootOverride) {
        _InterlockedIncrement(&((RefCountedNiObject*)apAttachRootOverride)->refCount);
    }
    hTarget.value = 0;
    uint32_t handleValue;
    if (apFacingTarget && (*(uint32_t*)((uint8_t*)apFacingTarget + 0x28) & 0x3ff) == 0) {
        handleValue = DAT_1438cce04;
    }
    else {
        BSPointerHandleTESObjectREFR result;
        FUN_14000a8a0(&result, apFacingTarget);
        handleValue = (uint32_t)result.value;
    }
    *(uint32_t*)((uint8_t*)this + 0x24) = handleValue;
    FUN_140c7d550(this, apTarget);
    FUN_140c7d460(this);
}
}   // namespace f4m_1401c7580

// @f4 0x1401c7680
namespace f4m_1401c7680 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<NiAVObject>, BSScrapArrayAllocator>
struct NiPointerNiAVObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401c7680();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerNiAVObjectArray::FUN_1401c7680()
{
    if (data) {
        NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiAVObject>();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401c7680

// @f4 0x1401c7780
namespace f4m_1401c7780 {
extern "C" {
    void FUN_1401952f0(void* param);
    void FUN_140195230(void* param);
}

void FUN_1401c7780(void* param) {
    FUN_1401952f0((uint8_t*)param + 0x38);
    FUN_140195230((uint8_t*)param + 8);
}
}   // namespace f4m_1401c7780

// @f4 0x1401c77a0
namespace f4m_1401c77a0 {
class NiNode;

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryBucketQueue<ModelEntry, 512> ReleaseQueue;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

extern "C" ModelDB* DAT_1458cd0a0;

template <class T, class DB>
BSResource::RHandleType<T, DB>::~RHandleType() {
    T* pEntry = this->pEntry;
    if (pEntry) {
        DB* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

namespace BSModelDB {
    class HandleListHead {
    public:
        class HandleList {
        public:
            BSResource::RHandleType<ModelEntry, ModelDB> hHandle;
            HandleList* pNext;
            ~HandleList();
        };
    };
}

// src: PC_PDB_2019 0x1401c77a0
BSModelDB::HandleListHead::HandleList::~HandleList() {
}
}   // namespace f4m_1401c77a0

// @f4 0x1401c7810
namespace f4m_1401c7810 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void FUN_140c7cf30(Object* apThis);

void FUN_1401c7810(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	FUN_140c7cf30(apThis);
}
}   // namespace f4m_1401c7810

// @f4 0x1401c7840
namespace f4m_1401c7840 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_1401c7840(RefPointerSlot* target, RefPointerSlot* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return target;
}
}   // namespace f4m_1401c7840

// @f4 0x1401c7880
namespace f4m_1401c7880 {
// A reference-counted object with a virtual destructor; the count lives at +0x10.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x8];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1401c7880(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1401c7880(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1401c7880

// @f4 0x1401c78c0
namespace f4m_1401c78c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1401c78c0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401c78c0

// @f4 0x1401c7900
namespace f4m_1401c7900 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1401c7900(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401c7900

// @f4 0x1401c7940
namespace f4m_1401c7940 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1401c7940(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401c7940

// @f4 0x1401c7980
namespace f4m_1401c7980 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1401c7980(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401c7980

// @f4 0x1401c79c0
namespace f4m_1401c79c0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1401c79c0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1401c79c0

// @f4 0x1401c7bc0
namespace f4m_1401c7bc0 {
// BuildObjectArrayFunctor::operator()  // src: PDB 1.10.155

struct TESForm;
struct BIPED_OBJECT;

struct BGSObjectInstance {
    TESForm* pObject;  // src: PDB 1.10.155
};

struct BIPOBJECT {
    BGSObjectInstance Parent;  // src: PDB 1.10.155
};

struct TESFormVTbl {
    unsigned char reserved[0x170];
    unsigned char (*IsBoundObject)(TESForm* self, const BIPED_OBJECT* object);  // src: PDB 1.10.155
};

struct TESForm {
    TESFormVTbl* vtable;
};

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BGSObjectInstanceArray;

bool FUN_1401c68d0(BGSObjectInstanceArray* array, const BGSObjectInstance* item);
void FUN_1401c80e0(BGSObjectInstanceArray* array, const BGSObjectInstance* item);

struct BuildObjectArrayFunctor {
    BGSObjectInstanceArray* rObjectA;  // src: PDB 1.10.155
};

char FUN_1401c7bc0(BuildObjectArrayFunctor* self, const BIPED_OBJECT* formal, const BIPOBJECT* arObject)
{
    TESForm* form = arObject->Parent.pObject;
    if (form != nullptr && form->vtable->IsBoundObject(form, formal)) {
        BGSObjectInstanceArray* objects = self->rObjectA;
        if (!FUN_1401c68d0(objects, &arObject->Parent))
            FUN_1401c80e0(objects, &arObject->Parent);
    }
    return 1;
}
}   // namespace f4m_1401c7bc0

// @f4 0x1401c7e30
namespace f4m_1401c7e30 {
extern void* DAT_1458d4660;
void FUN_140181e20(void*);

int FUN_1401c7e30()
{
    FUN_140181e20(DAT_1458d4660);
    return 0;
}
}   // namespace f4m_1401c7e30

// @f4 0x1401c7e50
namespace f4m_1401c7e50 {
struct Node_1401c7e50 {
    void* vtable;
    uint8_t unk08[0x20];
    Node_1401c7e50* next;
};

struct List_1401c7e50 {
    Node_1401c7e50* head;
};

extern "C" void FUN_1401c7e50(List_1401c7e50* self, Node_1401c7e50* node)
{
    if (node == nullptr) {
        return;
    }
    do {
        if (node == self->head) {
            break;
        }
        void** vtbl = *reinterpret_cast<void***>(node);
        typedef void (*Fn)(Node_1401c7e50*, int);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x168 / 8]);
        fn(node, 0);
        node = node->next;
    } while (node != nullptr);
}
}   // namespace f4m_1401c7e50

// @f4 0x1401c7e90
namespace f4m_1401c7e90 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_1458cd0a0;

struct HandleBucket_1401c7e90
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
};

struct HandleRegistry_1401c7e90
{
    unsigned char pad[0x88700];
    HandleBucket_1401c7e90 buckets[512];
    unsigned uiStep;
};

struct HandleList_1401c7e90
{
    void* hHandle;
    HandleList_1401c7e90* pNext;
};

bool FUN_141b6e100(void* entry);
void FUN_14000e6f0(HandleBucket_1401c7e90* bucket, void* entry);
void FUN_141b0f450(void* cbuffer, unsigned* fence);
void FUN_141b0f2e0(void* cbuffer, void* object, bool freeMemory);

// BSModelDB::HandleListHead::HandleList::`scalar deleting destructor'  // src: PC_PDB_2019 0x1401c7e90
void* FUN_1401c7e90(HandleList_1401c7e90* object, unsigned int flags)
{
    void* entry = object->hHandle;
    if (entry != nullptr)
    {
        HandleRegistry_1401c7e90* registry =
            (HandleRegistry_1401c7e90*)DAT_1458cd0a0;
        if (FUN_141b6e100(entry))
        {
            unsigned current = registry->uiStep;
            const unsigned* pCurrent = &current;
            const unsigned& queueStep = *pCurrent + 0x1ff;
            unsigned index = queueStep & 0x1ff;
            FUN_14000e6f0(&registry->buckets[index], entry);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401c7e90

// @f4 0x1401c7f40
namespace f4m_1401c7f40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_140c7cf30(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1401c7f40(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    FUN_140c7cf30(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1401c7f40

// @f4 0x1401c7fb0
namespace f4m_1401c7fb0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140c7cf30(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401c7fb0(void* object, uint32_t flags)
{
    FUN_140c7cf30(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401c7fb0
