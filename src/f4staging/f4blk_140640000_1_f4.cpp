// src/f4staging/f4blk_140640000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include "Setting.h"

// @f4 0x140641080
namespace f4m_140641080 {
class TESObjectREFR;
class bhkWorld;
class TargetEntry;
struct hknpBodyId { uint32_t value; };

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle; // guessed name
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR> RefHandle;

template <class T>
class bhkTTNode {
public:
    virtual ~bhkTTNode();
    uint32_t uiUnknown08; // meaning unknown
    bhkTTNode* next; // guessed name
};
class ZoneEntry : public bhkTTNode<RefHandle> {
public:
    virtual TargetEntry* AddTarget(RefHandle, hknpBodyId, uint32_t, bool&);
    virtual void UnknownVirtual10(bhkWorld*, bool&);
};
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();
    ZoneEntry* zones; // guessed name
};
class bhkTrapListener {
public:
    virtual void Update(float);
    bhkWorld* world; // guessed name
};
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener {
public:
    virtual void Update(float);
    bool bForceUpdateAll;
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocalFlag;
    union { void* pHeapBuffer; hknpBodyId localBody; };
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pEntry = rhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& rhs) const { return pEntry != rhs.pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(uint32_t, uint32_t);
    typedef BSTArrayIterator<T> iterator;
    iterator begin() {
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data));
    }
    iterator end() {
        return iterator(!size ? 0 : static_cast<T*>(this->data) + size);
    }
    iterator RemoveAt(iterator it) {
        uint32_t index = static_cast<uint32_t>(it.pEntry - static_cast<T*>(this->data));
        Remove(index, 1);
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }
};

class BSPrecisionTimer {
public:
    int64_t start; // guessed name
};
namespace ActiveTriggers {
struct TrapTriggerInfo {
    RefHandle trigger;
    RefHandle ref;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > bodies;
    BSPrecisionTimer timer;
};
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> DAT_1459db860;
extern BSSpinLock DAT_1459db878;

// src: PC_PDB_2019 0x140641080
void TESTrapListener::Update(float)
{
    bool bshouldDelete = false;
    for (ZoneEntry* zone = zones; zone; ) {
        ZoneEntry* next = static_cast<ZoneEntry*>(zone->next);
        zone->UnknownVirtual10(world, bshouldDelete);
        zone = next;
    }
    bForceUpdateAll = false;

    BSAutoLock<BSSpinLock> lock(DAT_1459db878);
    auto it = DAT_1459db860.begin();
    while (it != DAT_1459db860.end()) {
        if (it->bodies.size == 0) {
            it = DAT_1459db860.RemoveAt(it);
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_140641080

// @f4 0x140641380
namespace f4m_140641380 {
class HandleManager;
class hknpBSWorld;
class hkVector4f;
class ZoneEntry;

// src: PC_PDB_2019 0x140411410 (handle type of TESObjectREFR::GetHandle)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 0x140411410 (user copy constructor: passed by value through a copy in memory)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; reference count at 08, released through DeleteThis)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESForm) and modding-community layout
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class Actor;

// src: RTTI (TESObjectREFR : TESForm, BSHandleRefObject)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    inline Actor* AsActor();

    BSPointerHandle<TESObjectREFR> GetHandle();   // src: PC_PDB_2019 0x140411410
};

// src: RTTI (Actor : TESObjectREFR)
class Actor : public TESObjectREFR
{
};

// src: modding-community layout (form type 0x41 is an actor reference)
// The reference as an actor when it is one, else null.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

// src: PC_PDB_2019 0x140437ae0 (NiPointer<TESObjectREFR> parameters of SendTrapHit)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: modding-community layout (scoped owner of a reference looked up by handle; releases it at scope end)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& arHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
};

// src: PC_PDB_2019 0x14063baf0 (hknpBodyId is a struct)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;                  // 00
};

// src: PC_PDB_2019 0x140641380 (pdb layout; the two hkVector4f members are written as SSE values)
struct hknpCollisionResult
{
    // src: reasoned layout (Havok hknpCollisionResult::BodyInfo, 0x18 bytes)
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                    // 00
        uint32_t m_shapeKey;                    // 04
        uint16_t m_shapeMaterialId;             // 08
        uint32_t m_shapeCollisionFilterInfo;    // 0c
        uint64_t m_shapeUserData;               // 10
    };

    __m128 m_position;                          // 00
    __m128 m_normal;                            // 10
    float m_fraction;                           // 20
    BodyInfo m_queryBodyInfo;                   // 28
    BodyInfo m_hitBodyInfo;                     // 40
    uint32_t m_queryType;                       // 58
    uint32_t m_hitResult;                       // 5c
};

// src: reasoned layout (bhkWorld: its Havok world at 60)
class bhkWorld
{
public:
    virtual ~bhkWorld();

