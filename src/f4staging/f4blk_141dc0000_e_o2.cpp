// src/f4staging/f4blk_141dc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x141dce050
namespace f4m_141dce050 {
// FUN_141dce050: subscribes a member function of a hknpSafeEaseConstraintsAction to a Havok two-argument signal: a new member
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
    Slot* FUN_141dce050(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpSafeEaseConstraintsAction;

typedef hkSignal2<hknpWorld*, hknpConstraintId> SignalType;
typedef void (hknpSafeEaseConstraintsAction::*SlotMethod)(hknpWorld*, hknpConstraintId);

template SignalType::Slot* SignalType::FUN_141dce050<hknpSafeEaseConstraintsAction, SlotMethod>(hknpSafeEaseConstraintsAction* object, SlotMethod method, const char* name);
}   // namespace f4m_141dce050

// @f4 0x141dce130
namespace f4m_141dce130 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* FUN_141dce130()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace f4m_141dce130

// @f4 0x141dce160
namespace f4m_141dce160 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_141dce160(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace f4m_141dce160

// @f4 0x141dce1a0
namespace f4m_141dce1a0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141dce1a0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141dce1a0

// @f4 0x141dce1f0
namespace f4m_141dce1f0 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpSafeEaseConstraintsAction; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpSafeEaseConstraintsAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141dce1f0

// @f4 0x141dce230
namespace f4m_141dce230 {
extern uint8_t DAT_142e44748[];
extern uint32_t DAT_145b02960;
extern void* __imp_TlsGetValue;

struct Object_141dce230 {
    void* vtable;                 
    uint16_t unk08;               
    uint16_t unk0a;               
    uint8_t unk0c[0x44];          
    void* unk50;                  
};

struct TlsBlock_141dce230 {
    uint8_t unk00[0x58];          
    void* unk58;                  
};

struct Allocator_141dce230 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);  
};

void FUN_1416a5250(void* target, void* object);
void FUN_141884f10(void* object);

Object_141dce230* FUN_141dce230(Object_141dce230* object, int flags)
{
    object->vtable = DAT_142e44748;
    FUN_1416a5250((char*)object->unk50 + 0x558, object);
    FUN_141884f10(object);

    if (flags & 1)
    {
        uint32_t size = 0x58;
        uint16_t stored = object->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsBlock_141dce230* tls = (TlsBlock_141dce230*)TlsGetValue(DAT_145b02960);
        Allocator_141dce230* allocator = (Allocator_141dce230*)tls->unk58;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_141dce230

// @f4 0x141dce2b0
namespace f4m_141dce2b0 {
// FUN_141dce2b0: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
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
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void FUN_141dce2b0(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;  // src: RTTI
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

class __single_inheritance hknpSafeEaseConstraintsAction;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpConstraintId>::MemberSlot<hknpSafeEaseConstraintsAction, void (hknpSafeEaseConstraintsAction::*)(hknpWorld*, hknpConstraintId)>::FUN_141dce2b0(hknpWorld* p0, hknpConstraintId p1);
}   // namespace f4m_141dce2b0

// @f4 0x141dce310
namespace f4m_141dce310 {
int FUN_141dce310(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141dce310

// @f4 0x141dce330
namespace f4m_141dce330 {
// src: PC_PDB_2019 0x141dce330

class NiObject;
class NiAVObject;
class NiCloningProcess;
class BSPistonController;

extern unsigned int DAT_1438cce00;
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

class NiObject
{
public:
    virtual ~NiObject();
};

class NiCollisionObject : public NiObject
{
public:
    NiCollisionObject(NiAVObject* pkTarget) throw();
    char pad[0x10];
};

class BSPistonController : public NiCollisionObject
{
public:
    NiAVObject* pUpperMountTarget;      // 0x18
    const void* pUpperMountPoint;       // 0x20
    float fShaftLength;                 // 0x28
    float fPistonLength;                // 0x2c
    bool bEnabled;                      // 0x30
    BSPistonController() throw()
        : NiCollisionObject(0), pUpperMountTarget(0), pUpperMountPoint(0),
          fShaftLength(0.0f), fPistonLength(0.0f), bEnabled(true) {}
    void CopyMembers(BSPistonController* pkDest, NiCloningProcess& arCloneData);
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
};

class MemoryManager
{
public:
    void* Allocate(size_t uiSize, unsigned int uiAlign, bool bAlignment);
protected:
    static void UpdateInitState(char* pData, unsigned int* pState);
    friend NiObject* BSPistonController::CreateClone(NiCloningProcess& arCloneData);
};

extern MemoryManager DAT_1438cc980;

NiObject* BSPistonController::CreateClone(NiCloningProcess& arCloneData)
{
    bool needInit = DAT_1438cce00 != 2;

    struct Ctx { unsigned int saved; };
    Ctx c;
    c.saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x74;

    if (needInit)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);

    BSPistonController* pkClone = (BSPistonController*)DAT_1438cc980.Allocate(0x38, 0, false);
    if (pkClone)
        ::new ((void*)pkClone) BSPistonController;
    else
        pkClone = 0;

    CopyMembers(pkClone, arCloneData);
    DAT_146a8c9c0 = c.saved;
    return pkClone;
}
}   // namespace f4m_141dce330

// @f4 0x141dce410
namespace f4m_141dce410 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class NiObject;
class NiAVObject;

namespace BSConnectPoint
{
    struct Parent;
}

struct CloneMapEntry
{
    NiObject* key;
    NiObject* value;
    CloneMapEntry* next;
};

struct CloneMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;       // 0x0c
    uint64_t unk10;
    CloneMapEntry* sentinel; // 0x18
    uint64_t unk20;
    CloneMapEntry* entries;  // 0x28

    bool Find(NiObject* key, NiObject*& outValue) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        CloneMapEntry* found = 0;
        if (entries)
        {
            CloneMapEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next != 0)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok)
        {
            outValue = found->value;
        }
        return ok;
    }
};

class NiCloningProcess
{
public:
    CloneMap m_kCloneMap;
};

class NiCollisionObject
{
public:
    void CopyMembers(NiCollisionObject* pDest, NiCloningProcess& arCloneData);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class BSPistonController : public NiCollisionObject
{
public:
    void CopyMembers(BSPistonController* pDest, NiCloningProcess& arCloneData);

    NiAVObject* pUpperMountTarget;            // 0x18
    const BSConnectPoint::Parent* pUpperMountPoint; // 0x20
    float fShaftLength;                       // 0x28
    float fPistonLength;                      // 0x2c
    bool bEnabled;                            // 0x30
};

// src: PC_PDB_2019 0x141dce410
void BSPistonController::CopyMembers(BSPistonController* pDest, NiCloningProcess& arCloneData)
{
    AllocationContextScope scope;
    scope.Enter(0x74);

    NiCollisionObject::CopyMembers(pDest, arCloneData);
    pDest->bEnabled = bEnabled;
    pDest->fShaftLength = fShaftLength;
    pDest->fPistonLength = fPistonLength;
    pDest->pUpperMountPoint = pUpperMountPoint;
    if (pUpperMountTarget)
    {
        NiObject* cloned;
        if (arCloneData.m_kCloneMap.Find(reinterpret_cast<NiObject*>(pUpperMountTarget), cloned))
        {
            pDest->pUpperMountTarget = reinterpret_cast<NiAVObject*>(cloned);
        }
    }

    scope.Leave();
}
}   // namespace f4m_141dce410

// @f4 0x141dce510
namespace f4m_141dce510 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned char u30;
};

extern void* DAT_142e44978[];
void FUN_142971d90(Object*, unsigned int);

Object* FUN_141dce510(Object* apThis)
{
	FUN_142971d90(apThis, 0);
	apThis->u30 = 1;
	apThis->pVtable = DAT_142e44978;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141dce510

// @f4 0x141dcecb0
namespace f4m_141dcecb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142971e20(void*, int);

void* FUN_141dcecb0(void* apArg1, int apArg2)
{
    FUN_142971e20(apArg1, apArg2);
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
}   // namespace f4m_141dcecb0

// @f4 0x141dced10
namespace f4m_141dced10 {
struct NiRTTI;
extern const NiRTTI DAT_146565560;

class BSPistonController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPistonController::GetRTTI() const
{
    return &DAT_146565560;
}
}   // namespace f4m_141dced10

// @f4 0x141dced20
namespace f4m_141dced20 {
// movzx eax, byte ptr [rcx + 0x30]. // src: reasoned name

unsigned char FUN_141dced20(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x30);
}
}   // namespace f4m_141dced20

// @f4 0x141dced30
namespace f4m_141dced30 {
// movss xmm0, dword ptr [rcx + 0x2c]. // src: reasoned name

float FUN_141dced30(void* self, void* a2)
{
    return *(float*)((char*)self + 0x2c);
}
}   // namespace f4m_141dced30

// @f4 0x141dced40
namespace f4m_141dced40 {
// movss xmm0, dword ptr [rcx + 0x28]. // src: reasoned name

float FUN_141dced40(void* self, void* a2)
{
    return *(float*)((char*)self + 0x28);
}
}   // namespace f4m_141dced40

// @f4 0x141dced50
namespace f4m_141dced50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned char unk30;
};
void FUN_141dced50(UnknownRecord* record, unsigned char value)
{
    record->unk30 = value;
}
}   // namespace f4m_141dced50

// @f4 0x141dced60
namespace f4m_141dced60 {
// A small object whose first byte is a flag.
struct FlagByte
{
    unsigned char flag;
};

// src: reasoned name (sets the flag and returns the object).
FlagByte* FUN_141dced60(FlagByte* self)
{
    self->flag = 1;
    return self;
}
}   // namespace f4m_141dced60
