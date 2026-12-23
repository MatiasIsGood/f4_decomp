// src/f4staging/f4blk_140d20000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140d20330
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d20330 {
#define BSTARRAY_SPECIAL_MEMBERS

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
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
    char pad[0x58];
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
struct BeamProjectileImpactEvent;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual ~TESObjectREFR();
    char pad60[0x110 - 0x60];
};

class Projectile : public TESObjectREFR
{
public:
    char pad110[0x278 - 0x110];
    BSTEventSource<BeamProjectileImpactEvent> BeamImpactEventSource;
};

class Explosion : public TESObjectREFR
{
public:
    virtual ~Explosion();
    char pad110[0x600 - 0x110];
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
    T* pPtr;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class Actor;
class BGSProjectile;
class MagicItem;
namespace MagicSystem { enum CastingSource { kLeftHand }; }

class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent>
{
public:
    virtual ~ChainExplosion();

    NiPoint3 NextProjectileOrigin;
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> hPastTargetsA;
    BSPointerHandle<Actor> hCurrentTarget;
    BSPointerHandle<Projectile> hProjectile;
    BGSProjectile* pOriginalProjectileBase;
    MagicItem* pSpell;
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;
    MagicSystem::CastingSource eCastingSource;
    float fTimer;
    float fEffectiveness;
    float fProjectilePower;
    bool bWaiting;
};

ChainExplosion::~ChainExplosion()
{
    NiPointer<Projectile> spprojectile;
    BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(hProjectile, spprojectile);
    if (spprojectile)
        spprojectile->BeamImpactEventSource.UnregisterSink(this);
}
}   // namespace f4m_140d20330
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
