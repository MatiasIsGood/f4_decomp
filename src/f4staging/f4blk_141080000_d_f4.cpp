// src/f4staging/f4blk_141080000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include "BSTArray.h"

// @f4 0x14108d150
namespace f4m_14108d150 {
class Actor : public TESObjectREFR {};
class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    operator bool() const { return iBits != 0; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The handle that refers to no object.
extern BSPointerHandle<Actor> DAT_1438cce04;
// The current AI time.
extern float DAT_145ac7a08;

class AITimeStamp {
public:
    float GetElapsed() const { return DAT_145ac7a08 - fTime; }

    float fTime;
};

// A combat target: the cached pointer while it is set, otherwise the handle.
class CombatTargetRef {
public:
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// Resolves a combat target, holding a reference when it came from the handle.
class CombatTargetPtr {
public:
    CombatTargetPtr(const CombatTargetRef& arRef) {
        if (arRef.hActor) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.hActor, spActor);
            pActor = spActor;
        } else {
            pActor = arRef.pActor;
        }
    }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatController {
public:
    CombatTargetRef GetTarget() const { return CombatTargetRef(pCachedTarget, hTarget); }

    uint8_t pad00[0x6C];
    BSPointerHandle<Actor> hTarget;
    uint8_t pad70[0x110];
    Actor* pCachedTarget;
};

class CombatState {
public:
    bool GetTargetLastSeenLocation(NiPoint3& arLastSeenLocation) const;

    uint8_t UnreachableTargetArray[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    uint8_t pad27[0x9];
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
};

// src: PC_PDB_2019 0x14108d150
// Gives the target's position while it is in sight, otherwise where it was last seen; fails after a minute.
bool CombatState::GetTargetLastSeenLocation(NiPoint3& arLastSeenLocation) const {
    if (!(fTargetLastSeenTimeStamp.GetElapsed() >= 60.0f)) {
        CombatTargetPtr sptarget(pCombatController->GetTarget());
        const NiPoint3& rLocation =
            (sptarget.pActor && bTargetLOS) ? sptarget.pActor->data.Location : TargetLastSeenLocation;
        arLastSeenLocation = rLocation;
        return true;
    }
    return false;
}
}   // namespace f4m_14108d150

// @f4 0x14108d380
namespace f4m_14108d380 {
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xa0];
    NiPoint3 location;

    const NiPoint3& GetLocation() const { return location; }
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
    operator bool() const { return m_pair.pObject != 0; }
};

extern const NiPoint3 DAT_145c08da0;

class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        Location.x = DAT_145c08da0.x;
        Location.y = DAT_145c08da0.y;
        Location.z = DAT_145c08da0.z;
        pSpace = 0;
    }

    NiPoint3 Location;
    void* pSpace;
};

class CombatGroup
{
public:
    bool GetTargetLastDetectedLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    unsigned char pad48[0x24];
    ActorHandle hTarget;
    unsigned char pad70[0x110];
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;

    bool GetTargetLastDetectedLocation(NiPoint3& arLastDetectedLocation) const;
};

