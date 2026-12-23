// src/f4staging/f4blk_141710000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1417100e0
namespace f4m_1417100e0 {
// FUN_1417100e0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417100e0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417100e0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417100e0(const uint64_t& t);
}   // namespace f4m_1417100e0

// @f4 0x141710140
namespace f4m_141710140 {
extern "C" void FUN_1414d7200(void* a, void* b, uint32_t c);
extern "C" void FUN_14170baa0(void* dst, void* src);
extern "C" float DAT_14382a4d0;

struct Cls_141710140 {
    void* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void FUN_141710140(Cls_141710140* self, void* src)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (self->size == static_cast<int32_t>(cap)) {
        FUN_1414d7200(&DAT_14382a4d0, self, 0x18);
    }
    int64_t idx = self->size;
    void* dst = static_cast<uint8_t*>(self->data) + idx * 0x18;
    if (dst != nullptr) {
        FUN_14170baa0(dst, src);
    }
    ++self->size;
}
}   // namespace f4m_141710140

// @f4 0x1417101a0
namespace f4m_1417101a0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1417101a0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1417101a0

// @f4 0x141710250
namespace f4m_141710250 {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;             // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;   // +0x08 number of owning references
            uint16_t memSizeAndFlags;  // +0x0A allocation size and flags, zero for an untracked object
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// Tells the owner that one of its references changed.  src: reasoned name
void FUN_14187f6e0(void* owner);

// An object that holds one reference-counted child at +0x78.
class RefCountedOwner {
public:
    uint32_t unk00;   // +0x00
    uint32_t unk04;   // +0x04
    uint32_t unk08;   // +0x08
    uint32_t unk0C;   // +0x0C
    uint32_t unk10;   // +0x10
    uint32_t unk14;   // +0x14
    uint32_t unk18;   // +0x18
    uint32_t unk1C;   // +0x1C
    uint32_t unk20;   // +0x20
    uint32_t unk24;   // +0x24
    uint32_t unk28;   // +0x28
    uint32_t unk2C;   // +0x2C
    uint32_t unk30;   // +0x30
    uint32_t unk34;   // +0x34
    uint32_t unk38;   // +0x38
    uint32_t unk3C;   // +0x3C
    uint32_t unk40;   // +0x40
    uint32_t unk44;   // +0x44
    uint32_t unk48;   // +0x48
    uint32_t unk4C;   // +0x4C
    uint32_t unk50;   // +0x50
    uint32_t unk54;   // +0x54
    uint32_t unk58;   // +0x58
    uint32_t unk5C;   // +0x5C
    uint32_t unk60;   // +0x60
    uint32_t unk64;   // +0x64
    uint32_t unk68;   // +0x68
    uint32_t unk6C;   // +0x6C
    uint32_t unk70;   // +0x70
    uint32_t unk74;   // +0x74
    RefCountedObject* child;   // +0x78
};

// Replaces the owner's child reference with `object`: one reference is added for the
// new child, the reference the slot held is dropped, and the owner is notified.
void FUN_141710250(RefCountedOwner* owner, RefCountedObject* object)
{
    // The slot itself, so the old reference is read once and the slot is written once.
    RefCountedObject** slot = &owner->child;

    if (object != 0) {
        if (object->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = object->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&object->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
        }
    }

    if (*slot != 0) {
        RefCountedObject* oldObject = *slot;
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }

    *slot = object;
    return FUN_14187f6e0(owner);
}
}   // namespace f4m_141710250

// @f4 0x141710380
namespace f4m_141710380 {
extern void* DAT_142dc1db8[]; // ??_7IStateMachineCallbackSingleton@@6B@
extern void* DAT_142dc1dd8[]; // ??_7BSStateMachineCallbackSingleton@@6B@

struct Callback_141710380;
extern Callback_141710380* DAT_145a58610; // the singleton

// The interface part (vtable).
struct Interface_141710380
{
    void** vtable;
};

// The singleton registration part, at 8.
struct SingletonBase_141710380
{
    uint8_t unk00[8];
};

// src: RTTI (BSStateMachineCallbackSingleton : IStateMachineCallbackSingleton, BSTSingletonExplicit)
struct Callback_141710380 : Interface_141710380, SingletonBase_141710380
{
    Callback_141710380* FUN_141710380(); // constructor
};

Callback_141710380* Callback_141710380::FUN_141710380()
{
    vtable = DAT_142dc1db8;
    SingletonBase_141710380* base = this;
    DAT_145a58610 = static_cast<Callback_141710380*>(base);
    vtable = DAT_142dc1dd8;
    return this;
}
}   // namespace f4m_141710380

