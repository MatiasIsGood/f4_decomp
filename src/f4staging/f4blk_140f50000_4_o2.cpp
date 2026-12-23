// src/f4staging/f4blk_140f50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f545f0
namespace f4m_140f545f0 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;  // 08
};

class TESObjectCELL;

class TESObjectREFR
{
public:
    const void* const* vtable;          // 00
    uint8_t formData[0x18];             // 08
    BSHandleRefObject handleRefObject;  // 20
    uint8_t unk30[0x88];                // 30
    TESObjectCELL* parentCell;          // B8
    uint8_t unkC0[0x10];                // C0
    NiPoint3 position;                  // D0
};

class TES
{
public:
    void FUN_1401125e0(TESObjectCELL* cell, const NiPoint3& origin, float radius, const NiPoint3* center, float range,
                       bool (*callback)(TESObjectREFR*, void*), void* data);
};

extern TES* DAT_1458cf080;
extern void* DAT_145ad46d8;
extern TESObjectREFR* DAT_145ad4708;
extern uint32_t DAT_1438cce04;
extern const float DAT_142cf41fc;
bool FUN_1403f4da0(TESObjectREFR* ref);
void FUN_14000a8a0(uint32_t* handle, TESObjectREFR* ref);
bool FUN_140f54f10(TESObjectREFR* ref, void* data);

struct Stand
{
    uint8_t unk00[0xF0];
    uint32_t targetHandle;  // F0
    uint32_t unkF4;         // F4
    bool enabled;           // F8

    bool FUN_140f545f0(TESObjectREFR* ref, void* context);
};

// Searches around the reference for the best candidate and stores its handle; returns whether one was found.
bool Stand::FUN_140f545f0(TESObjectREFR* ref, void* context)
{
    if (!enabled)
        return false;
    if (!context)
        return false;
    DAT_145ad46d8 = context;
    if (FUN_1403f4da0(ref))
        DAT_1458cf080->FUN_1401125e0(ref->parentCell, ref->position, DAT_142cf41fc, &ref->position, DAT_142cf41fc,
                                     FUN_140f54f10, ref);
    uint32_t handle;
    TESObjectREFR* best = DAT_145ad4708;
    if (best && (best->handleRefObject.refCount & 0x3FF) == 0)
        handle = DAT_1438cce04;
    else
        FUN_14000a8a0(&handle, best);
    targetHandle = handle;
    TESObjectREFR* found = DAT_145ad4708;
    bool result = found != 0;
    DAT_145ad46d8 = 0;
    if (found)
    {
        DAT_145ad4708 = 0;
        found->handleRefObject.DecRefHandle();
    }
    return result;
}
}   // namespace f4m_140f545f0

// @f4 0x140f54d30
namespace f4m_140f54d30 {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

void FUN_14021f080(void*);

void FUN_140f54d30(Object* apArg1)
{
    FUN_14021f080(&apArg1->mc8);
}
}   // namespace f4m_140f54d30

// @f4 0x140f54d50
namespace f4m_140f54d50 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiFormRefCount;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiFormRefCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject kHandleRef;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
};

template <unsigned int BITS, unsigned int MASK>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : m_handle(rhs.m_handle) {}
    bool operator==(const BSUntypedPointerHandle& rhs) const { return m_handle == rhs.m_handle; }
    void SetInvalid() { m_handle = 0; }
};

class HandleManager;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    uint32_t count() const { return BSTArrayBase::size; }
};

template <class T, class Alloc, class Key>
bool RemoveFirstEqual(BSTArray<T, Alloc>& arArray, const Key& akKey);

class PackageLocation {
public:
    void SetLocReference(TESObjectREFR* apRef);
};

class FleePackage;

class PackageTarget {
    friend class FleePackage;
public:
    void SetTargReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetTargReference(TESObjectREFR* apRef);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};

class TESPackage {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
};

class FleePackage : public TESPackage {
public:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;
    float pFleePointX, pFleePointY, pFleePointZ, fFleeTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;

    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};
