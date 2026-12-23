// src/f4staging/f4blk_140f10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x140f1c030
namespace f4m_140f1c030 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class BSTempEffect : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140f1c030
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<BSTempEffect> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_140f1c030

// @f4 0x140f1c180
namespace f4m_140f1c180 {
extern "C" void FUN_141b11260(void* dest, void* src, void* out, uint32_t itemSize);

struct FUN_1402de8e0_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void FUN_140f1c180(FUN_1402de8e0_Struct* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = self->data;
    void* dest = base + (static_cast<uint64_t>(destIndex) << 4);
    void* src = base + (static_cast<uint64_t>(srcIndex) << 4);
    uint8_t out[16];
    FUN_141b11260(dest, src, out, 0x10);
}
}   // namespace f4m_140f1c180

// @f4 0x140f1c1c0
namespace f4m_140f1c1c0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_140f1c1c0(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_140f1c1c0

// @f4 0x140f1c2b0
namespace f4m_140f1c2b0 {
struct ChunkedQueueOwner;

// Position in a chunked queue; a position without an owner is a raw chunk cursor.
struct ChunkedQueueCursor {
    explicit ChunkedQueueCursor(uint8_t* position) : position(position), owner(nullptr) {}
    ChunkedQueueCursor(uint8_t* position, ChunkedQueueOwner* owner) : position(owner ? position : nullptr), owner(owner) {}
    ChunkedQueueCursor(const ChunkedQueueCursor& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    ChunkedQueueOwner* owner;
};

struct ChunkedQueue {
    ChunkedQueueCursor Begin();

    // The read position; at the end of the first chunk it moves on to the linked chunk.
    uint8_t* HeadPosition() const
    {
        uint8_t* position = head;
        if (firstChunk) {
            uint8_t** link = reinterpret_cast<uint8_t**>(firstChunk + 0x80);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link) {
                position = *link;
            }
        }
        return position;
    }

    uint8_t unknown00[0x8];
    ChunkedQueueOwner* owner;
    uint8_t unknown10[0x8];
    uint8_t* firstChunk;
    uint8_t unknown20[0x8];
    uint8_t* head;
    uint8_t* tail;
};

// src: reasoned name (cursor at the queue's current position; when empty, steps past a full first chunk)
ChunkedQueueCursor ChunkedQueue::Begin()
{
    return tail == head ? ChunkedQueueCursor(HeadPosition()) : ChunkedQueueCursor(tail, owner);
}
}   // namespace f4m_140f1c2b0

// @f4 0x140f1c320
namespace f4m_140f1c320 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80_140f1c320(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140f1c320

// @f4 0x140f1c550
namespace f4m_140f1c550 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f1c550(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f1c550

// @f4 0x140f1c5a0
namespace f4m_140f1c5a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f1c5a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f1c5a0

// @f4 0x140f1c610
namespace f4m_140f1c610 {
// The invalid handle value.  src: reasoned (.data)
extern uint32_t DAT_1438cce04;

// A handle to a reference; starts invalid.  src: modding community (Buffout 4 PDB)
struct ObjectRefHandle {
    ObjectRefHandle() : handle(DAT_1438cce04) {}

    uint32_t handle;
};

// A reference count kept in the object.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// An interaction between two references.  src: modding community (Buffout 4 PDB)
class RefrInteraction : public BSIntrusiveRefCounted {
public:
    RefrInteraction();
    virtual ~RefrInteraction();

    uint32_t pad0C;
    ObjectRefHandle actor;  // src: reasoned
    ObjectRefHandle target;  // src: reasoned
    bool active;  // src: reasoned
};

// src: modding community (Buffout 4 PDB)
RefrInteraction::RefrInteraction() : active(false)
{
}
}   // namespace f4m_140f1c610

// @f4 0x140f1c650
namespace f4m_140f1c650 {
extern "C" uint32_t& FUN_140d89690(void* object, uint32_t& storage);
extern "C" uint32_t& FUN_140411410(void* object, uint32_t& storage);

// The first base subobject of RefrInteraction; it only holds the flag at 0x08.
// src: reasoned name
class InteractionBase
{
public:
    InteractionBase()
        : m_uiField08(0)
    {
    }

    uint32_t m_uiField08;
};

// A polymorphic interaction record tying two references together.
// src: RTTI (class key ??_7RefrInteraction@@6B@)
class RefrInteraction : public InteractionBase
{
public:
    RefrInteraction(void* first, void* second);

    virtual void Resolve();

    uint32_t m_uiField0C;  // 0x0c
    uint32_t m_uiIds[2];   // 0x10
    uint8_t m_uiField18;   // 0x18
};

RefrInteraction::RefrInteraction(void* first, void* second)
{
    m_uiIds[0] = 0;
    m_uiIds[1] = 0;
    m_uiField18 = 0;
    uint32_t storage;
    m_uiIds[0] = FUN_140d89690(first, storage);
    m_uiIds[1] = FUN_140411410(second, storage);
}
}   // namespace f4m_140f1c650

// @f4 0x140f1c6c0
namespace f4m_140f1c6c0 {
// src: RTTI
class SyncQueueObj
{
public:
    SyncQueueObj() {}
    virtual ~SyncQueueObj();

    void FUN_140f1c6c0();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void SyncQueueObj::FUN_140f1c6c0()
{
    this->SyncQueueObj::SyncQueueObj();
}
}   // namespace f4m_140f1c6c0

// @f4 0x140f1c6e0
namespace f4m_140f1c6e0 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual uint32_t unknown018() = 0;

    uint8_t unknown008_bytes[0x8];
    uint32_t unknown010_field;
    uint32_t unknown014;
};

bool FUN_140f1c6e0(Object* object, Object* const& source)
{
    Object* other = source;
    return object->unknown010_field == other->unknown010_field
        && object->unknown014 == other->unknown014
        && object->unknown018() == other->unknown018();
}
}   // namespace f4m_140f1c6e0

// @f4 0x140f1c7d0
namespace f4m_140f1c7d0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};

extern unsigned int DAT_1438cce04;

unsigned char FUN_140f1c7d0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u0;
	if (v0 != DAT_1438cce04)
	{
	if (v0 == apThis->u14)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140f1c7d0

// @f4 0x140f1c7f0
namespace f4m_140f1c7f0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];       // 18 BGSSaveLoadFormHeader
    TESForm* pForm;             // 28
};