// @f4 0x1417103d0
namespace f4m_1417103d0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58610;
extern void* DAT_142dc1db8[];

void FUN_1417103d0(Object* apThis)
{
	DAT_145a58610 = 0;
	apThis->pVtable = DAT_142dc1db8;
}
}   // namespace f4m_1417103d0

// @f4 0x1417103f0
namespace f4m_1417103f0 {
extern "C" void* DAT_145a58610;
extern "C" uint64_t DAT_145b06790;

extern "C" void FUN_1417103f0()
{
    void* obj = DAT_145a58610;
    DAT_145b06790 = 0;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t);
        Func fn = reinterpret_cast<Func>(vtable[0]);
        fn(obj, 0);
        DAT_145a58610 = nullptr;
    }
}
}   // namespace f4m_1417103f0

// @f4 0x141710430
namespace f4m_141710430 {
void* FUN_141627da0(void* object);
void FUN_14161c1b0(void* destination, void* source, void* object);

struct FlagsHolder
{
    uint8_t unknown000[0x30];
    uint8_t unknown030;
};

void FUN_141710430(void* destination, void* source, FlagsHolder* object)
{
    if ((object->unknown030 & 4) > 0)
    {
        void* found = FUN_141627da0(source);
        if (found)
            FUN_14161c1b0(found, source, object);
    }
}
}   // namespace f4m_141710430

// @f4 0x141710480
namespace f4m_141710480 {
struct StateMachine;
struct StateHandler;

// State-machine event; the flags byte sits at 0x30.
struct StateEvent
{
    uint8_t headerData[0x30];
    uint8_t flags;  // 0x30
};

// Singleton forwarding state-machine callbacks.
struct StateMachineCallback
{
    void* vtable;

    void FUN_141710480(StateMachine* machine, StateEvent* event);
};

StateHandler* FUN_141627da0(StateMachine* machine);
void FUN_14161c410(StateHandler* handler, StateMachine* machine, StateEvent* event);

// Forwards events flagged with bit 2 to the machine's handler, if it has one.
void StateMachineCallback::FUN_141710480(StateMachine* machine, StateEvent* event)
{
    if ((event->flags & 4) > 0)
    {
        StateHandler* handler = FUN_141627da0(machine);
        if (handler)
            FUN_14161c410(handler, machine, event);
    }
}
}   // namespace f4m_141710480

// @f4 0x1417104e0
namespace f4m_1417104e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1417104e0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1417104e0

