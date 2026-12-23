// src/f4staging/f4blk_140fa0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140fae220
#pragma push_macro("VSLOT")
namespace f4m_140fae220 {
#define VSLOT(n) virtual void VirtualSlot##n();

class NiAVObject;

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

// stand-in for hknpCollisionResult (0x60 bytes)
struct hknpCollisionResult
{
    uint8_t m_pad00[0x40];
    hknpBodyId m_hitBodyId;               // 40
    uint8_t m_pad44[0x4c - 0x44];
    uint32_t m_hitCollisionFilterInfo;    // 4C
    uint8_t m_pad50[0x60 - 0x50];
};

class hknpCollisionQueryCollector
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual bool hasHit() const;                          // +0x20
    virtual int getNumHits() const;                       // +0x28
    virtual const hknpCollisionResult* getHits() const;   // +0x30
};

class hknpClosestUniqueBodyIdHitCollector : public hknpCollisionQueryCollector
{
public:
    uint8_t m_pad08[0x420 - 0x8];
};

class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsBodyStaticOrKeyframed() const;

    NiAVObject* GetSceneObject() const { return m_pSceneObject; }

    uint8_t pad00[0x10];
    NiAVObject* m_pSceneObject;   // 10
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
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

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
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

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator!=(BSPointerHandle arRhs) const { return kHandle.iHandle != arRhs.kHandle.iHandle; }

    Handle kHandle;
};

class TESBoundObject : public TESForm
{
};

// stand-in for BGSExplosion
class BGSExplosion : public TESBoundObject
{
public:
    uint8_t pad020[0x134 - 0x20];
    unsigned int uiFlags;   // 134 (BGSExplosionData)
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;          // B8
    uint8_t pad0c0[0xe0 - 0xc0];
    TESBoundObject* pObjectReference;    // E0
    uint8_t pad0e8[0x110 - 0xe8];
};

enum ACTOR_CRITICAL_STAGE
{
    CS_NONE = 0,
    CS_GOO_START = 1
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad110[0x378 - 0x110];
    ACTOR_CRITICAL_STAGE eCriticalStage;   // 378
};

class Explosion : public TESObjectREFR
{
public:
    void ApplyForces();

protected:
    void PushBody(bhkNPCollisionObject* apCollisionObject);

public:
    hknpClosestUniqueBodyIdHitCollector Collector;          // 110
    uint8_t pad530[0x594 - 0x530];
    BSPointerHandle<TESObjectREFR> hExplodedRef;            // 594
    uint8_t pad598[0x5f8 - 0x598];
    unsigned int uiFlags;                                   // 5F8
};

// src: PC_PDB_2019 0x140fae220
void Explosion::ApplyForces()
{
    bool bPushSourceRefOnly = (static_cast<BGSExplosion*>(pObjectReference)->uiFlags >> 5) & 1;
    hknpBSWorld* pWorld = pParentCell->GetHavokWorld()->pWorld;
    if (Collector.hasHit())
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        for (int i = 0; i < Collector.getNumHits(); ++i)
        {
            const hknpCollisionResult& kHit = Collector.getHits()[i];
            hknpBodyId kBodyId = kHit.m_hitBodyId;
            bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::Getbhk(pWorld, kBodyId);
            unsigned int uiLayer = kHit.m_hitCollisionFilterInfo & 0x7f;
            if (bPushSourceRefOnly || uiLayer == 0x20)
            {
                NiPointer<TESObjectREFR> spRef(TESObjectREFR::FindReferenceFor3D(pCollisionObject ? pCollisionObject->GetSceneObject() : 0));
                if (bPushSourceRefOnly && (!spRef || spRef->GetHandle() != hExplodedRef))
                    continue;
                if (spRef)
                {
                    TESForm* pActorForm = spRef->cFormType == 0x41 ? spRef.m_pObject : 0;
                    Actor* pActor = pActorForm ? static_cast<Actor*>(spRef.m_pObject) : 0;
                    if (pActor && pActor->eCriticalStage == CS_GOO_START)
                        continue;
                }
            }
            if (pCollisionObject && (!pCollisionObject->IsBodyStaticOrKeyframed() || uiLayer == 0x14) && uiLayer != 0x1e)
                PushBody(pCollisionObject);
        }
    }
    uiFlags |= 8;
}
}   // namespace f4m_140fae220
#pragma pop_macro("VSLOT")
