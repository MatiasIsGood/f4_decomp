// src/f4staging/f4blk_141d70000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141d76020
namespace f4m_141d76020 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414ae960(void* self, uint32_t offset, uint32_t value);

extern "C" void FUN_141d76020(uint32_t value, uint32_t index)
{
    void* tls = TlsGetValue(DAT_145b02960);
    void* base = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    FUN_1414ae960(base, index * 0x8200, value);
}
}   // namespace f4m_141d76020

// @f4 0x141d76060
namespace f4m_141d76060 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_1414ae9c0(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void FUN_141d76060(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    FUN_1414ae9c0(r->m_heap, p);
}
}   // namespace f4m_141d76060

// @f4 0x141d76110
namespace f4m_141d76110 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;
extern const void* DAT_142c86ac8[];
extern const void* DAT_142e3dcf0[];

class hknpWorld;
class hknpBodyManager;

class HeapAllocator
{
public:
    virtual void V00();
    virtual void* BlockAlloc(int numBytes);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    HeapAllocator* heap;
};

typedef void (*BodyManagerCallback)(hknpWorld* world, hknpBodyManager* manager);

struct SignalSlot
{
    const void* const* vtable;
    SignalSlot* next;
    void* object;
    BodyManagerCallback function;

    void Init(SignalSlot* nextSlot, void* owner)
    {
        next = nextSlot;
        object = owner;
    }
};

struct BodyManagerSignal
{
    SignalSlot* slots;

    SignalSlot* GetFirst() const { return reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }

    SignalSlot* FUN_141d76110(BodyManagerCallback function);
};

SignalSlot* BodyManagerSignal::FUN_141d76110(BodyManagerCallback function)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
    SignalSlot* slot = static_cast<SignalSlot*>(router->heap->BlockAlloc(sizeof(SignalSlot)));
    if (slot)
    {
        slot->vtable = DAT_142c86ac8;
        slot->next = GetFirst();
        void** owner = &slot->object;
        *owner = 0;
        slots = reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slot) | GetFlags());
        slot->function = function;
        slot->vtable = DAT_142e3dcf0;
        return slot;
    }
    return 0;
}
}   // namespace f4m_141d76110