    uint32_t m_uiRefCount;                      // 08
    uint64_t unk10, unk18, unk20, unk28;        // 10
    uint64_t unk30, unk38, unk40, unk48;        // 30
    uint64_t unk50, unk58;                      // 50
    hknpBSWorld* m_pWorld;                      // 60
};

// src: PC_PDB_2019 0x140641380 (TESTrapListener base at 10; the world it listens to at 08)
class bhkTrapListener
{
protected:
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& arCollision);

public:
    bhkWorld* m_pWorld;                         // 08
};

// src: PC_PDB_2019 0x14062ffa0 (TESTrapListener base at 00; one pointer at 08, cleared by the constructor)
class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();

    // src: PC_PDB_2019 0x14062ffa0
    ZoneEntry* RemoveTargetFromZone(hknpBodyId aZoneBodyId, BSPointerHandle<TESObjectREFR> ahTarget);

    void* m_pZones;                             // 08
};

// src: PC_PDB_2019 0x140641380 (pdb layout: BGSZoneTargetListener at 00, bhkTrapListener at 10)
class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
protected:
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& arCollision);

public:
    bool bForceUpdateAll;                       // 20
};

// src: reasoned names (the trap hit events of the scripts: OnTrapHitStart, OnTrapHitStop)
struct TESTrapHitEvent
{
    enum TrapHitEventType { TRAP_HIT_START = 0, TRAP_HIT_STOP = 1 };
};

// src: PC_PDB_2019 0x140437ae0 (Havok motion properties preset; 0xffff is the invalid id)
struct hknpMotionPropertiesId
{
    enum Preset { INVALID = 0xffff };
};

namespace TESHavokUtilities {
    // src: PC_PDB_2019 0x14063baf0
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace TESObjectREFR_Events {
    // src: PC_PDB_2019 0x140437ae0
    void SendTrapHit(TESTrapHitEvent::TrapHitEventType aeType, const NiPointer<TESObjectREFR>& arTrap,
        const NiPointer<TESObjectREFR>& arTarget, const hkVector4f& arVelocity, const hkVector4f& arPosition,
        unsigned int auiMaterial, bool abInitialHit, hknpMotionPropertiesId::Preset aeMotionType);
}

// src: PC_PDB_2019 0x140641380
bool TESTrapListener::contactPointRemovedCallback(const hknpCollisionResult& arCollision)
{
    // Q14: the result is declared first, before the world and the two references; declared after the two
    // references the actor test reads the call result register instead of the saved target, and set straight
    // from the removal (no false preset) the function keeps one saved register less.
    bool bRemoved = false;

    // The trap owns the hit body; the target is the body that touched it.
    const hknpBSWorld& rWorld = *m_pWorld->m_pWorld;
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(rWorld, arCollision.m_hitBodyInfo.m_bodyId);
    TESObjectREFR* pTarget = TESHavokUtilities::FindBodyIdRef(rWorld, arCollision.m_queryBodyInfo.m_bodyId);
    if (pTrap && pTarget && pTarget->AsActor()) {
        // The actor is no longer in the trap's zone.
        bRemoved = RemoveTargetFromZone(arCollision.m_hitBodyInfo.m_bodyId, pTarget->GetHandle()) != 0;
        if (bRemoved) {
            // Q14: hkVector4f is only declared in this unit, so the two vectors, which the stop event does not
            // use, are SSE values of the same size and alignment handed over as hkVector4f references; two
            // hkVector4f locals give the same code.
            __m128 kVelocity;
            __m128 kPosition;

            // Tell the scripts that the trap stopped hitting the actor.
            BSScopedHandleRef<TESObjectREFR> sptarget(pTarget->GetHandle());
            BSScopedHandleRef<TESObjectREFR> sptrap(pTrap->GetHandle());
            TESObjectREFR_Events::SendTrapHit(TESTrapHitEvent::TRAP_HIT_STOP, sptrap, sptarget,
                reinterpret_cast<const hkVector4f&>(kVelocity), reinterpret_cast<const hkVector4f&>(kPosition), 0,
                false, hknpMotionPropertiesId::INVALID);
        }
    }
    return bRemoved;
}
}   // namespace f4m_140641380

