// src/f4staging/f4blk_140840000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x14084a090
namespace f4m_14084a090 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    // src: reasoned name (the number of references held)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    long m_uiRefCount;                  // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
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

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x1400229c0
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the target's handle at 6c and its cached pointer at 180)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights against)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint32_t unk68;                     // 68
    BSPointerHandle<Actor> hTarget;     // 6c
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    uint64_t unk128;                // 128
    uint64_t unk130;                // 130
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    uint64_t unk158;                // 158
    uint64_t unk160;                // 160
    uint64_t unk168;                // 168
    uint64_t unk170;                // 170
    uint64_t unk178;                // 178
    Actor* pTarget;                     // 180
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    CombatController* pCombatController;    // 68
};

// src: reasoned name (one entry of the behavior thread's context stack: where the node's data starts)
struct CombatBehaviorContextEntry
{
    uint64_t unk0;                      // 00
    uint32_t uiDataOffset;              // 08
    uint32_t unkc;                      // 0c
};

// src: reasoned name (the context memory of a behavior thread: a data buffer and a small array of entries)
struct CombatBehaviorContextMemory
{
    char* pData;                        // 00
    uint64_t unk8;                      // 08
    uint32_t uiCapacity;                // 10  the top bit is set while the entries are stored in place
    uint32_t unk14;                     // 14
    union
    {
        CombatBehaviorContextEntry* pEntries;
        CombatBehaviorContextEntry kLocalEntries[1];
    };                                  // 18

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiCapacity & 0x80000000) ? kLocalEntries : pEntries;
    }
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
// src: reasoned layout (the handle of the actor charged at, at 20)
struct CombatBehaviorContextChargingMovement
{
    uint64_t unk0;                      // 00
    uint64_t unk8;                      // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    BSPointerHandle<Actor> hTarget;     // 20
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its context memory at 128, the current node at 130, its behavior controller at 158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentData() const
    {
        return (T*)(pMemory->pData + pMemory->GetEntries()[uiCurrentNode].uiDataOffset);
    }

    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed);
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend();

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    CombatBehaviorContextMemory* pMemory;   // 128
    uint32_t uiCurrentNode;             // 130
    uint32_t unk134;                    // 134
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (BSRandom)
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12cf0
    uint32_t UnsignedInt();
}

// src: PC_PDB_2019 (CombatBehaviorChargePast; 0x40 bytes)
class CombatBehaviorChargePast
{
public:
    void Enter();
    // src: PC_PDB_2019 0x14084a500
    bool BuildPath();

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    bool bSide;                         // 30
    bool bFront;                        // 31
    bool Sprint;                        // 32
};

// src: PC_PDB_2019 0x14084a090
void CombatBehaviorChargePast::Enter()
{
    // Pick the side to pass the target on at random.
    bSide = BSRandom::UnsignedInt() < 0x7fffffff;
    if (BuildPath()) {
        // Remember the target in the charging context.
        CombatHandlePtrProxy<Actor> target(DAT_146a8c8f0->pController->pCombatController->GetTarget());
        BSScopedHandleRef<Actor> sptarget(target.spObject);
        CombatBehaviorContextChargingMovement* pContext =
            DAT_146a8c8f0->GetCurrentData<CombatBehaviorContextChargingMovement>();
        pContext->hTarget = GetActorHandle(target.GetPointer());
    } else {
        // No path: the behavior fails and hands control back to its parent.
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace f4m_14084a090

// @f4 0x14084a1f0
namespace f4m_14084a1f0 {
// src: PC_PDB_2019 0x14084a1f0
// CombatBehaviorChargePast::Update
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// One step of the charge-past behaviour: the path is updated, a failed path fails the behaviour
// thread and a path that is no longer running ends the step.  While the path runs and the move
// target still checks out, the step keeps going only while the attacker has been near the target
// without hitting it for less than the charging go-close time; once the target has moved further
// than the two actors' widths allow, a new path is built.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low ten bits of the count are the
// count, the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QHandleIndex() const { return m_uiRefCount >> 11; }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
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
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 Actor  (game/actors/actor.h)
class Actor : public TESObjectREFR
{
public:
    const NiPoint3& GetLocationOnActor() const;      // 0x140d704e0
};

// The actor's width, or the diameter of the reference when it is not an actor.
float FUN_140d86590(Actor* apActor);

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// src: reasoned layout (an entry of the handle table: the handle bits, then the object)
class BSPointerHandleManagerEntry
{
public:
    unsigned int uiHandle;
    BSHandleRefObject* pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle) {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arspOut = static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject));
            if (!(entry.uiHandle & 0x4000000) || (entry.uiHandle & 0x3e00000) != uiAge ||
                arspOut->QHandleIndex() != uiIndex) {
                arspOut = 0;
            }
        } else {
            arspOut = 0;
        }
        return arspOut != 0;
    }
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                                                     // 00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;     // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTime;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kNotStarted = 0,
        kFirstActiveState = 1,
        kLastActiveState = 4,
        kFailed = 6
    };

    enum SPEED
    {
        kDefaultSpeed = 0
    };

    virtual void Start();

    ActorHandle hActor;                              // +0x010
    STATE eState;                                    // +0x014
    STATE eLastState;                                // +0x018
    SPEED eSpeed;                                    // +0x01c
    AITimer RetryTimer;                              // +0x020
    AITimer WaitTimer;                               // +0x028
    NiPointer<CombatPathController> spPathController; // +0x030
    CombatFlagsT<int> Flags;                         // +0x038
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