// @f4 0x141d76190
namespace f4m_141d76190 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpConstraintManager*>::subscribe<void (*)(hknpWorld*,hknpConstraintManager*)>

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142e3dd70[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* FUN_141d76190(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142e3dd70;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_141d76190

// @f4 0x141d76210
namespace f4m_141d76210 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpMotionManager*>::subscribe<void (*)(hknpWorld*,hknpMotionManager*)>

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142e3dd30[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* FUN_141d76210(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142e3dd30;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_141d76210

// @f4 0x141d76290
namespace f4m_141d76290 {
// FUN_141d76290: subscribes a member function of a bhkTrapListener to a Havok two-argument signal: a new member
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
    Slot* FUN_141d76290(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance bhkTrapListener;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (bhkTrapListener::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::FUN_141d76290<bhkTrapListener, SlotMethod>(bhkTrapListener* object, SlotMethod method, const char* name);
}   // namespace f4m_141d76290

// @f4 0x141d76320
namespace f4m_141d76320 {
// FUN_141d76320: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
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
    Slot* FUN_141d76320(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpSolverData;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpSolverData*> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpSolverData*);

template SignalType::Slot* SignalType::FUN_141d76320<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace f4m_141d76320

// @f4 0x141d763b0
namespace f4m_141d763b0 {
// FUN_141d763b0: subscribes a member function of a hknpBSWorld to a Havok three-argument signal: a new member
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

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the three-argument signal)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1, P2 p2) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1, p2); }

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
    Slot* FUN_141d763b0(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpConstraintCinfo;
// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);

template SignalType::Slot* SignalType::FUN_141d763b0<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace f4m_141d763b0

// @f4 0x141d76440
namespace f4m_141d76440 {
// src: PDB 1.10.155 - hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char DAT_142c86ac8[]; // hkSlot::`vftable'
extern const unsigned char DAT_142e3de10[]; // member slot `vftable'
extern unsigned DAT_145b02960;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* FUN_141d76440(Signal* signal, void* observer, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(DAT_145b02960);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = DAT_142c86ac8;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = observer;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = DAT_142e3de10;
        return slot;
    }
    return nullptr;
}
}   // namespace f4m_141d76440

// @f4 0x141d764d0
namespace f4m_141d764d0 {
// FUN_141d764d0: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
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
    Slot* FUN_141d764d0(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::FUN_141d764d0<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace f4m_141d764d0

// @f4 0x141d76560
namespace f4m_141d76560 {
extern void FUN_141b10930(void* object);

// src: reasoned name; initializes a retained pointer and acquires its non-null object.
void** InitializeRetainedObjectPointer(void** destination, void* object)
{
    *destination = object;
    if (object)
        FUN_141b10930(object);
    return destination;
}
}   // namespace f4m_141d76560

// @f4 0x141d76590
namespace f4m_141d76590 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141d76590(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141d76590

// @f4 0x141d765b0
namespace f4m_141d765b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d765b0: construct the array allocator and base, then return it.
void* FUN_141d765b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765b0

// @f4 0x141d765d0
namespace f4m_141d765d0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d765d0: construct the array allocator and base, then return it.
void* FUN_141d765d0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765d0

// @f4 0x141d765f0
namespace f4m_141d765f0 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d765f0: construct the array allocator and base, then return it.
void* FUN_141d765f0(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d765f0

// @f4 0x141d76610
namespace f4m_141d76610 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d76610: construct the array allocator and base, then return it.
void* FUN_141d76610(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76610

// @f4 0x141d76630
namespace f4m_141d76630 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d76630: construct the array allocator and base, then return it.
void* FUN_141d76630(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76630

// @f4 0x141d76650
namespace f4m_141d76650 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d76650: construct the array allocator and base, then return it.
void* FUN_141d76650(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76650

// @f4 0x141d76670
namespace f4m_141d76670 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d76670: construct the array allocator and base, then return it.
void* FUN_141d76670(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76670

// @f4 0x141d76690
namespace f4m_141d76690 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d76690: construct the array allocator and base, then return it.
void* FUN_141d76690(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76690

// @f4 0x141d766b0
namespace f4m_141d766b0 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d766b0: construct the array allocator and base, then return it.
void* FUN_141d766b0(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d766b0

// @f4 0x141d766d0
namespace f4m_141d766d0 {
// A heap-allocated BSTArray: allocator block, then the element count.
struct HeapArrayHeader {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// src: reasoned name (constructs the allocator, then the element count, and returns the array)
HeapArrayHeader* HeapArrayHeader_Construct(HeapArrayHeader* array)
{
    FUN_141b10fd0(&array->allocator);
    FUN_141b10d00(&array->base);
    return array;
}
}   // namespace f4m_141d766d0

// @f4 0x141d766f0
namespace f4m_141d766f0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d766f0: construct the array allocator and base, then return it.
void* FUN_141d766f0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d766f0

// @f4 0x141d76710
namespace f4m_141d76710 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141d76710: construct the array allocator and base, then return it.
void* FUN_141d76710(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141d76710

// @f4 0x141d76ba0
namespace f4m_141d76ba0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141d76ba0 {
    // Takes a reference.
    hkRefPtr_141d76ba0(const hkRefPtr_141d76ba0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A Havok record: three ints, a vector, a reference-counted object, an int and a pointer.  src: reasoned (layout)
struct HavokReferenceRecord_141d76ba0 {
    HavokReferenceRecord_141d76ba0(const HavokReferenceRecord_141d76ba0& other);

    int32_t a;
    int32_t b;
    int32_t c;
    __m128 vector;
    hkRefPtr_141d76ba0 object;
    int32_t d;
    void* user;
};

// src: reasoned (copy constructor)
HavokReferenceRecord_141d76ba0::HavokReferenceRecord_141d76ba0(const HavokReferenceRecord_141d76ba0& other)
    : a(other.a), b(other.b), c(other.c), vector(other.vector), object(other.object), d(other.d), user(other.user)
{
}
}   // namespace f4m_141d76ba0

// @f4 0x141d76c20
namespace f4m_141d76c20 {
class hknpBSWorld;

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0
    };
};

class hknpScaledConvexShape : public hknpShape {
};

struct hknpApiCommand {
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
};

namespace DeferredPhysicsWorld {

struct hknpBSScaleConvexShapeCommand : public hknpApiCommand {
    hkVector4f m_scale;
    hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
    hknpShape::ScaleMode m_scaleMode;
};

template <class T>
struct Command {
    Command(const T& arNPCommand, hknpBSWorld* apPhysicsWorld);

    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};

// src: PC_PDB_2019 0x141d76c20
template <>
Command<hknpBSScaleConvexShapeCommand>::Command(
    const hknpBSScaleConvexShapeCommand& arNPCommand,
    hknpBSWorld* apPhysicsWorld)
    : NPCommand(arNPCommand)
    , pPhysicsWorld(apPhysicsWorld) {
}

} // namespace DeferredPhysicsWorld
}   // namespace f4m_141d76c20

// @f4 0x141d76c90
namespace f4m_141d76c90 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
};



Object* FUN_141d76c90(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->u10 = auiArg2;
	apThis->uc = v0;
	return apThis;
}
}   // namespace f4m_141d76c90

// @f4 0x141d76cb0
namespace f4m_141d76cb0 {
struct VectorRecord
{
    uint32_t type;
    uint32_t flags;
    uint32_t index;
    uint32_t count;
    __m128 vector;
    void* payload;

    VectorRecord& FUN_141d76cb0(const VectorRecord& source);
};

VectorRecord& VectorRecord::FUN_141d76cb0(const VectorRecord& source)
{
    type = source.type;
    flags = source.flags;
    index = source.index;
    count = source.count;
    vector = source.vector;
    payload = source.payload;
    return *this;
}
}   // namespace f4m_141d76cb0

// @f4 0x141d76ce0
namespace f4m_141d76ce0 {
uint64_t FUN_141d76ce0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg3;
    return arg1;
}
}   // namespace f4m_141d76ce0

// @f4 0x141d76d10
namespace f4m_141d76d10 {
// src: reasoned name. Copies a fixed-size header block including its trailing word.
struct Base
{
    int field00;    // 0x00
    int field04;    // 0x04
    int field08;    // 0x08
    int field0C;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
    uint64_t field50;  // 0x50
};

Base* FUN_141d76d10(Base* self, Base* src)
{
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    self->field0C = src->field0C;
    __m128 a = src->v20;
    __m128 b = src->v30;
    __m128 c = src->v40;
    __m128 d = src->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    self->field50 = src->field50;
    return self;
}
}   // namespace f4m_141d76d10

// @f4 0x141d76d60
namespace f4m_141d76d60 {
// src: reasoned name. Copies a fixed-size header block and stores a trailing id.
struct Base
{
    int field00;    // 0x00
    int field04;    // 0x04
    int field08;    // 0x08
    int field0C;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
};

struct Big : Base
{
    uint64_t field50;  // 0x50
};

Big* FUN_141d76d60(Big* self, Base* src, uint64_t id)
{
    uint64_t* tail = &self->field50;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    self->field0C = src->field0C;
    __m128 a = src->v20;
    __m128 b = src->v30;
    __m128 c = src->v40;
    __m128 d = src->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    *tail = id;
    return self;
}
}   // namespace f4m_141d76d60

// @f4 0x141d76da0
namespace f4m_141d76da0 {
struct FUN_141d76da0_Data
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    __m128 unknown010;
    __m128 unknown020;
    uint64_t unknown030;
};

FUN_141d76da0_Data* FUN_141d76da0(FUN_141d76da0_Data* object, const FUN_141d76da0_Data& source)
{
    object->unknown000 = source.unknown000;
    object->unknown004 = source.unknown004;
    object->unknown008 = source.unknown008;
    object->unknown010 = source.unknown010;
    object->unknown020 = source.unknown020;
    object->unknown030 = source.unknown030;
    return object;
}
}   // namespace f4m_141d76da0

// @f4 0x141d76dd0
namespace f4m_141d76dd0 {
// src: reasoned name. Copies a short header block and stores a trailing id.
struct Data
{
    int field00;      // 0x00
    int field04;      // 0x04
    int field08;      // 0x08
    __m128 v10;       // 0x10
    __m128 v20;       // 0x20
    uint64_t field30; // 0x30
};

Data* FUN_141d76dd0(Data* self, Data* src, uint64_t id)
{
    uint64_t* tail = &self->field30;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    Data* result = self;
    self->v10 = src->v10;
    self->v20 = src->v20;
    *tail = id;
    return result;
}
}   // namespace f4m_141d76dd0

// @f4 0x141d76e00
namespace f4m_141d76e00 {
// src: PC_PDB_2019 0x141d76e00 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c86ac8[];
extern uint8_t DAT_142e3dcf0[];

uint64_t FUN_141d76e00(uint8_t* a0, uint8_t* a1, uint64_t a2)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142c86ac8;
    *(uint64_t*)(a0 + 0x8) = (*(uint64_t*)(a1) & 0xfffffffffffffffcull);
    ((uint64_t*)(a0 + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(a1) = ((uint64_t)(*(uint32_t*)(a1) & 3) | (uint64_t)a0);
    *(uint64_t*)(a0 + 0x18) = a2;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e3dcf0;
    return (uint64_t)a0;
}
}   // namespace f4m_141d76e00

// @f4 0x141d76e40
namespace f4m_141d76e40 {
// src: PC_PDB_2019 0x141d76e40 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c86ac8[];
extern uint8_t DAT_142e3dd70[];

uint64_t FUN_141d76e40(uint8_t* a0, uint8_t* a1, uint64_t a2)
{
    *(uint64_t*)(a0) = (uint64_t)DAT_142c86ac8;
    *(uint64_t*)(a0 + 0x8) = (*(uint64_t*)(a1) & 0xfffffffffffffffcull);
    ((uint64_t*)(a0 + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(a1) = ((uint64_t)(*(uint32_t*)(a1) & 3) | (uint64_t)a0);
    *(uint64_t*)(a0 + 0x18) = a2;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e3dd70;
    return (uint64_t)a0;
}
}   // namespace f4m_141d76e40

// @f4 0x141d76e80
namespace f4m_141d76e80 {
class hknpWorld;
class hknpMotionManager;

// A signal keeps a singly linked list of slots; the low two bits of the head pointer are flags.
struct hkSlot;
struct hkSignal {
    hkSlot* slots;
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }
    hkSlot* GetFirst() const { return reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
};

// src: RTTI
struct hkSlot {
    hkSlot(hkSignal* signal) : next(signal->GetFirst()) {
        void** slot = &object;
        *slot = 0;
        signal->slots = reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(this) | signal->GetFlags());
    }

    virtual void Unk00();
    virtual void Unk01() = 0;

    hkSlot* next;  // +0x08
    void* object;  // +0x10
};

// src: RTTI
template <class P1, class P2>
struct hkSignal2 : hkSignal {
    template <class F>
    struct GlobalSlot : hkSlot {
        GlobalSlot(hkSignal2* signal, F function);

        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();

        F function;  // +0x18
    };
};

// src: RTTI (hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot vtable)
template <>
template <>
hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot<void (*)(hknpWorld*, hknpMotionManager*)>::GlobalSlot(
    hkSignal2* signal, void (*callback)(hknpWorld*, hknpMotionManager*))
    : hkSlot(signal), function(callback) {}
}   // namespace f4m_141d76e80

// @f4 0x141d76ec0
namespace f4m_141d76ec0 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3de30: MemberSlot of bhkTrapListener).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3de30;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class bhkTrapListener
{
};

// MemberSlot<bhkTrapListener, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76ec0 : HavokSlot
{
	typedef void (bhkTrapListener::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76ec0* FUN_141d76ec0(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76ec0* MemberSlot_141d76ec0::FUN_141d76ec0(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3de30;
	return this;
}
}   // namespace f4m_141d76ec0

// @f4 0x141d76f00
namespace f4m_141d76f00 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3dd90: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3dd90;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f00 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f00* FUN_141d76f00(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f00* MemberSlot_141d76f00::FUN_141d76f00(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3dd90;
	return this;
}
}   // namespace f4m_141d76f00

// @f4 0x141d76f40
namespace f4m_141d76f40 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3ddf0: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3ddf0;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f40 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f40* FUN_141d76f40(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f40* MemberSlot_141d76f40::FUN_141d76f40(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3ddf0;
	return this;
}
}   // namespace f4m_141d76f40

// @f4 0x141d76f80
namespace f4m_141d76f80 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3de10: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3de10;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76f80 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76f80* FUN_141d76f80(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76f80* MemberSlot_141d76f80::FUN_141d76f80(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3de10;
	return this;
}
}   // namespace f4m_141d76f80

// @f4 0x141d76fc0
namespace f4m_141d76fc0 {
// src: RTTI (??_7hkSlot@@6B@ at DAT_142c86ac8, and the MemberSlot vtable at DAT_142e3ddb0: MemberSlot of hknpBSWorld).
extern const void* const DAT_142c86ac8;
extern const void* const DAT_142e3ddb0;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct MemberSlot_141d76fc0 : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	MemberSlot_141d76fc0* FUN_141d76fc0(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
MemberSlot_141d76fc0* MemberSlot_141d76fc0::FUN_141d76fc0(HavokSignalHead* a_signal, void* a_object, Method a_method)
{
	m_vtable = &DAT_142c86ac8;
	m_next = a_signal->m_slots & ~static_cast<uintptr_t>(3);
	m_object = a_object;
	a_signal->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(a_signal->m_slots) & 3);
	m_method = a_method;
	m_vtable = &DAT_142e3ddb0;
	return this;
}
}   // namespace f4m_141d76fc0
