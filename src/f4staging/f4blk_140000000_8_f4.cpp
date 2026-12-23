// src/f4staging/f4blk_140000000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <stddef.h>

// @f4 0x140008b10
namespace f4m_140008b10 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


class TESObjectCELL;
class TESBoundObject;
class ExtraDataList;
class BGSInventoryList;
struct LOADED_REF_DATA;
class TESWorldSpace;

template <class T, class Handle>
class BSPointerHandle;
template <int I, int J>
class BSUntypedPointerHandle;

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown140008b10Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown140008b10Array<void*> actorValueSinks;
    Unknown140008b10Array<void*> actorValuePendingRegisters;
    Unknown140008b10Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The thread's memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under one memory context.
struct Unknown140008b10ContextScope {
    explicit Unknown140008b10ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown140008b10ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// A 3x3 rotation matrix.  src: PC_PDB_2019 NiMatrix3
class NiMatrix3 {
public:
    float entry[3][4];
};

// A rotation, translation and scale.  src: PC_PDB_2019 NiTransform
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// A shape used for AI locations.  src: PC_PDB_2019 BGSPrimitive
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();

    int eType;
    NiPoint3 Radii;
    void* spNode;
};

// A location the AI can be sent to.  src: PC_PDB_2019 IAIWorldLocation (vtable slots from BGSAIWorldLocationPrimitive's vtable)
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const;
    virtual bool IsInSameSpaceAs(TESObjectREFR* apThatRef) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const = 0;
    virtual bool IsRefAt(TESObjectREFR* apThatRef) const = 0;
};

// src: PC_PDB_2019 BGSAIWorldLocation
class BGSAIWorldLocation : public IAIWorldLocation {
};

// src: PC_PDB_2019 BGSTypedItem
template <class T, class Base>
class BGSTypedItem : public Base {
};

// Makes objects of one kind.  src: PC_PDB_2019 IBSTCreator
template <class Base>
struct IBSTCreator {
    virtual ~IBSTCreator();
    virtual Base* Create() = 0;
};

// Makes objects of a derived kind.  src: PC_PDB_2019 BSTDerivedCreator (vtable slot 1 is Create)
template <class T, class Base>
struct BSTDerivedCreator : public IBSTCreator<Base> {
    virtual T* Create();
};

// A location given by a primitive placed with a reference.  src: PC_PDB_2019 BGSAIWorldLocationPrimitive
class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual IAIWorldLocation* Clone() const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const;
    virtual bool IsRefAt(TESObjectREFR* apThatRef) const;

    static BGSAIWorldLocationPrimitive* Allocate(const NiPointer<TESObjectREFR>& aspRef);

protected:
    // src: f4decomp_symbols.json (BGSAIWorldLocationPrimitive::Setup)
    void Setup();

public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSPrimitive* pPrim;
    NiPoint3 Point;
    NiTransform InvTransform;
    bool bResolved;
};

// The creator of primitive locations (read by Allocate).
extern BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>* DAT_1438cd010;

// A new primitive location for the reference.
// src: PC_PDB_2019 0x140009570
inline BGSAIWorldLocationPrimitive* BGSAIWorldLocationPrimitive::Allocate(const NiPointer<TESObjectREFR>& aspRef)
{
    BGSAIWorldLocationPrimitive* pLocation = DAT_1438cd010->Create();
    pLocation->hRef = aspRef->GetHandle();
    pLocation->Setup();
    return pLocation;
}

// A copy of this location, or nothing when the reference is gone.
// src: PC_PDB_2019 0x140008b10
IAIWorldLocation* BGSAIWorldLocationPrimitive::Clone() const
{
    Unknown140008b10ContextScope scope(0x70);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref) {
        return Allocate(spref);
    }
    return nullptr;
}
}   // namespace f4m_140008b10

// @f4 0x140008bd0
namespace f4m_140008bd0 {
class HandleManager;
class IAIWorldLocation;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BGSAIWorldLocationPrimitive: the members hRef, pPrim and Point. Its base class
// BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>, which owns the virtual table pointer, is folded in)
// src: RTTI (Clone in virtual slot 1, RecycleChildren in slot 2, GetRefDistanceSqFrom in slot 4)
class BGSAIWorldLocationPrimitive
{
public:
    virtual ~BGSAIWorldLocationPrimitive();                             // 00
    virtual IAIWorldLocation* Clone() const;                            // 01
    virtual void RecycleChildren() const;                               // 02
    // src: reasoned name (slot 3, inherited from the base class: tells whether a reference can be measured
    // against this location)
    virtual bool IsRefMeasurable(TESObjectREFR* apRef) const;           // 03
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const; // 04