// src: PC_PDB_2019 (vtable slots from the code)
class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    uint8_t pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (vtable slots from the code)
class RefrInteraction : public SyncQueueObj
{
public:
    // src: reasoned name
    enum METHOD
    {
        METHOD_NONE = 0,
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    virtual void vr01();
    virtual void vr02();
    virtual METHOD GetMethod() const;                                   // slot 3 (reasoned name)
    virtual void vr04();
    virtual void vr05();
    virtual void vr06();
    virtual void vr07();
    virtual void vr08();
    virtual void vr09();
    virtual void vr10();
    virtual void SaveGameImpl(BGSSaveFormBuffer* apSaveGameBuffer) const; // slot 11 (reasoned name)

    ActorHandle hActor;                 // 10
    ObjectRefHandle hTargetRefr;        // 14
    bool bSynced;                       // 18
};

// src: PC_PDB_2019 0x140f1c7f0
void RefrInteraction::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const METHOD emethod = GetMethod();
    apSaveGameBuffer->SaveDataEndian(&emethod, 4, 4, 0);
    HandlePointer<Actor> spactor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spactor.m_pointer, 0);
    if (spactor.m_pointer)
        spactor.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTargetRefr);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    apSaveGameBuffer->Write(bSynced);
    SaveGameImpl(apSaveGameBuffer);
}
}   // namespace f4m_140f1c7f0

