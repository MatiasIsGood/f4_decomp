// src/f4staging/f4blk_140100000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x1401060e0
namespace f4m_1401060e0 {
extern "C" void FUN_141ca7d50(void* ptr);
extern "C" void* DAT_142c560e0;

typedef void (*FUN_VTABLE_DTOR_1401060e0)(void*, int);

struct RefCounted_1401060e0 {
    void** vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    volatile long refCount;
};

struct Object_1401060e0 {
    void** vtable;
    RefCounted_1401060e0* ptr;
};

extern "C" void FUN_1401060e0(Object_1401060e0* self)
{
    self->vtable = &DAT_142c560e0;
    RefCounted_1401060e0* p = self->ptr;
    if (p != nullptr) {
        FUN_141ca7d50(p);
    }
    RefCounted_1401060e0* q = self->ptr;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            FUN_VTABLE_DTOR_1401060e0 dtor = reinterpret_cast<FUN_VTABLE_DTOR_1401060e0>(q->vtable[0]);
            dtor(q, 1);
        }
    }
}
}   // namespace f4m_1401060e0

// @f4 0x140106130
namespace f4m_140106130 {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140106130();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELLPtrArrayScrap::FUN_140106130()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140106130

// @f4 0x140106170
namespace f4m_140106170 {
extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* memoryManager, int32_t* state);

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void DeleteThis();   // +0x08
    int32_t refCount;            // +0x08
};

// A node of the intrusive list.  src: reasoned name
struct Node {
    char pad00[8];
    Node* next;      // +0x08
};

// The owner destroyed here.  src: reasoned name
struct Owner {
    RefCounted* object;   // +0x00
    Node* head;           // +0x08
};

// Frees one node block through the memory manager.  src: reasoned name
static __forceinline void FreeNode(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
}

// Destroys the node list and releases the reference-counted object.  src: reasoned name
void FUN_140106170(Owner* self)
{
    while (self->head != NULL) {
        Node* next = self->head->next;
        self->head->next = NULL;

        Node* node = self->head;
        if (node != NULL) {
            FUN_140106170((Owner*)node);
            FreeNode(node);
        }

        self->head = next;
    }

    if (self->object != NULL) {
        RefCounted* object = self->object;
        self->object = NULL;
        long count = _InterlockedDecrement((long*)&object->refCount);
        if (count == 0)
            object->DeleteThis();
    }

    RefCounted* remaining = self->object;
    if (remaining != NULL && _InterlockedDecrement((long*)&remaining->refCount) == 0)
        remaining->DeleteThis();
}
}   // namespace f4m_140106170

// @f4 0x140106230
namespace f4m_140106230 {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140106230();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCellAttachDetachEventPtrArray::FUN_140106230()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140106230

// @f4 0x140106270
namespace f4m_140106270 {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140106270();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::FUN_140106270()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140106270

// @f4 0x1401062b0
namespace f4m_1401062b0 {
struct BGSDefaultObject;  // BGSDefaultObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401062b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDefaultObjectPtrArray::FUN_1401062b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401062b0

// @f4 0x1401062f0
namespace f4m_1401062f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401062f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401062f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401062f0

// @f4 0x140106320
namespace f4m_140106320 {
struct TESObjectCELL;  // TESObjectCELL
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140106320();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectCELLPtrArray::FUN_140106320()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140106320

// @f4 0x140106360
namespace f4m_140106360 {
struct TESObjectREFR;  // TESObjectREFR
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140106360();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectREFRPtrArray::FUN_140106360()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140106360

// @f4 0x1401063a0
namespace f4m_1401063a0 {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401063a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESActorBaseUshortArray::FUN_1401063a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401063a0

// @f4 0x1401063e0
namespace f4m_1401063e0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceState;

