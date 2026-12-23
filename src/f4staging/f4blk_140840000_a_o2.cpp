// src/f4staging/f4blk_140840000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3A.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x14084a500
namespace f4m_14084a500 {
// The shared Actor header lacks GetLocationOnActor. Only the bases
// needed for the handle reference count are described here.
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const NiPoint3& GetLocationOnActor() const;
};
class HandleManager;
class CombatController;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

// The handle copy constructor preserves the order of the cached actor and handle reads.
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

// Partial layouts for the fields used by this movement action.

class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint16_t uiUnknown20;  // meaning unknown
    bool bUnknown22;       // meaning unknown
};

class CombatInventory
{
public:
    unsigned char unknown00[0x1B4];

    float fOptimalMinRange;                                       // +1B4
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    unsigned char unknown00[0x48];
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    unsigned char unknown58[0x10];

    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    unsigned char unknown70[0x108];

    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorController
{
public:
    unsigned char unknown00[0x68];
    CombatController* pCombatController;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    unsigned char unknown00[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

float FUN_140d86590(Actor* apActor);  // Actor::GetActorWidthOrRefDiameter (not bound in the map)

class CombatPathingRequest
{
public:
    uint64_t uiUnknown00[0x12];  // placeholder
    float fSpeed;                // +90
};

class CombatObject : public NiRefObject
{
};

class CombatPath : public CombatObject
{
public:
    enum SPEED : int
    {
        SPEED_5 = 5
    };

    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void Start();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual CombatPathingRequest* GetPathingRequest() const;

    static float GetNormalizedSpeed(SPEED aeSpeed);
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arDestination, float afRadius, CombatFlagsT<__int64> aFlags);
};

// Only the zero-initialized options word is observed here.
struct CommandOptions
{
    struct Flags { unsigned int value; } data;
    CommandOptions() { data.value = 0; }
};

class CombatAimControllerBase : public NiRefObject
{
public:
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int;

    CombatController* pCombatController;               // +10
    NiPoint3 AimLocation;                              // +18
    BSPointerHandle<TESObjectREFR> hTarget;            // +24
    PRIORITY ePriority;                                // +28
    PRIORITY eCurrentPriority;                         // +2C
    unsigned int uiOwnerID;                            // +30
    CombatFlagsT<int> Flags;                           // +34
    AITimer UpdateTimer;                               // +38
};

class CombatDisableAimController : public CombatAimController
{
public:
    CombatDisableAimController(void* apCombatController, unsigned int auiOwnerID, CommandOptions aOptions) throw();
};

extern const float DAT_143720018;
extern const float DAT_143720030;

class CombatBehaviorChargePast
{
public:
    bool BuildPath();
    NiPoint3A CalculateDestination() throw();

    unsigned char ucBases[0x10];                    // the two base classes
    __declspec(align(16)) NiPoint3A SavedTargetPos;                       // +0x10
    NiPointer<CombatPath> spPath;                   // +0x20
    NiPointer<CombatAimController> spAimController;  // +0x28
    bool bSide;                                     // +0x30
    bool bFront;                                    // +0x31
    bool Sprint;                                    // +0x32
};

template <class T>
__forceinline void ReleaseHandleRef(NiPointer<T>& arsp)
{
    T* p = arsp;
    if (p)
        p->DecRefCount();
}

// src: PC_PDB_2019 0x14084a500
bool CombatBehaviorChargePast::BuildPath()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    bool bResult = spattacker.pPointer && sptarget.pPointer && DAT_146a8c8f0->pController->pCombatController->pCombatState->bUnknown22;
    if (bResult)
    {
        const NiPoint3& attackerLocation = spattacker.pPointer->GetLocationOnActor();
        float fX = attackerLocation.x;
        float fY = attackerLocation.y;
        float fZ = attackerLocation.z;
        const NiPoint3& targetLocation = sptarget.pPointer->GetLocationOnActor();
        fY -= targetLocation.y;
        fX -= targetLocation.x;
        fZ -= targetLocation.z;
        CombatInventory* pInventory = DAT_146a8c8f0->pController->pCombatController->pCombatInventory;
        // Separate thresholds keep sprinting stable as the distance changes.
        if (Sprint)
        {
            float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
            float fRange = DAT_143720018 * pInventory->fOptimalMinRange;
            fRange *= fRange;
            if (!((float)(!(fDistanceSquared >= fRange) ? -1 : fDistanceSquared > fRange) >= 0.0f))
                Sprint = false;
        }
        else
        {
            float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
            float fRange = DAT_143720030 * pInventory->fOptimalMinRange;
            fRange *= fRange;
            if ((float)(!(fDistanceSquared >= fRange) ? -1 : fDistanceSquared > fRange) > 0.0f)
                Sprint = true;
        }

        float fRadius = FUN_140d86590(spattacker.pPointer);
        __declspec(align(16)) NiPoint3A destination = CalculateDestination();
        spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, destination, fRadius, Sprint ? 7 : 5);
        spPath->GetPathingRequest()->fSpeed = CombatPath::GetNormalizedSpeed(CombatPath::SPEED_5);
        spPath->Start();
        SavedTargetPos.NiPoint3::operator=(sptarget.pPointer->GetLocationOnActor());
        if (!spAimController)
        {
            void* storage = MemoryManager::Instance().Allocate(sizeof(CombatDisableAimController), 0, false);
            CombatDisableAimController* aim = 0;
            if (storage)
            {
                CombatController* controller = DAT_146a8c8f0->pController->pCombatController;
                aim = new (storage) CombatDisableAimController(controller, 6, CommandOptions());
            }
            spAimController = aim;
        }
    }
    ReleaseHandleRef(sptarget.spPointer);
    ReleaseHandleRef(spattacker.spPointer);
    return bResult;
}
}   // namespace f4m_14084a500