// @f4 0x140641870
#pragma push_macro("VSLOT")
#pragma push_macro("VSLOT10")
namespace f4m_140641870 {
void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((uint32_t)_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
};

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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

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
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

class BGSKeyword;
class TBO_InstanceData;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BSTEventSinkA_ { public: virtual void ProcessEventA_(); };
class BSTEventSinkB_ { public: virtual void ProcessEventB_(); };
class BSTEventSinkC_ { public: virtual void ProcessEventC_(); };
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
};

class TESBoundObject : public TESForm
{
public:
};

class NiAVObject;

class TESActorBaseData
{
public:
    uint8_t unk000[0x1ac];
    int32_t iLevel;
};

#define VSLOT(n) virtual void VSlot##n();
#define VSLOT10(a) VSLOT(a##0) VSLOT(a##1) VSLOT(a##2) VSLOT(a##3) VSLOT(a##4) VSLOT(a##5) VSLOT(a##6) VSLOT(a##7) VSLOT(a##8) VSLOT(a##9)

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkA_, public BSTEventSinkB_, public BSTEventSinkC_, public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    VSLOT10(0) VSLOT10(1) VSLOT10(2) VSLOT10(3) VSLOT10(4) VSLOT10(5) VSLOT10(6)
    VSLOT10(7) VSLOT10(8) VSLOT10(9) VSLOT10(10) VSLOT10(11) VSLOT10(12) VSLOT10(13)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143)
    virtual TESActorBaseData* GetActorBaseData() const;
    VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT10(15) VSLOT10(16) VSLOT10(17)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190)
    virtual bool IsDead(bool abNotEssential) const;

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    TESBoundObject* GetObjectReference() const { return pObjectReference; }
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t unk058[0x88];
    TESBoundObject* pObjectReference;
};

class Actor : public TESObjectREFR
{
public:
    bool IsKnockedOut() const;
    void HandleMustStopTrigger();
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& arRef, TESObjectREFR& arActivator);
};

struct hknpBodyId
{
public:
    uint32_t serialAndIndex;
};

class hknpBody
{
public:
    uint8_t unk00[0x44];
    uint32_t m_collisionFilterInfo;
    uint8_t unk48[0x18];
    hknpBodyId m_id;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);

    uint8_t unk00[0x10];
    NiAVObject* pSceneObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    const void* QBuffer() const { return bLocal ? (const void*)aBuffer : pHeap; }

    uint32_t uiAllocSize : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeap;
        char aBuffer[8];
    };
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    uint32_t Add(const T& arItem);
    T& operator[](uint32_t auiIndex) { return ((T*)Allocator::data)[auiIndex]; }
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BSPrecisionTimer
{
public:
    static int64_t GetTimer();
};

class BSPrecisionTimeStamp
{
public:
    BSPrecisionTimeStamp() : iTime(BSPrecisionTimer::GetTimer()) {}
    void Reset() { iTime = BSPrecisionTimer::GetTimer(); }
    float ElapsedTime() const;

    int64_t iTime;
};

namespace ActiveTriggers
{
    struct TrapTriggerInfo
    {
        TrapTriggerInfo(BSPointerHandle<TESObjectREFR> ahTrap, BSPointerHandle<TESObjectREFR> ahTriggered) : hTrap(ahTrap), hTriggered(ahTriggered)
        {
            Timer.Reset();
        }

        BSPointerHandle<TESObjectREFR> hTrap;
        BSPointerHandle<TESObjectREFR> hTriggered;
        BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > Bodies;
        BSPrecisionTimeStamp Timer;
    };

    __declspec(noalias) bool CompareTrapTriggerInfo(const TrapTriggerInfo& arA, const TrapTriggerInfo& arB);
    void BodyInTrigger(const hknpBody& arHitBody, NiPointer<TESObjectREFR>& arspTriggerRef);
}

template <>
class BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Add(const ActiveTriggers::TrapTriggerInfo& arItem);
    ActiveTriggers::TrapTriggerInfo& operator[](uint32_t auiIndex) { return ((ActiveTriggers::TrapTriggerInfo*)data)[auiIndex]; }
};