// @f4 0x140f1c920
namespace f4m_140f1c920 {
class DispatchInterface140f1c920_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140f1c920_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_140f1c920(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140f1c920_c*>(arg1)->Invoke();
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (value3 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface140f1c920_20*>(arg1)->Invoke();
}
}   // namespace f4m_140f1c920

// @f4 0x140f1c950
namespace f4m_140f1c950 {
void FUN_140f1d7b0(void* obj, int value);

void FUN_140f1c950(void* obj)
{
	FUN_140f1d7b0(obj, 0);
}
}   // namespace f4m_140f1c950

// @f4 0x140f1ca40
namespace f4m_140f1ca40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object2
{
    Object4* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_140023870(void*, void*);

bool FUN_140f1ca40(Object* apArg1, Object2* apArg2)
{
    Object3* tmp;
    tmp = 0;
    FUN_140023870(&apArg1->m10, &tmp);
    if ((void*)apArg2->m0 != (void*)tmp)
    {
        Object4* value3 = apArg2->m0;
        if (tmp != 0)
        {
            void* value2 = apArg2->m0;
            _InterlockedIncrement((long*)&tmp->m28);
            value3 = (Object4*)value2;
        }
        apArg2->m0 = (Object4*)tmp;
        if (value3 != 0)
        {
            Object5* sub = (Object5*)&value3->m20;
            long result2 = _InterlockedDecrement((long*)&sub->m8);
            if (((result2) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
    int value10 = -1;
    if (tmp != 0)
    {
        Object6* sub2 = (Object6*)&tmp->m20;
        long result4 = _InterlockedDecrement((long*)&sub2->m8);
        if (((result4) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
        value10 = result4;
    }
    return (apArg2->m0 != 0);
}
}   // namespace f4m_140f1ca40

// @f4 0x140f1caf0
namespace f4m_140f1caf0 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

extern unsigned int DAT_1438cce04;

Arg1* FUN_140f1caf0(void*, Arg1* apArg1)
{
	apArg1->u0 = DAT_1438cce04;
	return apArg1;
}
}   // namespace f4m_140f1caf0

// @f4 0x140f1cb10
namespace f4m_140f1cb10 {
class MountInteraction;

// src: RTTI (slot 5 of MountInteraction's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f1cb10(MountInteraction* object)
{
}
}   // namespace f4m_140f1cb10

// @f4 0x140f1cb20
namespace f4m_140f1cb20 {
int FUN_140f1cb20()
{
    return -1;
}
}   // namespace f4m_140f1cb20

// @f4 0x140f1cb30
namespace f4m_140f1cb30 {
class Actor;
class BSHandleRefObject : public NiRefObject {
  public:
    virtual void DeleteThis() throw();
    void Release() throw() {
        if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    template <class H> explicit NiPointer(const H &handle) throw();
    ~NiPointer() throw() {
        if (ptr)
            ptr->Release();
    }
    void Set(T *value) throw() {
        T *old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->Release();
        }
    }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
  public:
    unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
  public:
    BSPointerHandle(unsigned bits = 0) { value = bits; }
    BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class HandleManager;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
    static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry &entry = DAT_1438cd030[index];
            out.Set(static_cast<T *>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (out.ptr->m_uiRefCount >> 11) != index) {

                out.Set(0);
            }
        } else
            out.Set(0);
        return out.ptr != 0;
    }
};
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
    ActionEventName() throw() { FUN_141b41ca0(this); }
    ~ActionEventName() throw() { FUN_141b41e60(this); }
};
class BGSAction;
class ActorState;
class ActionQueue;
class BGSAnimationSequencer;
class ActionInput {
  public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float fData;
            unsigned uiData;
        };
        Data(float value) throw() : fData(value) {}
    };

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *, Data) throw();

  public:
    virtual ~ActionInput() throw();
    virtual ActorState *GetActorState() const;
    virtual ActionQueue *GetActionQueue() const;
    virtual BGSAnimationSequencer *GetAnimationSequencer() const;
    TESObjectREFR *spRef;
    TESObjectREFR *spTargetRef;
    BGSAction *pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
  public:
    ActionEventName AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm *pSequence;
    const TESIdleForm *pAnimObjIdle;
    unsigned uiSequenceIndex;
    ~ActionOutput() throw() {}
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
  public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData *CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action, TESObjectREFR *target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
  public:
    virtual ActorState *GetActorState() const;
    virtual ActionQueue *GetActionQueue() const;
    virtual BGSAnimationSequencer *GetAnimationSequencer() const;
    virtual BGSActionData *CreateCopy() const;
    ~TESActionData() throw() {}
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action, TESObjectREFR *target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
  public:
    char formData[32];
    BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

enum SIT_SLEEP_STATE { Sitting = 3 };
class AIProcess {
  public:
    void SetFurniture(Actor &, ObjectRefHandle) throw();
    void SetFurnitureMarkerID(unsigned) throw();
    void SetCurrentFurnitureToOccupied() throw();
    void SetSitSleepState(Actor *, SIT_SLEEP_STATE) throw();
    void ReleaseFurnitureSubGraphs(const Actor &, bool, bool) throw();
    bool LoadInstantInteractionAnimations(Actor &) throw();
    void SwapFurnitureSubGraphs() throw();
};
class Actor : public TESObjectREFR {
  public:
    char actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess *pCurrentProcess;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    T *ptr;
};
enum SYNC_STATUS { SYNC_DONE, SYNC_WAITING, SYNC_FAILED };
class RefrInteraction {
  public:
    virtual void InteractionSlot0();
    virtual void InteractionSlot1();
    virtual void InteractionSlot2();
    virtual void InteractionSlot3();
    virtual void InteractionSlot4();
    virtual void InteractionSlot5();
    virtual unsigned GetFurnMarkerIndex() const throw();
    virtual void InteractionSlot7();
    virtual void InteractionSlot8();
    virtual void InteractionSlot9();
    virtual void InteractionSlot10();
    virtual void InteractionSlot11();
    virtual void InteractionSlot12();
    virtual void InteractionSlot13();
    virtual void BeginInteractionFinalizeImpl() throw();
    virtual void InteractionSlot15();
    virtual SIT_SLEEP_STATE GetSitSleepState() const throw();
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData &, bool) throw();
    unsigned uiRefCount;
    unsigned alignment;
    ActorHandle hActor;
    ObjectRefHandle hTargetRefr;
    bool bSynced;