// @f4 0x14084ac10
namespace f4m_14084ac10 {
struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the resolved target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char DAT_1438cce04[];  // hNull handle bits  // src: PDB 1.10.155

void FUN_140023870(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char FUN_140853510(Actor* attacker);  // ShouldStopForContactEvent
void FUN_140870280();                 // Fail
void FUN_1411d9300(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorChargePast
{
    char pad0[0x20];
    CombatPath* spPath;  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* DAT_146a8c8f0;

// CombatBehaviorChargePast::ProcessEvent  // src: PDB 1.10.155
void FUN_14084ac10(CombatBehaviorChargePast* self, const void* /*event*/)
{
    ContactEvent* contact = DAT_146a8c8f0->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)DAT_1438cce04;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        FUN_140023870(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && self->spPath != nullptr && FUN_140853510(current) != 0)
    {
        FUN_1411d9300(self->spPath);
        if (DAT_146a8c8f0->stateFlag != 1)
            FUN_140870280();
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14084ac10

// @f4 0x14084ad10
namespace f4m_14084ad10 {
struct CombatBehaviorChargePast;
struct BGSSaveFormBuffer;

struct CombatBehaviorChargePast
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    void* m28; // +0x28
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
    unsigned char m32; // +0x32
};

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

void* FUN_140d09fd0(void*, void*, int, int);
void* FUN_140d0a110(void*, int);
void* FUN_14108bbf0(void*, void*);

void FUN_14084ad10(CombatBehaviorChargePast* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    FUN_14108bbf0(apSaveGameBuffer, apThis->m20);
    FUN_14108bbf0(apSaveGameBuffer, apThis->m28);
    int value6 = apSaveGameBuffer->m14 + 1;
    int value7 = apThis->m30;
    if (((unsigned int)(apSaveGameBuffer->m14 + 1)) > apSaveGameBuffer->m10)
    {
        int value3 = apSaveGameBuffer->m14 + 1;
        int value4 = apThis->m30;
        FUN_140d0a110(apSaveGameBuffer, apSaveGameBuffer->m14 + 1);
        value6 = value3;
        value7 = value4;
    }
    void* value8 = apSaveGameBuffer->m8;
    ((unsigned char*)apSaveGameBuffer->m8)[(unsigned int)apSaveGameBuffer->m14] = value7;
    apSaveGameBuffer->m14 = value6;
    int value12 = apThis->m31;
    if (((unsigned int)(value6 + 1)) > apSaveGameBuffer->m10)
    {
        int value10 = apThis->m31;
        FUN_140d0a110(apSaveGameBuffer, value6 + 1);
        value12 = value10;
    }
    ((unsigned char*)apSaveGameBuffer->m8)[(unsigned int)apSaveGameBuffer->m14] = value12;
    apSaveGameBuffer->m14 = value6 + 1;
    FUN_140d09fd0(apSaveGameBuffer, &apThis->m10, 0 + 0x10, 0);
    int value17 = apThis->m32;
    int value18 = apSaveGameBuffer->m14 + 1;
    if (((unsigned int)(apSaveGameBuffer->m14 + 1)) > apSaveGameBuffer->m10)
    {
        int value14 = apThis->m32;
        int value15 = apSaveGameBuffer->m14 + 1;
        FUN_140d0a110(apSaveGameBuffer, apSaveGameBuffer->m14 + 1);
        value17 = value14;
        value18 = value15;
    }
    ((unsigned char*)apSaveGameBuffer->m8)[(unsigned int)apSaveGameBuffer->m14] = value17;
    apSaveGameBuffer->m14 = value18;
}
}   // namespace f4m_14084ad10

// @f4 0x14084ade0
namespace f4m_14084ade0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct Stream_14084ade0;

struct Shared_14084ade0 {
    virtual void Dummy0();
    virtual void Destroy();     // slot 1
    volatile long refCount;     // 0x08
};

Shared_14084ade0* FUN_14108b190(Stream_14084ade0* stream);
void FUN_140d06e20(Stream_14084ade0* stream, void* dst, uint32_t size, uint32_t flag);
void FUN_140d06ee0(Stream_14084ade0* stream, void* dst, uint32_t size);

struct Ref_14084ade0 {
    Shared_14084ade0* p;

    void Assign(Shared_14084ade0* n) {
        Shared_14084ade0* old = p;
        if (old == n)
            return;
        if (n)
            _InterlockedIncrement(&n->refCount);
        p = n;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->Destroy();
    }
};

struct Loader_14084ade0 {
    char pad00[0x10];
    char data[0x10];            // 0x10
    Ref_14084ade0 a;            // 0x20
    Ref_14084ade0 b;            // 0x28
    uint8_t f0;                 // 0x30
    uint8_t f1;                 // 0x31
    uint8_t f2;                 // 0x32

    void FUN_14084ade0(Stream_14084ade0* s);
};

void Loader_14084ade0::FUN_14084ade0(Stream_14084ade0* s) {
    a.Assign(FUN_14108b190(s));
    b.Assign(FUN_14108b190(s));
    FUN_140d06e20(s, &f0, 1, 1);
    FUN_140d06e20(s, &f1, 1, 1);
    FUN_140d06ee0(s, data, 0x10);
    FUN_140d06e20(s, &f2, 1, 1);
}
}   // namespace f4m_14084ade0
