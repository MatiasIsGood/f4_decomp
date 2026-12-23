// src/f4staging/f4blk_141080000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"

// @f4 0x14108e230
namespace f4m_14108e230 {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class ActorValue
{
public:
    unsigned char pad00[0x10];
    ActorValueInfo* pAggression;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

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
    unsigned char pad30[0x28];
    ActorValueOwner avOwner;
};

bool FUN_140daf800(Actor* apActor);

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
};

class CombatGroup
{
public:
    unsigned char pad00[0x88];
    float fTargetStrength;
    unsigned char pad8c[0x8];
    float fGroupStrength;

    void UpdateCombatStrength();

    float GetTargetStrength()
    {
        UpdateCombatStrength();
        return fTargetStrength;
    }

    float GetGroupStrength()
    {
        UpdateCombatStrength();
        return fGroupStrength;
    }
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    unsigned char pad48[0x20];
    ActorHandle hAttacker;
    unsigned char pad6c[0x10c];
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

extern float DAT_145ac7a08;

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    unsigned char pad20[0x3c];
    float fLastAttackedTimeStamp;
    unsigned char pad60[0xd];
    bool bFleeing;
    unsigned char pad6e[0x2];
    float fThreatRatio;

    void UpdateThreatRatio();
};

// src: PC_PDB_2019 0x14108e230
void CombatState::UpdateThreatRatio()
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    if (bFleeing && FUN_140daf800(spattacker.get()))
        return;

    fThreatRatio = 100.0f;

    if (!(DAT_145ac7a08 - fLastAttackedTimeStamp >= 120.0f))
    {
        ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
        if (spattacker->avOwner.GetActorValue(*av.pAggression) != 3.0f)
        {
            CombatGroup* pGroup = pCombatController->GetCombatGroup();
            float fTargetStrength = pGroup->GetTargetStrength();
            float fGroupStrength = pGroup->GetGroupStrength();
            if (fTargetStrength >= 0.0f && fGroupStrength > 0.0f)
                fThreatRatio = fTargetStrength / fGroupStrength;
        }
    }
}
}   // namespace f4m_14108e230

// @f4 0x14108e4d0
namespace f4m_14108e4d0 {
class TESForm
{
public:
    virtual ~TESForm();
    unsigned char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned char pad30[0x90];
    OBJ_REFR data;   // +0xc0
};

class Actor : public TESObjectREFR
{
public:
    float CalculateViewDelta(const NiPoint3& arPoint) const;
};

// CombatUtilities::CalculateAttackRange (not bound in the symbol map)
float FUN_1410b82a0(const Actor* apAttacker, const Actor* apTarget);

class CombatUtilities
{
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
    static float CalculateDistanceSquared(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);

    class CheckDistanceProxy
    {
    public:
        CheckDistanceProxy(float afDistanceSquared, float afExtents) : fDistanceSquared(afDistanceSquared), fExtents(afExtents) {}

        bool operator<(float afRange) const
        {
            float fMaxDistance = afRange + fExtents;
            return fDistanceSquared < fMaxDistance * fMaxDistance;
        }

        float fDistanceSquared;
        float fExtents;
    };
};

float MapRangeClamped(float afValue, float afMinIn, float afMaxIn, float afMinOut, float afMaxOut);

class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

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
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arspObject.m_pObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }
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

// Keeps the object of a CombatHandlePtrProxy alive while it is used (the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatBlackboard
{
public:
    unsigned char pad00[0x48];
    unsigned int uiFlags;
};

class CombatInventory
{
public:
    unsigned char pad00[0x1bc];
    float f1bc;
    unsigned char pad1c0[0x10];
    float f1d0;
    float f1d4;
};

class CombatController
{
public:
    unsigned char pad00[0x50];
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    unsigned char pad60[0x8];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char pad70[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

extern unsigned int DAT_145ad94f8;
extern float DAT_145ac7a08;
extern SettingT<GameSettingCollection> fCombatHideAttackedTimeThreshold;
extern SettingT<GameSettingCollection> fCombatRangedDistance;
extern const float DAT_145ad8570;   // DEG_45
extern SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMin;
extern SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMax;

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    unsigned char pad20[0x3c];
    float fLastAttackedTimeStamp;

    bool CheckShouldHide() const;
};

// src: PC_PDB_2019 0x14108e4d0
bool CombatState::CheckShouldHide() const
{
    bool bShouldHide = false;
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());

    if ((pCombatController->pCombatBlackboard->uiFlags & DAT_145ad94f8) > 0)
    {
        bShouldHide = true;
    }
    else
    {
        CombatInventory* pInv = pCombatController->pCombatInventory;
        if (pInv->f1d0 + pInv->f1bc <= pInv->f1d4 + 0.0001f)
        {
            if (DAT_145ac7a08 - fLastAttackedTimeStamp < fCombatHideAttackedTimeThreshold.uValue.f)
            {
                bShouldHide = true;
            }
            else
            {
                float fMinRange = fCombatRangedDistance.uValue.f;
                if (FUN_1410b82a0(sptarget.get(), spattacker.get()) > fMinRange)
                {
                    float fViewDelta = sptarget->CalculateViewDelta(spattacker->data.Location);
                    if (fViewDelta < DAT_145ad8570)
                    {
                        float fHideDist = MapRangeClamped(
                            fViewDelta, 0.0f, DAT_145ad8570, fCombatHideCheckViewConeDistanceMax.uValue.f, fCombatHideCheckViewConeDistanceMin.uValue.f);
                        if (CombatUtilities::CheckDistanceProxy(
                                CombatUtilities::CalculateDistanceSquared(sptarget.get(), spattacker.get()),
                                CombatUtilities::GetAttackerTargetExtents(sptarget.get(), spattacker.get())) < fHideDist)
                            bShouldHide = true;
                    }
                }
            }
        }
    }

    return bShouldHide;
}
}   // namespace f4m_14108e4d0