  private:
    void AssignHelper(bool) throw();

  protected:
    bool CanBeginInteraction(Actor *) const throw();

  public:
    static bool BeginInteraction(Actor *, BSTSmartPointer<RefrInteraction> &, bool) throw();
};
template <class T> template <class H> NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

// src: PC_PDB_2019 0x140f1cb30
bool RefrInteraction::BeginInteraction(Actor *apActor, BSTSmartPointer<RefrInteraction> &arspInteraction,
                                       bool abInstant) throw() {
    bool ready = true;
    if (apActor && arspInteraction.ptr && arspInteraction.ptr->CanBeginInteraction(apActor) &&
        apActor->pCurrentProcess) {
        AIProcess *process = apActor->pCurrentProcess;
        process->SetFurniture(*apActor, arspInteraction.ptr->hTargetRefr);
        process->SetFurnitureMarkerID(arspInteraction.ptr->GetFurnMarkerIndex());
        process->SetCurrentFurnitureToOccupied();
        process->SetSitSleepState(apActor, arspInteraction.ptr->GetSitSleepState());
        if (abInstant) {
            process->ReleaseFurnitureSubGraphs(*apActor, true, true);
            ready = process->LoadInstantInteractionAnimations(*apActor);
            if (ready)
                process->SetSitSleepState(apActor, Sitting);
        } else {
            process->SwapFurnitureSubGraphs();
            process->ReleaseFurnitureSubGraphs(*apActor, true, false);
        }
        NiPointer<TESObjectREFR> sptarget(ObjectRefHandle(arspInteraction.ptr->hTargetRefr));
        BGSAction *action = FUN_14006b2a0().objects[138];
        TESActionData actionData(ActionInput::Normal, apActor, action, sptarget.ptr, 0.0f);
        bool started;
        RefrInteraction *interaction;
        SYNC_STATUS status = SYNC_FAILED;
        if (ready) {
            interaction = arspInteraction.ptr;
            status = interaction->BeginInteractionImpl(actionData, abInstant);
        }
        if (status != SYNC_FAILED) {
            interaction->AssignHelper(true);
            if (abInstant && status == SYNC_DONE)
                interaction->BeginInteractionFinalizeImpl();
            started = true;
            TESActionData targetActionData(ActionInput::Normal, sptarget.ptr, action, apActor, 0.0f);
            targetActionData.DoIt();
        } else
            started = false;
        return started;
    }
    return false;
}
}   // namespace f4m_140f1cb30

// @f4 0x140f1ce20
namespace f4m_140f1ce20 {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { FUN_141b41ca0(this); }
  ~ActionEventName() throw() { FUN_141b41e60(this); }
};
class BGSAction;
class ActorState;
class ActionQueue;
class BGSAnimationSequencer;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned uiData;
    };
    Data(float value) throw() : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ~ActionOutput() throw() {}
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  ~TESActionData() throw() {}
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