class CombatController
{
public:
    uint64_t unk000[12];
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078[31];
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188

    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    // src: reasoned name (the actor it fights)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

class CombatBehaviorAccessors
{
public:
    static void Fail();                 // 0x140870280

    template <class TContext>
    static TContext* GetContext()
    {
        return reinterpret_cast<TContext*>(GetCurrentThread()->ContextPtr.GetObject());
    }

    static CombatBehaviorThread* GetCurrentThread()
    {
        return CombatBehaviorThread::GetCurrentThread();
    }

    // src: reasoned name (the combat controller of the running behaviour thread)
    static CombatController* GetCombatController()
    {
        return GetCurrentThread()->pController->pCombatController;
    }
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x140872590
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

template <class TContext, class TEvent>
class CombatBehaviorEventSink
{
};

template <class TContext>
class CombatBehaviorContext
{
};

class CombatTargetLocation;
class CombatTrackTargetAimController;
class CombatTargetSelectorPreferred;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;
class CombatAimController;

// src: PC_PDB_2019 CombatProblematicTargets  (game/ai/combat/combatutilities.h)
class CombatProblematicTargets
{
public:
    uint64_t Targets000;
    uint64_t Targets008;
    uint64_t Targets010;
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement
    : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatMeleeAttackEvent>
{
public:
    bool CheckMoveTarget() const;                                   // 0x140848320

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;      // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
        hDynamicObjectThatTargetIsNear;                             // +0x048
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// How long the attacker may stay near the target without hitting it before it closes in, and the
// share of the two actors' widths the target may move before the path is rebuilt.
extern SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime;
extern SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale;

// src: PC_PDB_2019 CombatBehaviorChargePast  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorChargePast
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorChargePast, const CombatNonSupportContactEvent>
{
public:
    void Update();
    bool BuildPath();                                // 0x14084a500

    NiPoint3A SavedTargetPos;                        // +0x010
    NiPointer<CombatPath> spPath;                    // +0x020
    NiPointer<CombatAimController> spAimController;  // +0x028
    bool bSide;                                      // +0x030
    bool bFront;                                     // +0x031
    bool Sprint;                                     // +0x032
};

// src: PC_PDB_2019 0x14084a1f0
void CombatBehaviorChargePast::Update()
{
    spPath->Update();

    if (spPath->eState == CombatPath::kFailed) {
        CombatBehaviorThread* pThread = CombatBehaviorAccessors::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    } else {
        const CombatPath* __restrict pPath = spPath.m_pObject;
        if (static_cast<unsigned int>(pPath->eState) - CombatPath::kFirstActiveState <=
                CombatPath::kLastActiveState - CombatPath::kFirstActiveState &&
            CombatBehaviorAccessors::GetContext<CombatBehaviorContextChargingMovement>()->CheckMoveTarget()) {
            if (!(fCombatChargingGoCloseIfNotHittingTime.uValue.f > GetContext()->fTimeNearTargetWithoutHitting)) {
                CombatBehaviorAccessors::Fail();
            } else {
                CombatHandlePtr<Actor> spattacker(CombatBehaviorAccessors::GetCombatController()->GetAttacker());
                CombatHandlePtr<Actor> sptarget(CombatBehaviorAccessors::GetCombatController()->GetTarget());
                float fAttackerWidth = FUN_140d86590(spattacker);
                float fWidths = fAttackerWidth + FUN_140d86590(sptarget);
                float fMovedLimit = fCombatChargingTargetMovedRepathScale.uValue.f * fWidths;
                float fSavedX = SavedTargetPos.x;
                float fSavedY = SavedTargetPos.y;
                const NiPoint3& rLocation = sptarget->GetLocationOnActor();
                float fDeltaX = fSavedX - rLocation.x;
                float fDeltaY = fSavedY - rLocation.y;
                if (fDeltaX * fDeltaX + fDeltaY * fDeltaY > fMovedLimit * fMovedLimit) {
                    if (!BuildPath())
                        CombatBehaviorAccessors::Fail();
                }
            }
        } else {
            CombatBehaviorAccessors::GetCurrentThread()->Ascend();
        }
    }
}
}   // namespace f4m_14084a1f0
