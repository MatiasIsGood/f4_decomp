// src/f4staging/f4blk_140350000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x14035c010
namespace f4m_14035c010 {
// src: reasoned name; an entry with two cleared pointers and six default flags.
struct Entry14035c010
{
    Entry14035c010();

    void* unk00;        // 0x00
    uint8_t flag0 : 1;  // 0x08
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t flag3 : 1;
    uint8_t flag4 : 1;
    uint8_t flag5 : 1;
    uint8_t unk8e : 2;
    void* unk10;        // 0x10
};

// Clears both pointers and sets the default flags.
Entry14035c010::Entry14035c010()
{
    unk00 = nullptr;
    flag0 = 1;
    flag1 = 0;
    flag2 = 1;
    flag3 = 1;
    flag4 = 0;
    flag5 = 1;
    void** tail = &unk10;
    *tail = nullptr;
}
}   // namespace f4m_14035c010

// @f4 0x14035c030
namespace f4m_14035c030 {
// BGSCombinedCellGeometryDB::ModelDB::DBTraits::ArgsType::ArgsType
// src: PC_PDB_2019 0x14035c030
struct LoadTask_14035c030
{
    unsigned char reserved[0x30];
    volatile long refCount;
};

struct OwnerPointer_14035c030
{
    LoadTask_14035c030* ptr;
};

struct BaseFlags_14035c030
{
    unsigned char f0 : 1;
    unsigned char f1 : 1;
    unsigned char f2 : 1;
    unsigned char f3 : 1;
    unsigned char f4 : 1;
    unsigned char f5 : 1;
    unsigned char : 2;
};

struct ArgsType_14035c030
{
    unsigned int zeroLow;                // +0x00
    unsigned int zeroHigh;               // +0x04
    BaseFlags_14035c030 flags;           // +0x08
    unsigned char reserved[7];
    OwnerPointer_14035c030 spOwner;      // +0x10
};

ArgsType_14035c030* FUN_14035c030(ArgsType_14035c030* self, const OwnerPointer_14035c030* arspOwner)
{
    self->zeroLow = 0;
    self->zeroHigh = 0;
    self->flags.f0 = 1;
    self->flags.f1 = 0;
    self->flags.f2 = 1;
    self->flags.f3 = 1;
    self->flags.f4 = 0;
    self->flags.f5 = 1;

    self->spOwner.ptr = arspOwner->ptr;

    LoadTask_14035c030* owner = arspOwner->ptr;
    if (owner != nullptr)
        _InterlockedIncrement(&owner->refCount);

    self->spOwner.ptr = owner;
    return self;
}
}   // namespace f4m_14035c030

// @f4 0x14035c070
namespace f4m_14035c070 {
struct Counted {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t refCount;
};

struct HandleInfo {
    uint32_t id;
    uint32_t extra;
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
    uint8_t bit2 : 1;
    uint8_t bit3 : 1;
    uint8_t bit4 : 1;
    uint8_t bit5 : 1;
    Counted* object;

    HandleInfo(const HandleInfo& other);
};

HandleInfo::HandleInfo(const HandleInfo& other)
{
    id = other.id;
    extra = other.extra;
    bit0 = other.bit0;
    bit1 = other.bit1;
    bit2 = other.bit2;
    bit3 = other.bit3;
    bit4 = other.bit4;
    bit5 = other.bit5;
    object = other.object;
    Counted* held = other.object;
    if (held) {
        _InterlockedIncrement((long*)&held->refCount);
    }
    object = held;
}
}   // namespace f4m_14035c070

// @f4 0x14035c100
namespace f4m_14035c100 {
struct RefCounted_14035c100 {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Container_14035c100 {
    uint8_t unk00[0x10];
    RefCounted_14035c100* ptr;
};

extern "C" {
    typedef void (*FUN_14035c100_Destructor)(RefCounted_14035c100* self, int);
}

extern "C" void FUN_14035c100(Container_14035c100* rcx)
{
    Container_14035c100* self = rcx;
    RefCounted_14035c100* obj = self->ptr;

    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            void** vtable = (void**)obj->vtable;
            FUN_14035c100_Destructor dtor = (FUN_14035c100_Destructor)vtable[0];
            dtor(obj, 1);
        }
    }
}
}   // namespace f4m_14035c100

