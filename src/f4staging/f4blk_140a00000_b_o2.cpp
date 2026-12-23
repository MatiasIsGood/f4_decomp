// src/f4staging/f4blk_140a00000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140a0b000
namespace f4m_140a0b000 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a0b000(ManagedObject* const& object)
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
}   // namespace f4m_140a0b000

// @f4 0x140a0b2c0
namespace f4m_140a0b2c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t FUN_140a0b2c0(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a0b2c0

// @f4 0x140a0b310
namespace f4m_140a0b310 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t FUN_140a0b310(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a0b310

// @f4 0x140a0b360
namespace f4m_140a0b360 {
class ActiveEffect;
struct PlayerActiveEffectData {
    ActiveEffect* effect;
    unsigned char remainingData[8];

    bool operator==(const PlayerActiveEffectData& other) const { return effect == other.effect; }
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator> class BSTArray;
template<class T, unsigned N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const {
        const void* items = this->capacityAndFlags & 0x80000000u ? this->local : this->heap;
        return static_cast<const T*>(items)[i];
    }
};
template<class T, class V>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const V& value) const { return item == value; }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x140a0b360
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >&,
                       const PlayerActiveEffectData&, unsigned, const ArrayEqualFunctor<PlayerActiveEffectData, PlayerActiveEffectData>&);
}   // namespace f4m_140a0b360

// @f4 0x140a0b3c0
namespace f4m_140a0b3c0 {
struct ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;

// BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>.  src: CommonLibF4
template <class T, class T_R>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// PlayerActiveEffectData: one entry of the HUD's list of the player's active
// magic effects - the effect, its pip-boy icon and its icon colour.  src: PDB 1.10.155
struct PlayerActiveEffectData
{
	BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
	unsigned int eEffectID; // PipboyInventoryData::ITEM_ICON_ID
	unsigned int eColor;    // EffectIconColor
};

// The buffer of a BSTSmallArrayHeapAllocator: the heap block, or the start of
// the inline storage.  src: PDB 1.10.155
union Buffer_t
{
	PlayerActiveEffectData* pExternal;
	PlayerActiveEffectData InternalA[64];
};

// BSTSmallArrayHeapAllocatorCore.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
	unsigned int uiAllocSize : 31;
	unsigned int uiUsingInternalBuffer : 1;
	Buffer_t Buffer;
};

// BSTSmallArrayHeapAllocator<N>: the core, or the raw inline storage area
// (the element array proper plus the buffer pointer that overlaps it).  src: PDB 1.10.155
template <unsigned int N>
struct BSTSmallArrayHeapAllocator
{
	union ExtendedBuffer_t
	{
		BSTSmallArrayHeapAllocatorCore Core;
		unsigned char BufferSpaceExtension[N + 8];
	};
	ExtendedBuffer_t ExtendedBuffer;
};

// BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>.  src: PDB 1.10.155
struct PlayerActiveEffectArray : BSTSmallArrayHeapAllocator<1024>, BSTArrayBase
{
};

// Find<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>, PlayerActiveEffectData>:
// the index of the entry whose effect is arValue's, or -1.  src: PDB 1.10.155
unsigned int FUN_140a0b3c0(const PlayerActiveEffectArray* arArray, const PlayerActiveEffectData* arValue)
{
	unsigned int iSize = arArray->size;
	unsigned int result = 0xFFFFFFFF;
	unsigned int i = 0;
	if (iSize != 0) {
		do {
			if (result != 0xFFFFFFFF)
				break;
			const PlayerActiveEffectData* pBuffer =
				arArray->ExtendedBuffer.Core.uiUsingInternalBuffer != 0
					? arArray->ExtendedBuffer.Core.Buffer.InternalA
					: arArray->ExtendedBuffer.Core.Buffer.pExternal;
			if (pBuffer[i].spEffect.pPtr == arValue->spEffect.pPtr)
				result = i;
			++i;
		} while (i < iSize);
	}
	return result;
}
}   // namespace f4m_140a0b3c0

