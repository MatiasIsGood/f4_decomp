// src/f4staging/f4blk_140c40000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c4ec30
namespace f4m_140c4ec30 {
class MagicItem;
class MagicTarget;
class TESBoundObject;
class NiNode;

class BSIntrusiveRefCounted
{
public:
    volatile uint32_t uiRefCount;
};

class BSHandleRefObject
{
public:
    virtual void VFunc0();
    virtual void DeleteThis();

    volatile long m_uiRefCount;

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    uint32_t GetHandleIndex() const
    {
        return static_cast<uint32_t>(m_uiRefCount) >> 11;
    }
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    BSHandleRefObject kRefCount;
    uint64_t uiField30;
    uint64_t uiField38;
    uint64_t uiField40;
    uint64_t uiField48;
    uint64_t uiField50;
};

struct ActorValueOwner
{
    virtual ~ActorValueOwner();
};

class Actor : public TESObjectREFR, public ActorValueOwner
{
public:
    bool GetIsDualCasting() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->kRefCount.IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->kRefCount.DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->kRefCount.IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->kRefCount.DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t IndexBits, uint32_t GenerationBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiBits = arHandle.iBits;
        if (uiBits == 0)
        {
            arSmartPointer = 0;
            return arSmartPointer.m_pObject != 0;
        }
        uint32_t uiIndex = uiBits & 0x1FFFFF;
        uint32_t uiGen = uiBits & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        T* pObj = rEntry.pObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(rEntry.pObject) - 0x20) : 0;
        arSmartPointer = pObj;
        if ((rEntry.uiFlags & 0x4000000) == 0 ||
            (rEntry.uiFlags & 0x3E00000) != uiGen ||
            arSmartPointer->kRefCount.GetHandleIndex() != uiIndex)
        {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};

struct EffectSetting
{
    uint64_t uiField00;
    uint64_t uiField08;
    uint64_t uiField10;
    uint64_t uiField18;
    uint64_t uiField20;
    uint64_t uiField28;
    uint64_t uiField30;
    uint64_t uiField38;
    uint64_t uiField40;
    uint64_t uiField48;
    uint64_t uiField50;
    uint64_t uiField58;
    uint64_t uiField60;
    uint64_t uiField68;
    uint32_t uiFlags;

    bool IsRecover() const
    {
        return (static_cast<uint8_t>(uiFlags >> 1) & 1) != 0;
    }
};

struct EffectItem
{
    uint64_t uiField00;
    uint64_t uiField08;
    EffectSetting* pBaseEffect;
};

class MagicItem
{
public:
    float GetCost(Actor* apActor) const;
};

float FUN_140666120(ActorValueOwner* apOwner, float afCost);

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    BSIntrusiveRefCounted kRefCount;
    uint64_t uiHitController0;
    uint64_t uiHitController1;
    uint64_t uiHitController2;
    uint64_t uiHitController3;
    uint64_t uiPersistentSound;
    BSPointerHandle<Actor> hCaster;
    uint64_t uiSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    void* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;

    void Adjust(float afMagnitude, bool abFlag);
    void Restart();
};

// src: PC_PDB_2019 0x140c4ec30
void ActiveEffect::Restart()
{
    bool bWasDualCast = ((uiFlags >> 12) & 1) != 0;
    fElapsedSeconds = 0.0f;
    EffectSetting* pSetting = pEffect->pBaseEffect;
    if (!pSetting || pSetting->IsRecover())
        return;

    BSPointerHandle<Actor> hCasterCopy = hCaster;
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCasterCopy, spcaster);
    if (!spcaster)
        return;

    bool bIsDualCast = spcaster->GetIsDualCasting();
    if (bIsDualCast)
        uiFlags |= 0x1000;
    else
        uiFlags &= ~0x1000u;

    if (bIsDualCast != bWasDualCast)
    {
        float fMult = FUN_140666120(spcaster, pSpell->GetCost(spcaster));
        if (bWasDualCast)
            fMult = 1.0f / fMult;
        Adjust(fMult, false);
    }
}
}   // namespace f4m_140c4ec30