// @f4 0x14035c130
namespace f4m_14035c130 {
struct RefObject14035c130 {
    virtual void unk00(int flags) = 0;

    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    long refCount;               
};

struct RefPtr14035c130 {
    RefObject14035c130* ptr;

    RefPtr14035c130& operator=(const RefPtr14035c130& rhs)
    {
        RefObject14035c130* current = ptr;
        if (current != rhs.ptr) {
            RefObject14035c130* incoming = rhs.ptr;
            if (incoming != 0) {
                _InterlockedIncrement(&incoming->refCount);
            }
            ptr = incoming;
            if (current != 0) {
                if (_InterlockedDecrement(&current->refCount) == 0) {
                    current->unk00(1);
                }
            }
        }
        return *this;
    }
};

struct Flags14035c130 {
    uint8_t bit0 : 1;            
    uint8_t bit1 : 1;            
    uint8_t bit2 : 1;            
    uint8_t bit3 : 1;            
    uint8_t bit4 : 1;            
    uint8_t bit5 : 1;            
    uint8_t unk06 : 2;           
};

struct Record14035c130 {
    uint32_t field00;            
    uint32_t unk04;              
    Flags14035c130 flags;        
    uint8_t unk09;               
    uint8_t unk0a;               
    uint8_t unk0b;               
    uint32_t unk0c;              
    RefPtr14035c130 object;
};

Record14035c130* FUN_14035c130(Record14035c130* dest, const Record14035c130* src)
{
    dest->field00 = src->field00;
    dest->unk04 = src->unk04;

    dest->flags.bit0 = src->flags.bit0;
    dest->flags.bit1 = src->flags.bit1;
    dest->flags.bit2 = src->flags.bit2;
    dest->flags.bit3 = src->flags.bit3;
    dest->flags.bit4 = src->flags.bit4;
    dest->flags.bit5 = src->flags.bit5;

    dest->object = src->object;
    return dest;
}
}   // namespace f4m_14035c130

// @f4 0x14035c240
namespace f4m_14035c240 {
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

// A reference-counted object whose count sits at +0x30; it deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero.
class DeletedRefObject30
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

	void* m_unk08;  // 08
	void* m_unk10;  // 10
	void* m_unk18;  // 18
	void* m_unk20;  // 20
	void* m_unk28;  // 28
	volatile long m_refCount;  // 30
};

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +8 (count at +0x30, deleted through its first virtual, the deleting destructor).
struct RefPointerPair_14035c240
{
	NiPointer<NiRefObject>        m_first;   // 0
	NiPointer<DeletedRefObject30> m_second;  // 8

	void FUN_14035c240();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPair_14035c240::FUN_14035c240()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_14035c240

// @f4 0x14035c290
namespace f4m_14035c290 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class First_14035c290
{
public:
    virtual void Unused0();
    virtual void Destroy();                 // +8
    volatile long refCount;                 // 0x08
};

class Second_14035c290
{
public:
    virtual void* Delete(uint32_t flags);   // +0
    char pad08[0x28];
    volatile long refCount;                 // 0x30
};

struct Handles_14035c290
{
    First_14035c290* first;
    Second_14035c290* second;