// src: PC_PDB_2019 0x14108d380
bool CombatState::GetTargetLastDetectedLocation(NiPoint3& arLastDetectedLocation) const
{
    bool bResult = true;
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget)
    {
        BGSWorldLocation lastDetectedWorldLoc;
        if (bTargetDetected)
        {
            arLastDetectedLocation = sptarget->GetLocation();
        }
        else if (pCombatController->GetCombatGroup()->GetTargetLastDetectedLocation(sptarget.get(), lastDetectedWorldLoc, FLT_MAX))
        {
            arLastDetectedLocation = lastDetectedWorldLoc.Location;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_14108d380

// @f4 0x14108d4e0
namespace f4m_14108d4e0 {
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xa0];
    NiPoint3 location;

    const NiPoint3& GetLocation() const { return location; }
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
    operator bool() const { return m_pair.pObject != 0; }
};

extern const NiPoint3 DAT_145c08da0;

class BGSWorldLocation
{
public:
    BGSWorldLocation()
    {
        Location.x = DAT_145c08da0.x;
        Location.y = DAT_145c08da0.y;
        Location.z = DAT_145c08da0.z;
        pSpace = 0;
    }

    NiPoint3 Location;
    void* pSpace;
};

class CombatGroup
{
public:
    bool GetTargetLastKnownLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    unsigned char pad48[0x24];
    ActorHandle hTarget;
    unsigned char pad70[0x110];
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;

    bool GetTargetLastKnownLocation(NiPoint3& arLastKnownLocation) const;
};

// src: PC_PDB_2019 0x14108d4e0
bool CombatState::GetTargetLastKnownLocation(NiPoint3& arLastKnownLocation) const
{
    bool bResult = true;
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget)
    {
        BGSWorldLocation lastKnownWorldLoc;
        if (bTargetKnown)
        {
            arLastKnownLocation = sptarget->GetLocation();
        }
        else if (pCombatController->GetCombatGroup()->GetTargetLastKnownLocation(sptarget.get(), lastKnownWorldLoc, FLT_MAX))
        {
            arLastKnownLocation = lastKnownWorldLoc.Location;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_14108d4e0

// @f4 0x14108d640
namespace f4m_14108d640 {
class Actor;
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    // Handles are copied by value; the copy is a plain bit copy.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// The handle that names no object.
extern const BSPointerHandle<Actor> DAT_1438cce04;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: RTTI (TESForm)
class TESForm : public BaseFormComponent {
public:
    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
};

// Stand-in for a placed reference.  src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 data_location;  // +0xd0
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// src: PC_PDB_2019 NiPointer<Actor>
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

    T* m_pObject;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || ((unsigned int)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A cached object, or a handle to look it up by when nothing is cached.
template <class T>
struct CombatHandlePtrProxy {
    CombatHandlePtrProxy(T* apObject, const BSPointerHandle<T>& ahObject)
        : pObject(apObject)
        , hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

// Holds the object of a proxy for the length of a scope.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class AITimeStamp {
public:
    float fTimeStamp;
};

extern const float DAT_142c4b1f4;

// Stand-in: what a group knows about one of its targets.
class CombatTarget {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    NiPoint3 LastSeenLocation;      // +0x18
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    NiPoint3 LastDetectedLocation;  // +0x78
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    AITimeStamp fLastSeenTimeStamp;      // +0xb0
    AITimeStamp fLastDetectedTimeStamp;  // +0xb4

    AITimeStamp GetLastSeenTimeStamp() const { return fLastSeenTimeStamp; }
    AITimeStamp GetLastDetectedTimeStamp() const { return fLastDetectedTimeStamp; }
    bool IsSuspected() const
    {
        return GetLastSeenTimeStamp().fTimeStamp > DAT_142c4b1f4 || GetLastDetectedTimeStamp().fTimeStamp > DAT_142c4b1f4;
    }
    const NiPoint3& GetLastKnownLocation() const
    {
        return GetLastSeenTimeStamp().fTimeStamp > GetLastDetectedTimeStamp().fTimeStamp ? LastSeenLocation : LastDetectedLocation;
    }
};

class CombatGroup {
public:
    // src: PC_PDB_2019 0x14102b690
    CombatTarget* GetCombatTargetForActor(Actor* apActor);
};

// Stand-in for CombatController.
class CombatController {
public:
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, GetTargetHandle()); }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    CombatGroup* pCombatGroup;    // +0x40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    BSPointerHandle<Actor> hTarget;  // +0x6c
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    Actor* pCachedTarget;         // +0x180
};

class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLastSuspectedLocation) const;

    char UnreachableTargetArray[0x18];
    CombatController* pCombatController;  // +0x18
    bool bTargetDetected;  // +0x20
    bool bTargetLost;  // +0x21
    bool bTargetKnown;  // +0x22
};

// src: PC_PDB_2019 0x14108d640
bool CombatState::GetTargetLastSuspectedLocation(NiPoint3& arLastSuspectedLocation) const
{
    bool bFound = false;
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget) {
        if (bTargetKnown) {
            arLastSuspectedLocation = sptarget->data_location;
            bFound = true;
        } else {
            CombatTarget* pTarget = pCombatController->GetCombatGroup()->GetCombatTargetForActor(sptarget);
            if (pTarget && pTarget->IsSuspected()) {
                arLastSuspectedLocation = pTarget->GetLastSeenTimeStamp().fTimeStamp > pTarget->GetLastDetectedTimeStamp().fTimeStamp ? pTarget->LastSeenLocation : pTarget->LastDetectedLocation;
                bFound = true;
            }
        }
    }
    return bFound;
}
}   // namespace f4m_14108d640