enum SIT_SLEEP_STATE { Standing, SitExit = 4, SleepExit = 8 };
class ActorState {
public:
  virtual void StateSlot0();
  virtual void StateSlot1();
  virtual void StateSlot2();
  virtual void StateSlot3();
  virtual void StateSlot4();
  virtual void StateSlot5();
  virtual void StateSlot6();
  virtual void StateSlot7();
  virtual void StateSlot8();
  virtual void StateSlot9();
  virtual void StateSlot10();
  virtual void StateSlot11();
  virtual void StateSlot12();
  virtual void StateSlot13();
  virtual void StateSlot14();
  virtual void StateSlot15();
  virtual void StateSlot16();
  virtual void StateSlot17();
  virtual void StateSlot18();
  virtual void StateSlot19();
  virtual void StateSlot20();
  virtual void StateSlot21();
  virtual void StateSlot22();
  virtual void StateSlot23();
  virtual void StateSlot24();
  virtual void StateSlot25();
  virtual void StateSlot26();
  virtual void StateSlot27();
  virtual void StateSlot28();
  virtual void StateSlot29();
  virtual void StateSlot30();
  virtual void StateSlot31();
  virtual void StateSlot32();
  virtual void StateSlot33();
  virtual void StateSlot34();
  virtual void StateSlot35();
  virtual SIT_SLEEP_STATE DoGetSitSleepState() const throw();
  unsigned movementFlags, animationFlags;
};
class AIProcess {
public:
  void SetSitSleepState(Actor *, SIT_SLEEP_STATE) throw();
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - sizeof(TESObjectREFR)];
  ActorState state;
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
};
enum DefaultActionIndex {
  ExitInteraction = 139,
  AlternateExitInteraction = 141
};
enum INTERACTION_EXIT { NormalExit, AlternateExit, InstantExit };
extern BGSAction *FUN_140802c50() throw();
class RefrInteraction {
public:
  virtual void InteractionSlot0();
  virtual void InteractionSlot1();
  virtual void InteractionSlot2();
  virtual void InteractionSlot3();
  virtual void InteractionSlot4();
  virtual void InteractionSlot5();
  virtual void InteractionSlot6();
  virtual void InteractionSlot7();
  virtual void InteractionSlot8();
  virtual void InteractionSlot9();
  virtual void InteractionSlot10();
  virtual void InteractionSlot11();
  virtual void InteractionSlot12();
  virtual void InteractionSlot13();
  virtual void InteractionSlot14();
  virtual void InteractionSlot15();
  virtual void InteractionSlot16();
  virtual void InteractionSlot17();
  virtual bool EndInteractionImpl(TESActionData &, bool) throw();
  unsigned uiRefCount;
  unsigned alignment;
  ActorHandle hActor;
  ObjectRefHandle hTargetRefr;
  bool bSynced;

private:
  void ClearHelper(bool) throw();

public:
  static bool EndInteraction(const BSTSmartPointer<RefrInteraction> &,
                             INTERACTION_EXIT) throw();
};

template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}

// src: PC_PDB_2019 0x140f1ce20
bool RefrInteraction::EndInteraction(
    const BSTSmartPointer<RefrInteraction> &arspInteraction,
    INTERACTION_EXIT aeExitType) throw() {
  bool ended = false;
  NiPointer<Actor> spactor(ActorHandle(arspInteraction.ptr->hActor));
  NiPointer<TESObjectREFR> sptarget(
      ObjectRefHandle(arspInteraction.ptr->hTargetRefr));
  if (spactor.ptr && sptarget.ptr && spactor.ptr->pCurrentProcess) {
    SIT_SLEEP_STATE state = spactor.ptr->state.DoGetSitSleepState();
    if (state > Standing) {
      if (state > SitExit) {
        if (state <= SleepExit)
          state = SleepExit;
      } else
        state = SitExit;
    }
    spactor.ptr->pCurrentProcess->SetSitSleepState(spactor.ptr, state);
    bool instant = false;
    BGSAction *action = 0;
    switch (aeExitType) {
    case NormalExit:
      action = FUN_14006b2a0().objects[ExitInteraction];
      break;
    case AlternateExit:
      action = FUN_14006b2a0().objects[AlternateExitInteraction];
      break;
    case InstantExit:
      action = FUN_140802c50();
      instant = true;
      break;
    }
    TESActionData actionData(ActionInput::Normal, spactor.ptr, action,
                             sptarget.ptr, 0.0f);
    ended = arspInteraction.ptr->EndInteractionImpl(actionData, instant);
    BGSAction *targetAction =
        aeExitType == InstantExit
            ? FUN_14006b2a0().objects[AlternateExitInteraction]
            : action;
    TESActionData targetActionData(ActionInput::Normal, sptarget.ptr,
                                   targetAction, spactor.ptr, 0.0f);
    targetActionData.DoIt();
  }
  if (!ended)
    arspInteraction.ptr->ClearHelper(false);
  return ended;
}
}   // namespace f4m_140f1ce20