    Handles_14035c290* FUN_14035c290(Handles_14035c290* other);
};

Handles_14035c290* Handles_14035c290::FUN_14035c290(Handles_14035c290* other)
{
    First_14035c290* oldFirst = first;
    First_14035c290* newFirst = other->first;
    if (oldFirst != newFirst)
    {
        if (newFirst)
            _InterlockedIncrement(&newFirst->refCount);
        first = newFirst;
        if (oldFirst && AtomicDecrement(&oldFirst->refCount) == 0)
            oldFirst->Destroy();
    }
    Second_14035c290* oldSecond = second;
    Second_14035c290* newSecond = other->second;
    if (oldSecond != newSecond)
    {
        if (newSecond)
            _InterlockedIncrement(&newSecond->refCount);
        second = newSecond;
        if (oldSecond && AtomicDecrement(&oldSecond->refCount) == 0)
            oldSecond->Delete(1);
    }
    return this;
}
}   // namespace f4m_14035c290

// @f4 0x14035c350
namespace f4m_14035c350 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object4* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
    int m34; // +0x34
    uint8_t pad38[0xf4];
    int m12c; // +0x12c
};


extern void* DAT_1458e3f90;
void* FUN_140367b30(void*, void*);
void* FUN_141c8d700(void*, void*, void*, void*, void*);

void FUN_14035c350(void* apArg1, void* apArg2, Object2* apArg3, Object* apArg4)
{
    int tmp;
    FUN_141c8d700(apArg1, apArg2, apArg3, apArg4, &tmp);
    if ((void*)apArg4->m8 != (void*)apArg3->m10)
    {
        void* value4 = apArg3->m10;
        Object4* value5 = apArg4->m8;
        if (apArg3->m10 != 0)
        {
            void* value2 = apArg3->m10;
            void* value3 = apArg4->m8;
            _InterlockedIncrement((long*)&apArg3->m10->m30);
            value4 = value2;
            value5 = (Object4*)value3;
        }
        apArg4->m8 = (Object4*)value4;
        if (value5 != 0)
        {
            if (_InterlockedDecrement((long*)&value5->m30) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    if (apArg4->m8->m34 != 6)
    {
        _InterlockedIncrement((long*)&apArg4->m8->m12c);
        FUN_140367b30(DAT_1458e3f90, apArg4);
    }
    if (apArg4->m8 != 0)
    {
        Object4* value9 = apArg4->m8;
        apArg4->m8 = 0;
        if (_InterlockedDecrement((long*)&value9->m30) == 0)
        {
            value9->vf0(1);
        }
    }
}
}   // namespace f4m_14035c350

// @f4 0x14035c3f0
namespace f4m_14035c3f0 {
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class DispatchInterface14035c3f0_47 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14035c3f0_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_14035c3f0(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1) = 0;
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface14035c3f0_25*>(value131)->Invoke();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value401 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value401)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface14035c3f0_47*>(value401)->Invoke(1);
        }
    }
}
}   // namespace f4m_14035c3f0

// @f4 0x14035c450
namespace f4m_14035c450 {
// Always true (a trivial override).
bool FUN_14035c450()
{
    return true;
}
}   // namespace f4m_14035c450

// @f4 0x14035c460
namespace f4m_14035c460 {
// BGSCombinedCellGeometryDB::ModelDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BGSCombinedCellGeometryDB_ModelDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BGSCombinedCellGeometryDB::ModelDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142c82398[];
extern const void* const DAT_142c82450[];
extern const void* const DAT_142c82478[];
extern const void* const DAT_142c82530[];
// base-class constructor
void FUN_141ca8880(BGSCombinedCellGeometryDB_ModelDB_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BGSCombinedCellGeometryDB::ModelDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BGSCombinedCellGeometryDB_ModelDB_QueuedHandles* ConstructBGSCombinedCellGeometryDB_ModelDB_QueuedHandles(BGSCombinedCellGeometryDB_ModelDB_QueuedHandles* handles, void* arg1, void* arg2)
{
    FUN_141ca8880(handles, arg1, arg2, false);
    handles->vtable = DAT_142c82398;
    handles->postFlushNotifyVtable = DAT_142c82450;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142c82478;
    handles->postFlushNotifyVtable = DAT_142c82530;
    return handles;
}
}   // namespace f4m_14035c460
