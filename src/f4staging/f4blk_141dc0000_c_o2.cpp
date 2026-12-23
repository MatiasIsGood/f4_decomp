// src/f4staging/f4blk_141dc0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141dcc010
namespace f4m_141dcc010 {
struct Inner_141dcc010 { char pad[0xa8]; bool flag; };
void FUN_141e1e1a0(Inner_141dcc010* p);

class bhkCharRigidBodyController
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual bool FUN_141dcc010();
    char pad[0x470 - 8];
    Inner_141dcc010* inner;
};

bool bhkCharRigidBodyController::FUN_141dcc010()
{
    if (!inner->flag) {
        FUN_141e1e1a0(inner);
        return true;
    }
    return false;
}
}   // namespace f4m_141dcc010

// @f4 0x141dcc040
namespace f4m_141dcc040 {
class bhkCharRigidBodyController;

void FUN_141e1e240(void* body);

// src: RTTI (slot 72 of bhkCharRigidBodyController's vtable); the function's name is not known. When the controller's
// rigid body (+0x470) is active (+0xA8), runs FUN_141e1e240 on it and answers true; otherwise false.
bool FUN_141dcc040(bhkCharRigidBodyController* object)
{
    char* body = *reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x470);
    if (body[0xA8]) {
        FUN_141e1e240(body);
        return true;
    }
    return false;
}
}   // namespace f4m_141dcc040

// @f4 0x141dcc070
namespace f4m_141dcc070 {
class bhkCharRigidBodyController;

// src: RTTI (slot 75 of bhkCharRigidBodyController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcc070(bhkCharRigidBodyController* object)
{
}
}   // namespace f4m_141dcc070

// @f4 0x141dcc080
namespace f4m_141dcc080 {
struct Object;

struct Object
{
    uint8_t pad0[0x480];
    unsigned char m480; // +0x480
};

void FUN_141e1bb10(void*);

void FUN_141dcc080(Object* apArg1)
{
    FUN_141e1bb10(&apArg1->m480);
}
}   // namespace f4m_141dcc080

// @f4 0x141dcc0a0
namespace f4m_141dcc0a0 {
void FUN_141b10d00(BSTArrayBase* apBase);
bool FUN_141b10d50(BSTArrayBase* apBase, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCount, uint32_t auiItemSize);
void FUN_141b10fc0(BSTArrayBase* apBase);
void FUN_141b114b0(BSScrapArrayAllocator* apAllocator);

struct CollisionFilterInfo
{
    uint32_t layer : 7;
    uint32_t pad : 9;
    uint32_t group : 16;
};

struct CharacterCollision
{
    uint8_t bodyData[0x44];
    CollisionFilterInfo filterInfo;
};

struct CollisionArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    CollisionArray(uint32_t auiReserve)
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, auiReserve, sizeof(CharacterCollision*));
    }

    void Destroy()
    {
        if (allocator.data)
        {
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    uint32_t GetSize() const { return base.size; }
    CharacterCollision* operator[](uint32_t auiIndex) const { return static_cast<CharacterCollision**>(allocator.data)[auiIndex]; }
};

extern float DAT_146565470;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class bhkCharRigidBodyController
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot08();
    virtual void VirtualSlot10();
    virtual void VirtualSlot18();
    virtual void VirtualSlot20();
    virtual void VirtualSlot28();
    virtual void VirtualSlot30();
    virtual void VirtualSlot38();
    virtual void VirtualSlot40();
    virtual void VirtualSlot48();
    virtual void VirtualSlot50();
    virtual void VirtualSlot58();
    virtual void VirtualSlot60();
    virtual void VirtualSlot68();
    virtual void VirtualSlot70();
    virtual void VirtualSlot78();
    virtual void VirtualSlot80();
    virtual void VirtualSlot88();
    virtual void VirtualSlot90();
    virtual void VirtualSlot98();
    virtual void VirtualSlotA0();
    virtual void VirtualSlotA8();
    virtual void VirtualSlotB0();
    virtual void VirtualSlotB8();
    virtual void VirtualSlotC0();
    virtual void VirtualSlotC8();
    virtual void VirtualSlotD0();
    virtual void VirtualSlotD8();
    virtual void VirtualSlotE0();
    virtual void VirtualSlotE8();
    virtual void VirtualSlotF0();
    virtual void VirtualSlotF8();
    virtual void VirtualSlot100();
    virtual void VirtualSlot108();
    virtual void VirtualSlot110();
    virtual void VirtualSlot118();
    virtual void VirtualSlot120();
    virtual void VirtualSlot128();
    virtual void VirtualSlot130();
    virtual void VirtualSlot138();
    virtual void VirtualSlot140();
    virtual void VirtualSlot148();
    virtual void VirtualSlot150();
    virtual void VirtualSlot158();
    virtual void VirtualSlot160();
    virtual void VirtualSlot168();
    virtual void VirtualSlot170();
    virtual void VirtualSlot178();
    virtual void VirtualSlot180();
    virtual void VirtualSlot188();
    virtual void VirtualSlot190();
    virtual void VirtualSlot198();
    virtual void VirtualSlot1A0();
    virtual void VirtualSlot1A8();
    virtual void VirtualSlot1B0();
    virtual void VirtualSlot1B8();
    virtual void VirtualSlot1C0();
    virtual void VirtualSlot1C8();
    virtual void ApplyStickyImpulse(const hkVector4f& arImpulse);
    virtual void VirtualSlot1D8();
    virtual void VirtualSlot1E0();
    virtual void VirtualSlot1E8();
    virtual void VirtualSlot1F0();
    virtual void VirtualSlot1F8();
    virtual void VirtualSlot200();
    virtual void VirtualSlot208();
    virtual void VirtualSlot210();
    virtual void VirtualSlot218();
    virtual void VirtualSlot220();
    virtual void GetCollisions(CollisionArray& arCollisions);

    void CheckStickyCollisions();

    uint8_t controllerData[0x42c];
    uint32_t uiStickyCollisionCount;
    uint32_t uiStickyGroup;
    bool bStickyFlag;
    bool bStickyEnabled;
};