    BSPointerHandle<TESObjectREFR> hRef;    // 08  the reference that carries the primitive
    void* pPrim;                            // 10  BGSPrimitive*
    NiPoint3 Point;                         // 18  the primitive's position
};

// src: reasoned name (the distance returned when there is nothing to measure: the largest float)
extern const float DAT_142c48d68;

// src: PC_PDB_2019 0x140008bd0
float BGSAIWorldLocationPrimitive::GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const
{
    float fDistSq = DAT_142c48d68;
    // Look the reference that carries the primitive up by its handle.
    // Q14: the lookup fills a plain pointer and a second holder takes over the release; one holder with the
    // destructor handed straight to GetSmartPointer compiles differently.
    NiPointer<TESObjectREFR> pref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, pref);
    BSScopedHandleRef<TESObjectREFR> spref(pref);
    if (spref) {
        if (IsRefMeasurable(apThatRef)) {
            // Squared distance from the primitive's position to the other reference.
            float dx = Point.x - apThatRef->data.Location.x;
            float dy = Point.y - apThatRef->data.Location.y;
            float dz = Point.z - apThatRef->data.Location.z;
            // Q14: the sum is built up term by term; written as one expression the compiler adds the terms in
            // another order.
            fDistSq = dx * dx;
            fDistSq += dy * dy;
            fDistSq += dz * dz;
        }
    }
    return fDistSq;
}
}   // namespace f4m_140008bd0

// @f4 0x140008ca0
namespace f4m_140008ca0 {
struct __declspec(align(16)) NiPoint3A {
    float x, y, z;
    NiPoint3A() {}
    NiPoint3 ToPoint3() const { NiPoint3 r = { x, y, z }; return r; }
    NiPoint3A &operator=(const NiPoint3A &p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); return *this; }
    NiPoint3A(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3A operator*(float scale) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(scale)));
        return r;
    }
    NiPoint3A operator+(const NiPoint3A &p) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
        return r;
    }
};
struct NiPoint4 {
    float x, y, z, w;
};
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 m_pEntry[3];
};
static inline NiPoint3A Rotate(const NiMatrix3 &rot, const NiPoint3A &p) {
    NiPoint3A r;
    r.x = p.x * rot.m_pEntry[0].x + p.y * rot.m_pEntry[1].x + p.z * rot.m_pEntry[2].x;
    r.y = p.x * rot.m_pEntry[0].y + p.y * rot.m_pEntry[1].y + p.z * rot.m_pEntry[2].y;
    r.z = p.x * rot.m_pEntry[0].z + p.y * rot.m_pEntry[1].z + p.z * rot.m_pEntry[2].z;
    return r;
}
struct NiTransform {
    NiPoint3A operator*(const NiPoint3A &p) const {
        return Rotate(m_Rotate, p) * m_fScale + NiPoint3A(m_Translate);
    }
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char data30[0xd0 - 0x30];
    NiPoint3A Location;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManager)
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void Unk08();
    virtual void Unk10();
    virtual bool IsInside(const NiPoint3 &arPoint) const;
};

extern const NiPoint3 DAT_1436cb318;

class BGSAIWorldLocation {
public:
    virtual ~BGSAIWorldLocation();
    virtual void Unk08();
    virtual void Unk10();
    virtual bool IsRefInLocation(TESObjectREFR *apThatRef) const;
};

class BGSAIWorldLocationPrimitive : public BGSAIWorldLocation {
public:
    virtual bool IsRefAt(TESObjectREFR *apThatRef) const;
    ObjectRefHandle hRef;
    BGSPrimitive *pPrim;
    NiPoint3 Point;
    NiTransform InvTransform;
    bool bResolved;
};

// src: PC_PDB_2019 0x140008ca0
bool BGSAIWorldLocationPrimitive::IsRefAt(TESObjectREFR *apThatRef) const
{
    bool result = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref) {
        if (IsRefInLocation(apThatRef)) {
            NiPoint3A untransformedPoint = apThatRef->Location + NiPoint3A(DAT_1436cb318);
            NiPoint3A point;
            point = InvTransform * untransformedPoint;
            NiPoint3 transformedPoint = { point.x, point.y, point.z };
            result = pPrim->IsInside(transformedPoint);
        }
    }
    return result;
}
}   // namespace f4m_140008ca0

// @f4 0x140008f80
namespace f4m_140008f80 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class TESWorldSpace;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetWorldspace)
    TESWorldSpace* GetWorldspace();
    // src: f4decomp_symbols.json (TESObjectREFR::CanBeMoved)
    bool CanBeMoved();
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A 3x3 rotation matrix.  src: PC_PDB_2019 NiMatrix3
class NiMatrix3 {
public:
    float entry[3][4];
};

// A rotation, translation and scale.  src: PC_PDB_2019 NiTransform
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// A shape used for AI locations.  src: PC_PDB_2019 BGSPrimitive
class BGSPrimitive {
public:
    virtual ~BGSPrimitive();

    int eType;
    NiPoint3 Radii;
    void* spNode;
};

// A location the AI can be sent to.  src: PC_PDB_2019 BGSAIWorldLocation
class BGSAIWorldLocation {
public:
    virtual ~BGSAIWorldLocation();
};

// src: PC_PDB_2019 BGSTypedItem
template <class T, class Base>
class BGSTypedItem : public Base {
};

class TESWorldSpace;

// A location given by a primitive placed with a reference.  src: PC_PDB_2019 BGSAIWorldLocationPrimitive
class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation> {
public:
    virtual float GetHeight() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual bool IsMobile() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSPrimitive* pPrim;
    NiPoint3 Point;
    NiTransform InvTransform;
    bool bResolved;
};

// The worldspace of the reference, if it still exists.
// src: PC_PDB_2019 0x140008f80
TESWorldSpace* BGSAIWorldLocationPrimitive::GetWorldSpace() const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    if (spref) {
        return spref->GetWorldspace();
    }
    return nullptr;
}
}   // namespace f4m_140008f80