// @f4 0x140a0b420
namespace f4m_140a0b420 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140a0ac00(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140a0b420(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140a0ac00(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140a0b420

// @f4 0x140a0b490
namespace f4m_140a0b490 {
class TESObjectREFR;

void FUN_140a0b420(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140a0b490();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140a0b490()
{
    unk18++;
    FUN_140a0b420(this);
    unk18--;
}
}   // namespace f4m_140a0b490

// @f4 0x140a0b4b0
namespace f4m_140a0b4b0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140a0b420(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140a0b4b0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140a0b420(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140a0b4b0

// @f4 0x140a0b510
namespace f4m_140a0b510 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a0ba50(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a604a0;   // the static object
extern LazyResult* DAT_145a60490;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a0b510(LazyArgument* argument)
{
    if (!DAT_145a60490) {
        DAT_145a60490 = FUN_140a0ba50(&DAT_145a604a0, argument);
    }
}
}   // namespace f4m_140a0b510

// @f4 0x140a0b540
namespace f4m_140a0b540 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a0ba50(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a604a0;   // the static object
extern LazyResult* DAT_145a60490;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a0b540(LazyArgument* argument)
{
    if (!DAT_145a60490) {
        DAT_145a60490 = FUN_140a0ba50(&DAT_145a604a0, argument);
    }
}
}   // namespace f4m_140a0b540

// @f4 0x140a0b570
namespace f4m_140a0b570 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a0b570(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a0b570

// @f4 0x140a0b5d0
namespace f4m_140a0b5d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a0b5d0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a0b5d0

// @f4 0x140a0b630
namespace f4m_140a0b630 {
// 0x140a0b630: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60368;
extern "C" char DAT_145a603e0;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a07e50(void*, void*);
extern "C" void FUN_140a0c860(void*, void*);

void FUN_140a0b630(void* self) {
    void* p = DAT_145a60368;
    if (!p) {
        p = FUN_140a07e50(&DAT_145a603e0, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60368 = p;
    }
    FUN_140a0c860((char*)p + 0x10, self);
}
}   // namespace f4m_140a0b630

// @f4 0x140a0b760
namespace f4m_140a0b760 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a0b760(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a0b760

// @f4 0x140a0b780
namespace f4m_140a0b780 {
void FUN_141b10d00(void*);

void* FUN_140a0b780(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace f4m_140a0b780

// @f4 0x140a0b840
namespace f4m_140a0b840 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A0B840 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A0B840();
};

// Starts unlocked with empty lists.
LockedLists140A0B840::LockedLists140A0B840() : flag(false)
{
}
}   // namespace f4m_140a0b840

// @f4 0x140a0b8b0
namespace f4m_140a0b8b0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct CopiedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    CopiedBlock20 value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* FUN_140a0b8b0(OptionalBlock20* optional, const CopiedBlock20* value)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(CopiedBlock20), value, sizeof(CopiedBlock20));
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a0b8b0

// @f4 0x140a0b950
namespace f4m_140a0b950 {
// Small-buffer allocator: 0x400 bytes stored inline while the top bit of the capacity is set.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heap;
        uint64_t local[0x80];
    };

    void Construct() { capacity = 0x80000000; }
};

void FUN_141b10d00(BSTArrayBase* array);

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase base;

    SmallArray* FUN_140a0b950();
};

SmallArray* SmallArray::FUN_140a0b950() {
    allocator.Construct();
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_140a0b950

// @f4 0x140a0b9a0
namespace f4m_140a0b9a0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct CopiedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    CopiedBlock20 value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* FUN_140a0b9a0(OptionalBlock20* optional, const CopiedBlock20* value)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(CopiedBlock20), value, sizeof(CopiedBlock20));
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a0b9a0

// @f4 0x140a0b9e0
namespace f4m_140a0b9e0 {
extern "C" void* DAT_142d13c10[];
extern "C" uint8_t* DAT_145a60360;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a60370[];
extern "C" uint8_t* FUN_140a07f00(void* guard, uint8_t* arg);
extern "C" void FUN_140a0ce70(void* mgrPlus10, void* self);
extern "C" void FUN_140a0c450(void* self);

struct LockFields_140a0b9e0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a0b9e0() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a0b9e0 {
    uint8_t pad00[0x20];
    uint8_t flag;
    PadBase_140a0b9e0() { flag = 0; }
};

struct EventSink_140a0b9e0 {
    void* vtbl;
    EventSink_140a0b9e0() { vtbl = DAT_142d13c10; }
};

struct EventSource_140a0b9e0 : EventSink_140a0b9e0, PadBase_140a0b9e0 {
    uint8_t pad_mid[0x7];
    LockFields_140a0b9e0 lock;
    EventSource_140a0b9e0();
};

// Constructs the 7_BSTValueEventSource_UPlayerActiveEffectIconsEv value event source and registers it with its manager.
// src: reasoned name
EventSource_140a0b9e0::EventSource_140a0b9e0()
{
    if (!DAT_145a60360) {
        DAT_145a60360 = FUN_140a07f00(DAT_145a60370, DAT_1458cec18 + 0x10);
    }
    FUN_140a0ce70(DAT_145a60360 + 0x10, this);
    FUN_140a0c450(this);
}
}   // namespace f4m_140a0b9e0

// @f4 0x140a0bb30
namespace f4m_140a0bb30 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct CopiedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    CopiedBlock20 value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* FUN_140a0bb30(OptionalBlock20* optional, const CopiedBlock20* value)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(CopiedBlock20), value, sizeof(CopiedBlock20));
    optional->present = true;
    return optional;
}
}   // namespace f4m_140a0bb30

// @f4 0x140a0bb70
namespace f4m_140a0bb70 {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a0bb70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkEndLoadGameEventPtrArray::FUN_140a0bb70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a0bb70

// @f4 0x140a0bbb0
namespace f4m_140a0bbb0 {
// src: PC_PDB_2019 0x140a0bbb0
// BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::~BSTArray()
// (Game/Interface/HUD/HUDActiveEffectsModel.cpp): destroys the entries, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// The effect object an entry holds (reduced: reference count at +8).
class ActiveEffect140a0bbb0
{
public:
    virtual ~ActiveEffect140a0bbb0();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerActiveEffectData, reduced)
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect140a0bbb0, BSTSmartPointerIntrusiveRefCount> spEffect;   // 00
    uint32_t uiFlags;                                                                    // 08
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template class BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace f4m_140a0bbb0

// @f4 0x140a0bcb0
namespace f4m_140a0bcb0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a0bcb0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a0bcb0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a0bcb0

// @f4 0x140a0bdc0
namespace f4m_140a0bdc0 {
extern "C" void* DAT_142d13c10[];
extern "C" void* DAT_142d13bf8[];
extern "C" uint8_t* DAT_145a60360;
extern "C" void FUN_140a0d6b0(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140a0c450(void* self);

struct AutoSpinLock_140a0bdc0 {
    BSSpinLock* lock;
    AutoSpinLock_140a0bdc0(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140a0bdc0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140a0bdc0 {
    uint8_t val;
    ~FlagWrap_140a0bdc0() {
        if (val) val = 0;
    }
};

struct EventSink_140a0bdc0 {
    void* vtbl;
    ~EventSink_140a0bdc0() {
        vtbl = DAT_142d13bf8;
    }
};

struct EventSource_140a0bdc0 : EventSink_140a0bdc0 {
    uint8_t pad08[0x20];
    FlagWrap_140a0bdc0 flag28;
    uint8_t padMid[0x7];
    BSSpinLock lock;

    ~EventSource_140a0bdc0();
};

// Unregisters and clears the UPlayerActiveEffectIconsEvent value event source under spin-lock.
// src: reasoned name
EventSource_140a0bdc0::~EventSource_140a0bdc0()
{
    vtbl = DAT_142d13c10;
    if (DAT_145a60360) {
        FUN_140a0d6b0(DAT_145a60360 + 0x10, this);
    }
    {
        AutoSpinLock_140a0bdc0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140a0c450(this);
    }
}
}   // namespace f4m_140a0bdc0

// @f4 0x140a0be50
namespace f4m_140a0be50 {
struct RegisteredObject140a0be50 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a0bcb0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60490;

void FUN_140a0be50(RegisteredObject140a0be50* self)
{
    FUN_140a0bcb0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60490 = nullptr;
}
}   // namespace f4m_140a0be50

// @f4 0x140a0bf90
namespace f4m_140a0bf90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct EndLoadGameEvent;

// src: RTTI (BSTEventSink<EndLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a0bf90(unsigned int flags);
};

template <>
void* BSTEventSink<EndLoadGameEvent>::FUN_140a0bf90(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a0bf90

// @f4 0x140a0bfe0
namespace f4m_140a0bfe0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d13bc8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a0bfe0(void** self, uint32_t flags) {
    *self = DAT_142d13bc8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a0bfe0
