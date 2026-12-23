#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>

class HandleManager;
class GameSettingCollection;
class BSPathingLocation;

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FCM_NONE = 0
    };

    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);   // 0x141b10470
}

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

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>; copied through a temporary, as in the game)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

struct HandleEntry
{
    unsigned int iBits;             // 00
    BSHandleRefObject* pObject;     // 08
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // 0x140023740 for Actor: kept out of line; a stale handle is cleared
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject)
    {
        unsigned int iBits = arHandle.iBits;
        if (iBits) {
            unsigned int iIndex = iBits & 0x1fffff;
            unsigned int iAge = iBits & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[iIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3e00000) != iAge ||
                (arspObject->m_uiRefCount >> 11) != iIndex) {
                arHandle.iBits = 0;
                arspObject = 0;
            }
        } else {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x20 - 0x08];
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
public:
    float FUN_140d87570() const;                    // Actor::GetNormalizedAcceleration (the map has no name for it)
    float FUN_140d875a0() const;                    // Actor::GetNormalizedDeceleration
    float GetNormalizedAngleAcceleration() const;   // 0x140d875d0
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject = 0) : pObject(apObject) { RefManager<T>::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) { RefManager<T>::Acquire(pObject); }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.get()) { RefManager<T>::Acquire(pObject); }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            RefManager<T>::Acquire(pNew);
            pObject = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: RTTI (IMovementParameters; slot names reasoned)
class IMovementParameters
{
public:
    IMovementParameters() : uiRefCount(0) {}
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    virtual ~IMovementParameters();
    virtual float GetMaxSpeed() const;              // 08
    virtual float GetAcceleration() const;          // 10
    virtual float GetDeceleration() const;          // 18
    virtual float GetAngleAcceleration() const;     // 20
    virtual void GetRotationSpeedMult(NiPoint3& arMult) const;      // 28
    virtual unsigned int GetType() const;           // 30

    long uiRefCount;                                // 08
};

extern const NiPoint3 DAT_1437efd50;                // MovementParameters' DefaultRotationSpeedMultS
extern unsigned int DAT_1458ceaf0;                  // the type id's function-local static icrc

// src: RTTI (MovementParameters; 0x30 bytes, member names reasoned)
class MovementParameters : public IMovementParameters
{
public:
    MovementParameters(float afMaxSpeed, float afAcceleration, float afDeceleration, float afAngleAcceleration)
        : MaxRotationSpeedMult(DAT_1437efd50), fMaxSpeed(afMaxSpeed), fAcceleration(afAcceleration),
          fDeceleration(afDeceleration), fAngleAcceleration(afAngleAcceleration) {}
    virtual ~MovementParameters();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual float GetAngleAcceleration() const;
    virtual void GetRotationSpeedMult(NiPoint3& arMult) const;
    virtual unsigned int GetType() const;

    // src: reasoned name (the pathing type id: the CRC of the class name, made on first use)
    static unsigned int QStaticType()
    {
        if (!DAT_1458ceaf0)
            BSCRC32::GenerateCRC(DAT_1458ceaf0, "MovementParameters", BSCRC32::FCM_NONE, 0);
        return DAT_1458ceaf0;
    }

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    NiPoint3 MaxRotationSpeedMult;                  // 10
    float fMaxSpeed;                                // 1c
    float fAcceleration;                            // 20
    float fDeceleration;                            // 24
    float fAngleAcceleration;                       // 28
};

// src: reasoned layout (the movement parameters at 100)
class CombatPathingRequest
{
public:
    unsigned char pad000[0x100];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;  // 100
};

extern SettingT<GameSettingCollection> fCombatPathingAccelerationMult;
extern SettingT<GameSettingCollection> fCombatPathingDecelerationMult;
extern SettingT<GameSettingCollection> fCombatPathingRotationAccelerationMult;

// src: RTTI (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(void* apSaveGameBuffer) const;
    virtual void LoadGame(void* apLoadGameBuffer);

    unsigned int uiRefCount;                        // 08
};

// src: PC_PDB_2019 (CombatPath; virtual slot names from the saved attempts, reasoned)
class CombatPath : public CombatObject
{
public:
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int auiIndex);
    virtual bool GetPathDestination(BSPathingLocation& arLocation);
    virtual bool GetPathDistance(float& arfDistance);
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, void* apLocation);
    virtual void SetSpeed(float afSpeed);
    virtual void SetSpeed(unsigned int aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiIndex);
    virtual CombatPathingRequest* GetRequest();     // slot 17 (+0x88)

protected:
    void SetNormalizedSpeed(float afSpeed);

public:
    BSPointerHandle<Actor> hActor;                  // 10
};

// src: PC_PDB_2019 0x1411daf60
void CombatPath::SetNormalizedSpeed(float afSpeed)
{
    CombatPathingRequest* pRequest = GetRequest();
    if (pRequest) {
        IMovementParameters* pParameters = pRequest->spDefaultParameters;
        if (pParameters && pParameters->GetType() == MovementParameters::QStaticType()) {
            MovementParameters* pMovementParameters = static_cast<MovementParameters*>(pRequest->spDefaultParameters.get());
            float fAngleAcceleration = pMovementParameters->GetAngleAcceleration();
            float fDeceleration = pMovementParameters->GetDeceleration();
            float fAcceleration = pMovementParameters->GetAcceleration();
            pMovementParameters->fMaxSpeed = afSpeed;
            pMovementParameters->fDeceleration = fDeceleration;
            pMovementParameters->fAcceleration = fAcceleration;
            pMovementParameters->MaxRotationSpeedMult = DAT_1437efd50;
            pMovementParameters->fAngleAcceleration = fAngleAcceleration;
        } else {
            CombatHandlePtr<Actor> spactor(hActor);
            // Q14: each multiplier is read into a local before its call (the game loads it there)
            const float fAccelerationMult = fCombatPathingAccelerationMult.uValue.f;
            float fAcceleration = spactor->FUN_140d87570() * fAccelerationMult;
            const float fDecelerationMult = fCombatPathingDecelerationMult.uValue.f;
            float fDeceleration = spactor->FUN_140d875a0() * fDecelerationMult;
            const float fAngleAccelerationMult = fCombatPathingRotationAccelerationMult.uValue.f;
            float fAngleAcceleration = spactor->GetNormalizedAngleAcceleration() * fAngleAccelerationMult;
            BSTSmartPointer<MovementParameters> spParameters(new MovementParameters(afSpeed, fAcceleration, fDeceleration, fAngleAcceleration));
            pRequest->spDefaultParameters = spParameters;
        }
    }
}