    void Release()
    {
        const long remaining = _InterlockedDecrement(&referenceState);
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    HandleReference& Handle()
    {
        return *reinterpret_cast<HandleReference*>(reinterpret_cast<uint8_t*>(this) + 0x20);
    }
};

struct ReferenceArray
{
    void* allocator;
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void FUN_141b10fc0(uint32_t* count);
void FUN_141b114b0(ReferenceArray* array);

void FUN_1401063e0(ReferenceArray* array)
{
    ObjectReference** entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            for (size_t remaining = count; remaining; --remaining, ++entry)
            {
                ObjectReference* reference = *entry;
                if (reference)
                    reference->Handle().Release();
            }
        }
        FUN_141b114b0(array);
        array->count = 0;
    }

    FUN_141b10fc0(&array->count);
}
}   // namespace f4m_1401063e0

// @f4 0x140106520
namespace f4m_140106520 {
struct CellAttachDetachEventSink;  // BSTEventSink<CellAttachDetachEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct CellAttachDetachEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<CellAttachDetachEvent>
struct CellAttachDetachEventSource {
    BSSpinLock lock;
    CellAttachDetachEventSinkPtrArray sinks;
    CellAttachDetachEventSinkPtrArray pendingRegisters;
    CellAttachDetachEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_140106520();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void CellAttachDetachEventSource::FUN_140106520()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_140106520

// @f4 0x1401065c0
namespace f4m_1401065c0 {
struct LoadingStatusChanged_EventSink;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct LoadingStatusChanged_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<LoadingStatusChanged::Event>
struct LoadingStatusChanged_EventSource {
    BSSpinLock lock;
    LoadingStatusChanged_EventSinkPtrArray sinks;
    LoadingStatusChanged_EventSinkPtrArray pendingRegisters;
    LoadingStatusChanged_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1401065c0();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LoadingStatusChanged_EventSource::FUN_1401065c0()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1401065c0

// @f4 0x1401066e0
namespace f4m_1401066e0 {
// A reference-counted object that deletes itself through its second virtual function.
struct RefObject1401066e0 {
    virtual void Unknown00();
    virtual void DeleteThis();

    long refCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer1401066e0 {
    ~RefPointer1401066e0();

    RefObject1401066e0* object;
};

RefPointer1401066e0::~RefPointer1401066e0()
{
    RefObject1401066e0* released = object;
    if (released && _InterlockedDecrement(&released->refCount) == 0)
        released->DeleteThis();
}
}   // namespace f4m_1401066e0

// @f4 0x140106700
namespace f4m_140106700 {
struct Ref { virtual void slot0();virtual void DeleteThis();long count; }; struct Handle { Ref* object;void FUN_140106700(); };void Handle::FUN_140106700(){ Ref* current=object; if(current && _InterlockedDecrement(&current->count)==0) current->DeleteThis(); }
}   // namespace f4m_140106700

// @f4 0x140106720
namespace f4m_140106720 {
// Release a reference and delete the object when its count reaches zero.
struct RefObject271 {
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Pointer271 {
    RefObject271* ptr;
    void FUN_140106720();
};

void Pointer271::FUN_140106720()
{
    RefObject271* object = ptr;
    if (object && !InterlockedDecrement(&object->refCount))
        object->DeleteThis();
}
}   // namespace f4m_140106720

// @f4 0x140106740
namespace f4m_140106740 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_140106740(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}
}   // namespace f4m_140106740

// @f4 0x140106760
namespace f4m_140106760 {
struct Object;
class Type_145b5be58;

struct Object
{
	void** pVtable;
};

class Type_145b5be58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*);
};

extern Type_145b5be58* DAT_145b5be58;
extern void* DAT_142c556f0[];
void FUN_14010a0a0();
void FUN_141c91ef0(Object*);

void FUN_140106760(Object* apThis)
{
	apThis->pVtable = DAT_142c556f0;
	FUN_14010a0a0();
	DAT_145b5be58->V2(apThis);
	FUN_141c91ef0(apThis);
}
}   // namespace f4m_140106760

// @f4 0x1401067e0
namespace f4m_1401067e0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1401067e0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1401067e0

// @f4 0x140106830
namespace f4m_140106830 {
// src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        const long remaining = _InterlockedDecrement(&m_uiRefCount);
        if (!remaining) {
            DeleteThis();
        }
    }

private:
    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject {};

// src: PC_PDB_2019 0x141b0f2e0, 0x141b0f450
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// src: reasoned name for access to the lazily initialized memory manager
inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: modding community
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* previous = m_pObject;
            m_pObject = object;
            if (object) {
                object->IncRefCount();
            }
            if (previous) {
                previous->DecRefCount();
            }
        }
        return *this;
    }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140106830
class TES {
public:
    class ParticleObjectCache {
    public:
        ~ParticleObjectCache() throw();