// src: PC_PDB_2019 0x141dcc0a0
void bhkCharRigidBodyController::CheckStickyCollisions()
{
    uiStickyCollisionCount = 0;
    CollisionArray colA(20);
    GetCollisions(colA);
    uint32_t count = colA.GetSize();
    CharacterCollision** entries = static_cast<CharacterCollision**>(colA.allocator.data);
    for (uint32_t i = 0; i < count; ++i)
    {
        CharacterCollision** entry = entries + i;
        CharacterCollision* point = *entry;
        CollisionFilterInfo info = point->filterInfo;
        if (info.layer == 30)
        {
            uint32_t group = uiStickyGroup;
            if (group == 0 || info.group == group)
                ++uiStickyCollisionCount;
        }
    }

    if (bStickyEnabled && uiStickyCollisionCount > 0)
    {
        hkVector4f impulse;
        float scale = DAT_146565470;
        impulse(0) = DAT_145c08da0 * scale;
        impulse(2) = DAT_145c08da8 * scale;
        impulse(1) = DAT_145c08da4 * scale;
        impulse(3) = 0.0f;
        ApplyStickyImpulse(impulse);
    }
    colA.Destroy();
}
}   // namespace f4m_141dcc0a0

// @f4 0x141dccd30
namespace f4m_141dccd30 {
int32_t FUN_141dccd30(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_141dccd30

// @f4 0x141dccd80
namespace f4m_141dccd80 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_141dccd80(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_141dccd80

// @f4 0x141dccdd0
namespace f4m_141dccdd0 {
// FUN_141dccdd0: allocates space for a_count 64-byte blocks (rounded up to 128 bytes) from the
// current thread's bump allocator, falling back to the slow path when it does not fit.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long DAT_145b02960;

struct ThreadBumpAllocator
{
    unsigned char pad00[0x10];
    int limit;
    unsigned char pad14[0x4];
    char* cursor;
    char* end;
};

void* FUN_141506f20(ThreadBumpAllocator* a_allocator, int a_size);

void* FUN_141dccdd0(int a_count)
{
    ThreadBumpAllocator* allocator = static_cast<ThreadBumpAllocator*>(TlsGetValue(DAT_145b02960));
    int size = (a_count * 64 + 0x7f) & ~0x7f;
    char* block = allocator->cursor;
    char* next = block + size;
    if (size <= allocator->limit && next <= allocator->end) {
        allocator->cursor = next;
        return block;
    }
    return FUN_141506f20(allocator, size);
}
}   // namespace f4m_141dccdd0

// @f4 0x141dcce20
namespace f4m_141dcce20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ThreadScrapBlock
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* base;
};

extern unsigned long DAT_145b02960;

void FUN_141507190(ThreadScrapBlock* block, void* mem, int size);

void FUN_141dcce20(void* mem, int count)
{
    int size = (count * 64 + 127) & ~127;
    ThreadScrapBlock* block = (ThreadScrapBlock*)TlsGetValue(DAT_145b02960);
    int aligned = (size + 15) & ~15;
    if (size <= block->maxSize && (char*)mem + aligned == block->top && block->base != mem)
    {
        block->top = (char*)mem;
        return;
    }
    FUN_141507190(block, mem, aligned);
}
}   // namespace f4m_141dcce20

// @f4 0x141dcce90
namespace f4m_141dcce90 {
// FUN_141dcce90: subscribes a member function of an bhkCharRigidBodyController to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *DAT_145b02960.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* FUN_141dcce90(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __multiple_inheritance bhkCharRigidBodyController;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (bhkCharRigidBodyController::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::FUN_141dcce90<bhkCharRigidBodyController, CollisionHandler>(bhkCharRigidBodyController* object, CollisionHandler method, const char* name);
}   // namespace f4m_141dcce90

// @f4 0x141dccf20
namespace f4m_141dccf20 {
extern void FUN_1416a52e0(void* a, void* b, void* c, void* d, int e);

void* FUN_141dccf20(void* a, void* b, void* c, void* d) {
    FUN_1416a52e0(a, b, c, d, 0x10);
    return b;
}
}   // namespace f4m_141dccf20

// @f4 0x141dccf40
namespace f4m_141dccf40 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void FUN_141b10d00(void* arrayBase);

void FUN_141b10d50(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* FUN_141dccf40(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    FUN_141b10d50(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141dccf40

// @f4 0x141dccfb0
namespace f4m_141dccfb0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>
class NiPointerBhkCharProxyControllerScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerBhkCharProxyControllerScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerBhkCharProxyControllerScrapBSTArray* NiPointerBhkCharProxyControllerScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(NiPointer<bhkCharProxyController>) */);
    return this;
}
}   // namespace f4m_141dccfb0