// @f4 0x141710570
namespace f4m_141710570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141710570(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141710570

// @f4 0x1417105c0
namespace f4m_1417105c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1417105c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1417105c0

// @f4 0x1417106e0
namespace f4m_1417106e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142dc1db8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a58610;
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1417106e0(Object* apArg1, unsigned char apArg2)
{
    DAT_145a58610 = 0;
    apArg1->m0 = DAT_142dc1db8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1417106e0

// @f4 0x141710740
namespace f4m_141710740 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIStateMachineCallbackSingleton@@)
class IStateMachineCallbackSingleton {
public:
    virtual ~IStateMachineCallbackSingleton() {}
};

// src: RTTI (slot 0 of IStateMachineCallbackSingleton's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IStateMachineCallbackSingleton* object, unsigned int flags)
{
    object->IStateMachineCallbackSingleton::~IStateMachineCallbackSingleton();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141710740

// @f4 0x1417107a0
namespace f4m_1417107a0 {
// BSStateMachineCallbackSingleton: the singleton object (destroyed through its virtual destructor).
class BSStateMachineCallbackSingleton {
public:
    virtual ~BSStateMachineCallbackSingleton();
};

extern BSStateMachineCallbackSingleton* g_145a58610;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSStateMachineCallbackSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSStateMachineCallbackSingletonSDM::KillSDM()
{
    if (g_145a58610) {
        g_145a58610->~BSStateMachineCallbackSingleton();
        g_145a58610 = nullptr;
    }
}
}   // namespace f4m_1417107a0

// @f4 0x1417107d0
namespace f4m_1417107d0 {
// BSStateMachineCallbackSingleton: the singleton object (destroyed through its virtual destructor).
class BSStateMachineCallbackSingleton {
public:
    virtual ~BSStateMachineCallbackSingleton();
};

extern BSStateMachineCallbackSingleton* g_145a58610;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSStateMachineCallbackSingleton,BSTSingletonSDMOpStaticBuffer<BSStateMachineCallbackSingleton>>>
struct BSStateMachineCallbackSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSStateMachineCallbackSingletonSDMBase::KillSDM()
{
    if (g_145a58610) {
        g_145a58610->~BSStateMachineCallbackSingleton();
        g_145a58610 = nullptr;
    }
}
}   // namespace f4m_1417107d0

// @f4 0x141710800
namespace f4m_141710800 {
extern const unsigned char DAT_14382e420;
extern const unsigned char DAT_143827bd4;
extern const unsigned char DAT_143827bd0;

// BSTArrayBase::BSTArrayBase() (0x141b10d00); BSTArray.h does not declare it yet, so it is called by placeholder.
void FUN_141b10d00(BSTArrayBase* apArray);

class BSFixedString;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbStateMachine;
class BShkbGlobalTransitionData;
struct BSTSmartPointerHavokRefCount;

template <class T, class RefManager = BSTSmartPointerHavokRefCount>
struct BSTSmartPointer
{
    BSTSmartPointer() : pPtr(0) {}
    T* pPtr;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel(const void* apTerminator)
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((entry_type*)apTerminator) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase(const void* apTerminator)
        : BSTScatterTableKernel<Traits>(apTerminator), pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > base_type;
    BSTDefaultScatterTable(const void* apTerminator) : base_type(apTerminator) {}
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    BSTHashMapBase(const void* apTerminator) : Traits::table_type(apTerminator) {}
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
public:
    BSTHashMap(const void* apTerminator) : BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >(apTerminator) {}
};

// Capacity at +0 (top bit set while the elements use the local buffer), then the pointer or local buffer.
template <unsigned N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000u) {}
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // real inline element storage of the small array
    } kData;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    BSTArray() { FUN_141b10d00(this); }
};

template <class T, int N>
struct BSTSmallArray : BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

struct LoadedBehavior
{
    void* pUnknown00;   // meaning unknown
};

class SharedBehaviorGraphData
{
public:
    SharedBehaviorGraphData();

    BSTHashMap<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers> > AnimationBindingMap;
    BSTHashMap<BSFixedString, int> mNameToEventID;
    BSTHashMap<BSFixedString, int> mNameToVariableID;
    BSTHashMap<BSFixedString, int> mNameToCharacterPropertyID;
    hkbBehaviorGraph* pRootSubGraph;
    BSTSmallArray<LoadedBehavior, 1> LoadedSubBehaviorA;
    BSTHashMap<unsigned short, hkbStateMachine*> StateMachineTemplateMap;
    BSTSmartPointer<BShkbGlobalTransitionData> spGlobalTransitionData;
};

// src: PC_PDB_2019 0x141710800
SharedBehaviorGraphData::SharedBehaviorGraphData()
    : AnimationBindingMap(&DAT_14382e420),
      mNameToEventID(&DAT_143827bd4),
      mNameToVariableID(&DAT_143827bd4),
      mNameToCharacterPropertyID(&DAT_143827bd4),
      pRootSubGraph(0),
      StateMachineTemplateMap(&DAT_143827bd0)
{
}
}   // namespace f4m_141710800

// @f4 0x1417108b0
namespace f4m_1417108b0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1417108b0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1417108b0Functor& functor, uint32_t count, uint32_t itemSize);

// The end-of-chain marker shared by empty scatter tables.
extern uint32_t DAT_14382e424;

// A BSTHashMap<SubgraphHandle, NiPointer<BSSubBehaviorGraphSingletonData> >.  src: PC_PDB_2019 (48 bytes)
struct Unknown1417108b0Map {
    Unknown1417108b0Map() : capacity(0), freeCount(0), good(0), sentinel(&DAT_14382e424), entries(nullptr) {}

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    const uint32_t* sentinel;
    uint64_t allocatorPad;
    void* entries;
};