template <class T>
struct NiPointerHolder {
    T* ptr;
    void Release() {
        if (ptr) {
            ptr->kHandleRef.DecRefCount();
        }
    }
};

// src: PC_PDB_2019 0x140f54d50
void FleePackage::RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    RemoveFirstEqual(AvoidRefsA, ahRef);
    if (pPackTarg && pPackTarg->GetTargReference() == ahRef) {
        if (AvoidRefsA.count() != 0) {
            pPackTarg->SetTargReference(AvoidRefsA[0]);
            NiPointer<TESObjectREFR> spRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(AvoidRefsA[0], spRef);
            NiPointerHolder<TESObjectREFR> holder = { spRef.m_pObject };
            pPackLoc->SetLocReference(holder.ptr);
            holder.Release();
        } else {
            pPackTarg->SetTargReference((TESObjectREFR*)0);
            pPackLoc->SetLocReference(0);
        }
    }
    if (ahRef == hRefFleeTo) {
        hRefFleeTo.SetInvalid();
    }
}
}   // namespace f4m_140f54d50

// @f4 0x140f54e30
namespace f4m_140f54e30 {
// src: PC_PDB_2019 0x140f54e30
// Searches the references around the actor for a guard or friend to flee to and keeps a
// handle to the one the search callback picked.

class TESObjectREFR
{
public:
    uint8_t header[0x28];
    uint32_t uiRefCountAndFlags;
    uint8_t body[0xd0 - 0x2c];
    struct NiPoint3
    {
        float x, y, z;
    } location;
};

class Actor : public TESObjectREFR
{
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class TESDataHandler;

void FUN_140112670(TESDataHandler* apDataHandler, TESObjectREFR* apRef, float afSearchRadius,
                   const TESObjectREFR::NiPoint3* apCenter, float afRadius,
                   bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiData);

extern TESDataHandler* DAT_1458cf080;
extern float DAT_142d4aaa0;
extern TESObjectREFR* DAT_145ad46d0;
extern unsigned int DAT_1438cce04;

class FleePackage
{
public:
    void FindGuardFriend(Actor* apActor);
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR* apRef, __int64 aiData);

    uint8_t package[0xf4];
    BSPointerHandle<TESObjectREFR> hRefFleeTo;
};

void FleePackage::FindGuardFriend(Actor* apActor)
{
    float fRadius = DAT_142d4aaa0;
    FUN_140112670(DAT_1458cf080, apActor, fRadius, &apActor->location, fRadius,
                                            &FleePackage::EvaluateReferenceforGuardorFriend,
                                            reinterpret_cast<__int64>(apActor));
    TESObjectREFR* found = DAT_145ad46d0;
    BSPointerHandle<TESObjectREFR> handle;
    if (found && !(found->uiRefCountAndFlags & 0x3ff))
    {
        handle.uiHandle = DAT_1438cce04;
    }
    else
    {
        BSPointerHandle<TESObjectREFR> created = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(found);
        handle.uiHandle = created.uiHandle;
    }
    DAT_145ad46d0 = 0;
    hRefFleeTo.uiHandle = handle.uiHandle;
}
}   // namespace f4m_140f54e30

// @f4 0x140f54ec0
namespace f4m_140f54ec0 {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct Target {
    char unknown000[0x28];
    uint32_t flags;
};

extern Handle DAT_1438cce04;
void FUN_14000a8a0(Handle* handle, Target* target);

// An object holding a handle at +0xf4.  src: reasoned name
struct HandleHolder {
    char unknown000[0xf4];
    Handle handle;

    void FUN_140f54ec0(Target* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void HandleHolder::FUN_140f54ec0(Target* target)
{
    HandleHolder* self = this;
    if (target && !(target->flags & 0x3ff)) {
        self->handle = DAT_1438cce04;
    } else {
        Handle made;
        FUN_14000a8a0(&made, target);
        self->handle = made;
    }
}
}   // namespace f4m_140f54ec0
