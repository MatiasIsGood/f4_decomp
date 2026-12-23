// src/f4staging/f4blk_141050000_9_f5_mbsscraparray-bstarrayheap-bstarray-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x141059240
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141059240 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    explicit NiPoint3A(DirectX::FXMVECTOR aValue) { _mm_store_ps(&x, aValue); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

struct OBJ_REFR
{
    NiPoint3A Angle;     // +00 name guessed
    NiPoint3A Location;  // +10 name guessed
};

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
    unsigned short GetLevel() const;
    float GetHeight() const;
};

namespace MagicUtilities
{
    bool CanBeReanimated(Actor& arActor);
}

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

// The engine's array: an allocator holding the buffer, then the item count.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* QData() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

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
                || (static_cast<unsigned int>(arspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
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
                || (static_cast<unsigned int>(arspObject.m_pObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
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

// Keeps the object of a handle alive while it is used (the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject.m_pObject;
    }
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

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatController
{
public:
    unsigned char pad00[0x68];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char pad70[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

class BGSExplosion
{
public:
    unsigned char pad00[0x130];
    float fVerticalOffsetMult;   // +0x130 name is a guess
};

class EffectSetting
{
public:
    unsigned char pad00[0xe8];
    BGSExplosion* pExplosion;    // +0xe8 name is a guess
    unsigned int uiPadF0;
    unsigned int eDelivery;      // +0xf4 name is a guess
};

class EffectItem
{
public:
    int GetArea() const;

    unsigned char pad00[0x10];
    EffectSetting* pEffectSetting;   // +0x10
};

class CombatInventoryItemMagic
{
public:
    unsigned char pad00[0x38];
    EffectItem* pEffect;   // +0x38 name is a guess
};

class ProcessLists
{
public:
    unsigned char pad00[0x40];
    BSTArray<ActorHandle> HighActorHandleArray;   // +0x40
};

extern ProcessLists* DAT_1458cee98;
extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern SettingT<GameSettingCollection> fCombatMagicReanimateDistance;
extern SettingT<GameSettingCollection> fMagicUnitsPerFoot;

class CombatMagicCaster
{
protected:
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget, const CombatInventoryItemMagic* apMagicItem);
    static bool FindAreaEffectTargets(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem,
        const NiPoint3& arLocation, float afRadius, BSScrapArray<ActorHandle>& arTargetArray);
};

class CombatMagicCasterReanimate : public CombatMagicCaster
{
protected:
    static ActorHandle FindTarget(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141059240
ActorHandle CombatMagicCasterReanimate::FindTarget(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    ActorHandle htarget = DAT_1438cce04;
    unsigned int uiHighestLevel = 0;
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());

    unsigned int eDelivery = apMagicItem->pEffect->pEffectSetting->eDelivery;
    if (eDelivery == 3)
    {
        ProcessLists* pProcessLists = DAT_1458cee98;
        for (unsigned int i = 0; i < pProcessLists->HighActorHandleArray.size; ++i)
        {
            CombatHandlePtr<Actor> spactor(pProcessLists->HighActorHandleArray[i]);
            if (spactor.pObject && MagicUtilities::CanBeReanimated(*spactor.pObject))
            {
                unsigned int uiLevel = spactor.pObject->GetLevel();
                if (uiLevel > uiHighestLevel)
                {
                    float fMaxDistance = fCombatMagicReanimateDistance.uValue.f;
                    if (CombatUtilities::CalculateDistanceSquared(spattacker.pObject, spactor.pObject) < fMaxDistance * fMaxDistance
                        && CheckTargetValid(apCombatController, spactor.pObject, apMagicItem))
                    {
                        uiHighestLevel = uiLevel;
                        htarget = pProcessLists->HighActorHandleArray[i];
                    }
                }
            }
        }
    }
    else if (eDelivery == 0)
    {
        if (apMagicItem->pEffect->GetArea() > 0)
        {
            BSScrapArray<ActorHandle> targetArray;
            BGSExplosion* pExplosion = apMagicItem->pEffect->pEffectSetting->pExplosion;
            float fVerticalOffsetMult = pExplosion ? pExplosion->fVerticalOffsetMult : 0.0f;
            NiPoint3A offset(pExplosion ? NiPoint3(0.0f, 0.0f, spattacker.pObject->GetHeight() * fVerticalOffsetMult) : DAT_145c08da0);
            float fUnitsPerFoot = fMagicUnitsPerFoot.uValue.f;
            NiPoint3A sum(DirectX::XMVectorAdd(spattacker.pObject->data.Location, offset));
            NiPoint3 areaEffectLocation(sum.x, sum.y, sum.z);
            if (FindAreaEffectTargets(apCombatController, apMagicItem, areaEffectLocation,
                    static_cast<float>(apMagicItem->pEffect->GetArea()) * fUnitsPerFoot, targetArray))
                htarget = apCombatController->hAttacker;
        }
    }

    return htarget;
}
}   // namespace f4m_141059240
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