    private:
        NiPointer<NiAVObject> spModel;
        NiPointer<NiAVObject>* pspClones;
        ParticleObjectCache* pNext;
    };
};

// src: reasoned name for the count stored before a dynamically allocated clone array
struct __declspec(align(8)) CloneArrayHeader {
    int count;
};

// src: PC_PDB_2019 0x140106830
TES::ParticleObjectCache::~ParticleObjectCache() throw()
{
    spModel = 0;
    if (pspClones) {
        CloneArrayHeader* allocation = reinterpret_cast<CloneArrayHeader*>(pspClones) - 1;
        int remaining = allocation->count;
        NiPointer<NiAVObject>* end = pspClones + remaining;
        while (--remaining >= 0) {
            (--end)->~NiPointer();
        }
        MemoryManager::GetSingleton()->Deallocate(allocation, false);
    }
}
}   // namespace f4m_140106830

// @f4 0x140106940
namespace f4m_140106940 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140106940(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_140106940

// @f4 0x1401069a0
namespace f4m_1401069a0 {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1401069a0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1401069a0(RefObject* other)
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
}   // namespace f4m_1401069a0

// @f4 0x1401069e0
namespace f4m_1401069e0 {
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
RefCell42a* FUN_1401069e0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_1401069e0

// @f4 0x140106a20
namespace f4m_140106a20 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140106a20(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140106a20

// @f4 0x140106a60
namespace f4m_140106a60 {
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
RefCell42a* FUN_140106a60(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140106a60

// @f4 0x140106aa0
namespace f4m_140106aa0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140106aa0(OwnedRef** destination, OwnedRef* const* source) {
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
}   // namespace f4m_140106aa0

// @f4 0x140106ae0
namespace f4m_140106ae0 {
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
RefCell42a* FUN_140106ae0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_140106ae0

// @f4 0x140106b20
namespace f4m_140106b20 {
void FUN_141c91e10(void* object);

struct Object
{
    uint8_t unknown000[8];
    uint32_t value;
};

Object* FUN_140106b20(Object* object, uint32_t value)
{
    object->value = value;
    FUN_141c91e10(object);
    return object;
}
}   // namespace f4m_140106b20

// @f4 0x140106b40
namespace f4m_140106b40 {
struct RefPtr_140106b40 {
    void* pointee;
};

void FUN_141b41ed0(RefPtr_140106b40* self, const RefPtr_140106b40* rhs);

struct FlaggedHolder_140106b40 {
    uint8_t flag;
    RefPtr_140106b40 ref;
};

FlaggedHolder_140106b40* FUN_140106b40(FlaggedHolder_140106b40* self, const FlaggedHolder_140106b40* rhs)
{
    self->flag = rhs->flag;
    FUN_141b41ed0(&self->ref, &rhs->ref);
    return self;
}
}   // namespace f4m_140106b40

// @f4 0x140106b70
namespace f4m_140106b70 {
void FUN_141c91e10(void*, int);

void* FUN_140106b70(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    FUN_141c91e10(apArg1, aArg2);
    return apArg1;
}
}   // namespace f4m_140106b70

// @f4 0x140106db0
namespace f4m_140106db0 {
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

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
RefObjectCountAt30* FUN_14007a160(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner106db0
{
	void*                         unk00;     // 00
	NiPointer<RefObjectCountAt30> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<RefObjectCountAt30>& FUN_140106db0();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<RefObjectCountAt30>& LazyObjectOwner106db0::FUN_140106db0()
{
	if (!m_object.m_object) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = DAT_1438cc980.Allocate(0xd0, 0, false);
		RefObjectCountAt30* object = memory ? FUN_14007a160(memory, m_value, m_pointer) : 0;
		RefObjectCountAt30* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace f4m_140106db0