// @f4 0x14108d7a0
namespace f4m_14108d7a0 {
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0xa0];
    NiPoint3 location;
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
    operator bool() const { return m_pair.pObject != 0; }
};

struct AITimeStamp
{
    float fTime;

    bool IsValid() const { return fTime > -FLT_MAX; }
    bool operator>(AITimeStamp aRhs) const { return fTime > aRhs.fTime; }
};

class CombatTarget
{
public:
    unsigned char pad00[0x18];
    NiPoint3 lastDetectedLocation;
    unsigned char pad24[0x54];
    NiPoint3 lastKnownLocation;
    unsigned char pad84[0x2c];
    AITimeStamp lastDetectedTimeStamp;
    AITimeStamp lastKnownTimeStamp;

    AITimeStamp GetLastDetectedTimeStamp() const { return lastDetectedTimeStamp; }
    AITimeStamp GetLastKnownTimeStamp() const { return lastKnownTimeStamp; }
};

class CombatGroup
{
public:
    CombatTarget* GetCombatTargetForActor(Actor* apActor);
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    unsigned char pad48[0x24];
    ActorHandle hTarget;
    unsigned char pad70[0x110];
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetTargetHandle() const { return hTarget; }
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

extern const NiPoint3 DAT_145c08da0;

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;

    const NiPoint3& GetTargetLocation() const;
};

// src: PC_PDB_2019 0x14108d7a0
const NiPoint3& CombatState::GetTargetLocation() const
{
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (sptarget)
    {
        if (!bTargetKnown)
        {
            CombatTarget* pTarget = pCombatController->GetCombatGroup()->GetCombatTargetForActor(sptarget.get());
            if (pTarget)
            {
                if (pTarget->GetLastDetectedTimeStamp().IsValid() || pTarget->GetLastKnownTimeStamp().IsValid())
                {
                    if (pTarget->GetLastDetectedTimeStamp() > pTarget->GetLastKnownTimeStamp())
                        return pTarget->lastDetectedLocation;
                    return pTarget->lastKnownLocation;
                }
            }
        }
        return sptarget->location;
    }
    return DAT_145c08da0;
}
}   // namespace f4m_14108d7a0

// @f4 0x14108da20
namespace f4m_14108da20 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatObject: a reference-counted combat object; its type in vtable slot 2, name assumed)
class CombatObject : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const = 0;   // slot 2 (+0x10)
};

// src: PC_PDB_2019 (CombatThreat, 112 bytes)
class CombatThreat : public CombatObject
{
};

// src: PC_PDB_2019 (CombatState, 192 bytes: AnticipatedThreatArray at 0x80)
class CombatState
{
public:
    CombatThreat* GetAnticipatedThreat(unsigned int auiThreatType) const;

    char cData[0x80];
    BSTArray<NiPointer<CombatThreat> > AnticipatedThreatArray;
};

// src: reasoned name (the array's inline search: the index of the first item the functor accepts, or -1)
template <class T, class F>
inline unsigned int Find(const BSTArray<T>& arArray, const F& arFunctor)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i]))
            uiIndex = i;
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x14108da20
CombatThreat* CombatState::GetAnticipatedThreat(unsigned int auiThreatType) const
{
    CombatThreat* pThreat = 0;
    if (AnticipatedThreatArray.size)
    {
        // The first threat of the type, or the first threat of all for any type.
        const unsigned int uiIndex = auiThreatType < 0xffffffff
            ? Find(AnticipatedThreatArray, [auiThreatType](const NiPointer<CombatThreat>& arspThreat) {
                  return arspThreat->GetObjectType() == auiThreatType;
              })
            : 0;
        pThreat = uiIndex < 0xffffffff ? AnticipatedThreatArray[uiIndex] : NiPointer<CombatThreat>();
    }
    return pThreat;
}
}   // namespace f4m_14108da20
