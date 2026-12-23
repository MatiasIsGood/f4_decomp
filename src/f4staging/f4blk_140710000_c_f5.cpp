// src/f4staging/f4blk_140710000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14071c510
namespace f4m_14071c510 {
class TESWorldSpace;
class HandleManager;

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

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;   // src: PC_PDB_2019 0x14040f290
    // src: PC_PDB_2019 0x140408390 (TESObjectREFR::GetModelBoundXYSize, a name not bound to its address yet)
    float FUN_140408390();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();   // src: PC_PDB_2019 0x140d7f650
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
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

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

// src: reasoned name (distance between two points in the XY plane)
inline float GetXYDistance(const NiPoint3& a, const NiPoint3& b)
{
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    bool IsRefAtLocationTrigger(Actor* apActor, TESObjectREFR* apRef, bool& abTriggered);   // src: PC_PDB_2019 0x140728300

private:
    uint32_t GetRadius() const;   // src: PC_PDB_2019 0x1407289b0

    friend class TESPackage;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0)
class TESPackage : public TESForm
{
public:
    bool IsTargetAtSecondLocation(Actor* apActor, float afRadius);

    PackageLocation* GetPackageSecondLocation();                 // src: PC_PDB_2019 0x140717ee0
    TESWorldSpace* GetLocationWorld(Actor* apActor);             // src: PC_PDB_2019 0x14071a150
    // src: PC_PDB_2019 0x14071a3c0 (TESPackage::GetLocationCell, a name currently bound to another address)
    TESObjectCELL* FUN_14071a3c0(Actor* apActor);
    const NiPoint3 GetSecondLocationCoord(Actor* apActor);       // src: PC_PDB_2019 0x14071b0e0
    TESObjectREFR* GetSecondLocationReference(Actor* apActor);   // src: PC_PDB_2019 0x14071b380

    // src: reasoned name (radius of the second location, 0 without one)
    uint32_t GetSecondLocationRadius()
    {
        uint32_t uiRadius = 0;
        PackageLocation* pSecond = GetPackageSecondLocation();
        if (pSecond)
            uiRadius = pSecond->GetRadius();
        return uiRadius;
    }
};

// src: PC_PDB_2019 0x14071c510
bool TESPackage::IsTargetAtSecondLocation(Actor* apActor, float afRadius)
{
    if (!apActor)
        return false;
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor compiles to different code.
    BSScopedHandleRef<TESObjectREFR> sptargref(LookupRefByHandle(apActor->GetCurrentTarget()));
    if (!sptargref)
        return false;

    // Only an interior cell counts as the target's cell; outdoors its worldspace is compared instead.
    TESWorldSpace* pTargetWorld = sptargref->GetWorldSpace();
    TESObjectCELL* pTargetCell = sptargref->parentCell;
    if (pTargetCell && !pTargetCell->IsInterior())
        pTargetCell = 0;

    // The target must be in the location's interior cell or, outdoors, in the location's worldspace.
    // The world and the cell asked for here are those of the package's first location.
    TESWorldSpace* pLocWorld = GetLocationWorld(apActor);
    TESObjectCELL* pLocCell = FUN_14071a3c0(apActor);
    if (pLocCell && pLocCell->IsInterior()) {
        if (pLocCell != pTargetCell)
            return false;
    } else if (pTargetCell || pLocWorld != pTargetWorld) {
        return false;
    }

    // A trigger location answers by itself.
    PackageLocation* pSecondLoc = GetPackageSecondLocation();
    bool btriggered = false;
    if (pSecondLoc && pSecondLoc->IsRefAtLocationTrigger(apActor, sptargref, btriggered))
        return btriggered;

    // A negative radius stands for the location's own radius, then the XY bound size of its reference, then 100 units.
    if (afRadius < 0.0f) {
        int iRadius = GetSecondLocationRadius();
        if (!iRadius && pSecondLoc) {
            TESObjectREFR* pLocRef = GetSecondLocationReference(apActor);
            if (pLocRef)
                iRadius = (int)pLocRef->FUN_140408390();
        }
        afRadius = iRadius > 0 ? (float)iRadius : 100.0f;
    }

    // The XY distance is compared in whole units.
    // Q14: the answer goes through a local flag; returning the comparison itself compiles to different code.
    bool bResult = false;
    if (afRadius >= (float)(int)GetXYDistance(GetSecondLocationCoord(apActor), sptargref->location))
        bResult = true;
    return bResult;
}
}   // namespace f4m_14071c510