class BGSDefaultObjectManager
{
public:
    uint8_t unk000[0x690];
    BGSKeyword* pMustStopKeyword;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDestructibleObjectForm
{
public:
    struct Data
    {
        uint32_t uiHealth;
        uint8_t cNumStages;
        uint8_t cFlags;
    };

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);

    void* pVTable;
    Data* pData;
};

class TaskQueueInterface
{
public:
    void QueueScriptFunctionCall(uint32_t auiFunction, TESObjectREFR* apRef, ...);
};

namespace TESObjectREFR_Events
{
    void SendTrigger(const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTriggered);
    void SendTriggerEnter(const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTriggered);
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> DAT_1459db860;
extern BSSpinLock DAT_1459db878;
extern Actor* DAT_1459d6fd0;
extern TaskQueueInterface* DAT_145ac64f0;
extern SettingT<INISettingCollection> fTriggerEventDelayMS;

// src: PC_PDB_2019 0x140641870
void ActiveTriggers::BodyInTrigger(const hknpBody& arHitBody, NiPointer<TESObjectREFR>& arspTriggerRef)
{
    bhkNPCollisionObject* pcollision = bhkNPCollisionObject::Getbhk(arHitBody);
    if (!pcollision)
        return;
    TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pcollision->pSceneObject);
    if (!pref)
        return;
    if (arspTriggerRef->pObjectReference->formType == 0x1b && !TESObjectACTI::GetCanInteract(*pref, *arspTriggerRef))
        return;

    Actor* pactor = pref->formType == 0x41 ? static_cast<Actor*>(pref) : 0;
    bool bcheckDead = pactor && (arHitBody.m_collisionFilterInfo & 0x7f) != 0x1e;
    bool bdead = pref->IsDead(false) || (pactor && pactor->IsKnockedOut());
    if (bcheckDead && !bdead)
        return;

    BSAutoLock<BSSpinLock> locker(DAT_1459db878);
    BSPointerHandle<TESObjectREFR> htriggeredRef = pref->GetHandle();
    TrapTriggerInfo temp(arspTriggerRef->GetHandle(), htriggeredRef);

    uint32_t uiindex = (uint32_t)-1;
    TrapTriggerInfo* pinfos = 0;
    const uint32_t uisize = DAT_1459db860.size;
    uint32_t i = 0;
    if (uisize)
    {
        pinfos = (TrapTriggerInfo*)DAT_1459db860.data;
        for (; i < uisize; ++i)
        {
            if (uiindex != (uint32_t)-1)
                break;
            if (CompareTrapTriggerInfo(pinfos[i], temp))
                uiindex = i;
        }
    }

    if (uiindex != (uint32_t)-1)
    {
        AddUnique(pinfos[uiindex].Bodies, arHitBody.m_id);
        const float fdelay = fTriggerEventDelayMS.uValue.f;
        if (DAT_1459db860[uiindex].Timer.ElapsedTime() > fdelay)
        {
            {
                NiPointer<TESObjectREFR> sptriggered;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htriggeredRef, sptriggered);
                TESObjectREFR_Events::SendTrigger(arspTriggerRef, sptriggered);
            }
            DAT_1459db860[uiindex].Timer.Reset();
        }
    }
    else
    {
        temp.Bodies.Add(arHitBody.m_id);
        DAT_1459db860.Add(temp);
        if (pactor && pactor == DAT_1459d6fd0)
        {
            BGSKeyword* pkeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pMustStopKeyword;
            if (pkeyword && arspTriggerRef->HasKeyword(pkeyword, 0))
                pactor->HandleMustStopTrigger();
        }
        {
            NiPointer<TESObjectREFR> sptriggered;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htriggeredRef, sptriggered);
            TESObjectREFR_Events::SendTriggerEnter(arspTriggerRef, sptriggered);
        }
        if (pactor && pactor->GetActorBaseData()->iLevel >= 2)
        {
            BGSDestructibleObjectForm* pdestructible = BGSDestructibleObjectForm::GetDestructionForm(arspTriggerRef->GetObjectReference());
            if (pdestructible && pdestructible->pData && (pdestructible->pData->cFlags & 2) > 0)
                DAT_145ac64f0->QueueScriptFunctionCall(0x116c, arspTriggerRef, (double)(float)pdestructible->pData->uiHealth);
        }
    }
}
}   // namespace f4m_140641870
#pragma pop_macro("VSLOT")
#pragma pop_macro("VSLOT10")