// A BSTArray<unsigned char>.
struct Unknown1417108b0Array {
    explicit Unknown1417108b0Array(uint32_t reserve)
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
        InitialReserve(reserve);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown1417108b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(uint8_t));
        functor.vtable = DAT_142c496c8;
    }

    void Add(const uint8_t& item)
    {
        Unknown1417108b0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint8_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint8_t*>(allocator.data) + index) uint8_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A BSSpinLock that starts unlocked.
struct Unknown1417108b0Lock : BSSpinLock {
    Unknown1417108b0Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// The empty singleton base.  src: PC_PDB_2019 BSSubBehaviorGraphSingleton (base)
class BSSubBehaviorGraphSingleton;

// The singleton's instance.
extern BSSubBehaviorGraphSingleton* DAT_145b03590;

template <class T, class Storage>
struct BSTSingletonSDM {
    BSTSingletonSDM() { DAT_145b03590 = static_cast<T*>(this); }

    uint8_t unk00;
};
struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 BSSubBehaviorGraphSingleton
class BSSubBehaviorGraphSingleton : public BSTSingletonSDM<BSSubBehaviorGraphSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    BSSubBehaviorGraphSingleton();

    Unknown1417108b0Map SubBehaviorMap;
    Unknown1417108b0Array SubBehaviorIDSetA;
    Unknown1417108b0Lock InternalsLock;
};

// Registers the singleton and fills the free sub-behavior id set with 0..127.
// src: PC_PDB_2019 0x1417108b0
BSSubBehaviorGraphSingleton::BSSubBehaviorGraphSingleton() : SubBehaviorIDSetA(127)
{
    for (uint8_t i = 1; i < 128; ++i) {
        SubBehaviorIDSetA.Add(i);
    }
}
}   // namespace f4m_1417108b0

// @f4 0x1417109a0
namespace f4m_1417109a0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1417109a0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1417109a0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_FUN_141713670
{
public:
    ~Member_FUN_141713670() throw();
    char pad[0x28];
};

class Holder_1417109a0
{
public:
    void FUN_1417109a0();

    char pad00[0x10];
    Member_FUN_141713670 member;            // 0x10
    BSTArray_1417109a0<void*> entries;      // 0x38
};

extern Holder_1417109a0* DAT_145b03590;

void Holder_1417109a0::FUN_1417109a0()
{
    this->Holder_1417109a0::~Holder_1417109a0();
    DAT_145b03590 = 0;
}
}   // namespace f4m_1417109a0

// @f4 0x141710a00
namespace f4m_141710a00 {
extern unsigned char DAT_145b04790[];
extern unsigned char DAT_145b047f0[];
extern void* DAT_145b03590;
extern void* DAT_145b04780;
void* FUN_1417108b0(void*);
void* FUN_141712e20(void*);

void FUN_141710a00()
{
    if (DAT_145b03590 == 0)
    {
        DAT_145b03590 = FUN_1417108b0(DAT_145b04790);
    }
    if (DAT_145b04780 == 0)
    {
        DAT_145b04780 = FUN_141712e20(DAT_145b047f0);
    }
}
}   // namespace f4m_141710a00

// @f4 0x141710a50
namespace f4m_141710a50 {
// src: PC_PDB_2019 0x141710a50

extern "C" void FUN_141b10fc0(uint32_t* size);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* alloc);
extern "C" void FUN_141713670(void* table);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t pad14;
    void Destroy() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(&this->size);
        FUN_141b11250(this);
    }
};

class CleanupQueue {
public:
    virtual ~CleanupQueue();
};

class BSSubBehaviorGraphSingleton {
public:
    uint8_t pad00[0x10];
    uint8_t SubBehaviorMap[0x28];
    BSTArray<unsigned char> SubBehaviorIDSetA;
    BSSpinLock InternalsLock;

    static void KillSDM();
};

extern "C" BSSubBehaviorGraphSingleton* DAT_145b03590;
extern "C" CleanupQueue* DAT_145b04780;

void BSSubBehaviorGraphSingleton::KillSDM() {
    BSSubBehaviorGraphSingleton* inst = DAT_145b03590;
    if (inst) {
        inst->SubBehaviorIDSetA.Destroy();
        FUN_141713670(inst->SubBehaviorMap);
        DAT_145b03590 = nullptr;
    }
    if (DAT_145b04780) {
        DAT_145b04780->~CleanupQueue();
        DAT_145b04780 = nullptr;
    }
}
}   // namespace f4m_141710a50
