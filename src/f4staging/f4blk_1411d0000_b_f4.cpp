// src/f4staging/f4blk_1411d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"

// @f4 0x1411db660
namespace f4m_1411db660 {
// src: PC_PDB_2019 0x1411db660

class Actor;
class CombatPath;
class CombatPathingRequest;
class BSPathingRequest;
class BSPathingLockData;
class BSPathingDoor;
class PathingLockData;
class BSPathingCell;
class BSNavmeshInfo;
class BSTArrayHeapAllocator;
class IMovementParameters;
class CombatController;
class CombatPathController;
class TESRace;
class HandleManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template <class T, class Allocator> class BSTArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;


// src: PDB 1.10.155 (base class, copy construction)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) { this->iBits = arHandle.iBits; }
    ~BSPointerHandle() {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (member m_pObject, the destructor and operator->)
// One slot of the handle table: the handle bits (age, in-use flag) and the object.
struct BSHandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pObject;
};
// the handle table of the handle manager
extern "C" BSHandleEntry DAT_1438cd030[];

// src: PDB 1.10.155 (the two GetSmartPointer overloads)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Resolve the handle and verify that the reference still belongs to this slot.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspPointer)
    {
        const unsigned int uiBits = ahHandle.iBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & 0x1FFFFF;
            const unsigned int uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspPointer = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : nullptr;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
                || (aspPointer->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspPointer = nullptr;
            }
        }
        else
        {
            aspPointer = nullptr;
        }
        return aspPointer != nullptr;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

// src: PDB 1.10.155 (the handle smart pointer: the object the handle names, or none)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (the counted reference policy: acquire counts up and returns the pointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        return apObject;
    }
};

// src: PDB 1.10.155 (the counted smart pointer: the constructor counts up, the destructor counts down)
template <class T, template <class> class RefCountManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(RefCountManager<T>::Acquire(apObject))
    {
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        RefCountManager<T>::Acquire(arOther.pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCountManager>& arOther) : pPtr(arOther.pPtr)
    {
        RefCountManager<T>::Acquire(arOther.pPtr);
    }
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (members at their offsets; the constructor, destructor and assignment)
class BSPathingLocation
{
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (the start of a request: a location and the initial heading)
class BSPathingStart
{
public:
    BSPathingLocation Location;
    float fInitialPathHeading;
    uint32_t unk034;
};

// src: PDB 1.10.155 (the goal of a request, its location behind the leading fields)
class BSPathingGoal
{
public:
    uint32_t unk000, unk004, unk008, unk00c;
    BSPathingLocation Location;
    uint32_t unk040;
    float unknown044;
    uint32_t unk048, unk04c;
};

class BSPathingRestrictions
{
public:
    uint32_t unk000, unk004, unk008, unk00c, unk010, unk014;
};

class BSPathingSearchParameters
{
public:
    uint32_t unk000, unk004;
    uint16_t unk008;
    unsigned short unknown00A;
    uint32_t unk00c;
};

// src: PDB 1.10.155 (the actor attributes of a request)
class BSPathingActorAttributes
{
public:
    float fActorRadius;
    float fActorHeight;
    float fActorFloatHeight;
    uint32_t unk00c, unk010, unk014;
    unsigned int uiFlags;
    unsigned char uiTraversalFlags;
    uint8_t unk01d;
    uint16_t unk01e;
};

class MovementActorAvoidanceParameters
{
public:
    uint32_t unk000, unk004, unk008, unk00c, unk010, unk014;
    uint32_t unk018, unk01c;
};

class MeanderSettingsData
{
public:
    uint32_t unk000, unk004, unk008, unk00c, unk010, unk014;
};

// src: PDB 1.10.155 (NotifyInternal and the public forwarding Notify)
class CombatEventSource
{
public:
    template <class T>
    bool Notify(T& arEvent) { return NotifyInternal(arEvent); }

protected:
    template <class T>
    bool NotifyInternal(T& arEvent);
};

// src: PDB 1.10.155 (members at their offsets, the virtual destructor at slot 0)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apRequest) const;
    virtual void Write(unsigned int& arStream) const;
    virtual void Read(unsigned int& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(unsigned int& arText) const;
    virtual bool UpdateRequest();

    void SetOrigin(const BSPathingLocation& arLocation)
    {
        unsigned char uiClientData = Start.Location.uiClientData;
        Start.Location = arLocation;
        Start.Location.uiClientData = uiClientData;
    }
    void SetInitialPathHeading(float afHeading)
    {
        Start.fInitialPathHeading = afHeading;
        Start.Location.uiClientData &= ~2;
        Start.Location.uiClientData |= 1;
    }
    void SetTraversalFlags(unsigned char aucFlags) { ActorAttributes.uiTraversalFlags = aucFlags; }
    // src: PC_PDB_2019 0x142529d70
    BSPathingActorAttributes& QActorAttributes() { return ActorAttributes; }
    void SetActorAvoidanceParametersAllActors();
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& aspLockData);

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    uint32_t unk120, unk124, unk128, unk12c, unk130, unk134;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
    uint8_t unk13b;
    uint32_t unk13c;
};

// src: PDB 1.10.155 (member Flags)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PDB 1.10.155 (the request a combat path builds)
class CombatPathingRequest : public BSPathingRequest
{
public:
    void SetActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) { hActor = ahActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    uint32_t unk158, unk15c;
    uint32_t unk160, unk164;
};

// src: PDB 1.10.155 (the virtual destructor, GetType and the traverse and read/write slots)
class BSPathingLockData : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingLockData();
    virtual unsigned int GetType() const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance) const = 0;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance, bool& abTrav) const = 0;
    virtual void Write(unsigned int& arLockData) const = 0;
    virtual void Read(unsigned int& arLockData) = 0;
};

class ActorLockData
{
public:
    uint32_t unk000, unk004, unk008, unk00c, unk010, unk014;
    uint32_t unk018, unk01c, unk020, unk024;
};

// src: PDB 1.10.155 (members at their offsets, the constructor from a handle)
class PathingLockData : public BSPathingLockData
{
public:
    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abRespectMinUse);
    virtual unsigned int GetType() const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance) const;
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arDoor, float& afDistance, bool& abTrav) const;
    virtual void Write(unsigned int& arLockData) const;
    virtual void Read(unsigned int& arLockData);
    virtual BSPathingLockData* Copy() const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    uint32_t unk014;
    ActorLockData LockData;
    bool bRespectMinUse;
    uint8_t unk041;
    uint16_t unk042;
    uint32_t unk044;
};

// src: PDB 1.10.155 (the virtual destructor)

// src: PDB 1.10.155 (the race flags word, its bit 20)
class TESRace
{
public:
    uint32_t unk000, unk004, unk008, unk00c, unk010, unk014;
    uint32_t unk018, unk01c, unk020, unk024, unk028, unk02c;
    uint32_t unk030, unk034, unk038, unk03c, unk040, unk044;
    uint32_t unk048, unk04c, unk050, unk054, unk058, unk05c;
    uint32_t unk060, unk064, unk068, unk06c, unk070, unk074;
    uint32_t unk078, unk07c, unk080, unk084, unk088, unk08c;
    uint32_t unk090, unk094, unk098, unk09c, unk0a0, unk0a4;
    uint32_t unk0a8, unk0ac, unk0b0, unk0b4, unk0b8, unk0bc;
    uint32_t unk0c0, unk0c4, unk0c8, unk0cc, unk0d0, unk0d4;
    uint32_t unk0d8, unk0dc, unk0e0, unk0e4, unk0e8, unk0ec;
    uint32_t unk0f0, unk0f4, unk0f8, unk0fc, unk100, unk104;
    uint32_t unk108, unk10c, unk110, unk114, unk118, unk11c;
    uint32_t unk120, unk124, unk128, unk12c, unk130, unk134;
    uint32_t unk138, unk13c, unk140, unk144, unk148, unk14c;
    uint32_t unk150, unk154, unk158, unk15c, unk160, unk164;
    uint32_t unk168, unk16c, unk170, unk174, unk178, unk17c;
    uint32_t unk180, unk184, unk188, unk18c, unk190, unk194;
    uint32_t unk198, unk19c;
    unsigned int unknown1A0;
};

// src: PDB 1.10.155 (GetCurrentSpeed at slot 7, GetMovementHeading out of line)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation& arLocation) const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;

    float GetCurrentSpeed() const { return DoGetCurrentSpeed(); }
    float GetMovementHeading() const;
};

// src: PDB 1.10.155 (the actor methods used here and the fields at their offsets)
class Actor : public TESForm, public BSHandleRefObject
{
public:
    unsigned char GetTraversalFlags() const;
    bool FightsInWater() const;
    float GetRadius() const;
    float GetPathingRadius() const;
    float GetFlightRadius() const;
    float GetHeight() const;
    float GetFloatHeight() const;

    uint32_t unk030, unk034, unk038, unk03c, unk040, unk044;
    uint32_t unk048, unk04c, unk050, unk054, unk058, unk05c;
    uint32_t unk060, unk064, unk068, unk06c, unk070, unk074;
    uint32_t unk078, unk07c, unk080, unk084, unk088, unk08c;
    uint32_t unk090, unk094, unk098, unk09c, unk0a0, unk0a4;
    uint32_t unk0a8, unk0ac, unk0b0, unk0b4, unk0b8, unk0bc;
    uint32_t unk0c0, unk0c4, unk0c8, unk0cc, unk0d0, unk0d4;
    uint32_t unk0d8, unk0dc, unk0e0, unk0e4, unk0e8, unk0ec;
    uint32_t unk0f0, unk0f4, unk0f8, unk0fc, unk100, unk104;
    uint32_t unk108, unk10c, unk110, unk114, unk118, unk11c;
    uint32_t unk120, unk124;
    IMovementState MovementState;
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int unknownFlyStateBits : 15;
    uint32_t unk134, unk138, unk13c, unk140, unk144, unk148;
    uint32_t unk14c, unk150, unk154, unk158, unk15c, unk160;
    uint32_t unk164, unk168, unk16c, unk170, unk174, unk178;
    uint32_t unk17c, unk180, unk184, unk188, unk18c, unk190;
    uint32_t unk194, unk198, unk19c, unk1a0, unk1a4, unk1a8;
    uint32_t unk1ac, unk1b0, unk1b4, unk1b8, unk1bc, unk1c0;
    uint32_t unk1c4, unk1c8, unk1cc, unk1d0, unk1d4, unk1d8;
    uint32_t unk1dc, unk1e0, unk1e4, unk1e8, unk1ec, unk1f0;
    uint32_t unk1f4, unk1f8, unk1fc, unk200, unk204, unk208;
    uint32_t unk20c, unk210, unk214, unk218, unk21c, unk220;
    uint32_t unk224, unk228, unk22c, unk230, unk234, unk238;
    uint32_t unk23c, unk240, unk244, unk248, unk24c, unk250;
    uint32_t unk254, unk258, unk25c, unk260, unk264, unk268;
    uint32_t unk26c, unk270, unk274, unk278, unk27c, unk280;
    uint32_t unk284, unk288, unk28c, unk290, unk294, unk298;
    uint32_t unk29c, unk2a0, unk2a4, unk2a8, unk2ac, unk2b0;
    uint32_t unk2b4, unk2b8, unk2bc, unk2c0, unk2c4, unk2c8;
    uint32_t unk2cc, unk2d0, unk2d4, unk2d8, unk2dc, unk2e0;
    uint32_t unk2e4, unk2e8, unk2ec, unk2f0, unk2f4, unk2f8;
    uint32_t unk2fc, unk300, unk304, unk308, unk30c, unk310;
    uint32_t unk314, unk318, unk31c, unk320, unk324;
    CombatController* pCombatController;
    uint32_t unk330, unk334, unk338, unk33c, unk340, unk344;
    uint32_t unk348, unk34c, unk350, unk354, unk358, unk35c;
    uint32_t unk360, unk364, unk368, unk36c, unk370, unk374;
    uint32_t unk378, unk37c, unk380, unk384, unk388, unk38c;
    uint32_t unk390, unk394, unk398, unk39c, unk3a0, unk3a4;
    uint32_t unk3a8, unk3ac, unk3b0, unk3b4, unk3b8, unk3bc;
    uint32_t unk3c0, unk3c4, unk3c8, unk3cc, unk3d0, unk3d4;
    uint32_t unk3d8, unk3dc, unk3e0, unk3e4, unk3e8, unk3ec;
    uint32_t unk3f0, unk3f4, unk3f8, unk3fc, unk400, unk404;
    uint32_t unk408, unk40c, unk410, unk414;
    TESRace* pRace;
};

// src: PDB 1.10.155 (the combat controller's path setup)
class CombatController : public CombatEventSource
{
public:
    bool SetupPath(CombatPath* apPath) const;
    bool SetupPathingRequest(CombatPathingRequest* apRequest) const;
};

// src: PDB 1.10.155 (base CombatObject, NotifyInternal's event)
class CombatPathStateChangeEvent
{
public:
    Actor* pAttacker;
    CombatPath* pPath;
    unsigned int uiOldState;
    unsigned int uiNewState;
};

// src: PDB 1.10.155 (slots 0 to 4, the size)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) = 0;

private:
    uint32_t unk008, unk00c;
};

// src: PDB 1.10.155 (slots 5 to 9 and the next pointer)
class CombatPathController : public CombatObject
{
public:
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(CombatPath* apPath);
    virtual void unknown048(CombatPath* apPath);

    CombatPathController* pNext;
};

// src: PDB 1.10.155 (base, members, the enumerations, the primary vtable)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
    };
    enum SPEED
    {
    };

    bool QFlag(int aiFlag) const { return (((unsigned int)Flags.Flags >> aiFlag) & 1) != 0; }

protected:
    void SetState(STATE aeState);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void* GetPathDestination(unsigned int aiIndex) = 0;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
    virtual void* GetPathRequest(unsigned int aiIndex) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;
    virtual BSPathingRequest* GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;
    virtual bool BuildPath() = 0;
    virtual CombatPathingRequest* CreateRequest() = 0;
    virtual CombatPathingRequest* CloneRequest() = 0;

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

// src: PDB 1.10.155 (MakePathingLocation for an actor)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* DAT_1458cd038; // the Pathing singleton instance (src: PDB 1.10.155)
extern float DAT_142c48d68;
extern float DAT_1437240c8;
extern float DAT_143724248;

// src: PC_PDB_2019 0x1411dc520
// Entering a state resets the retry timer (2) or tells the path controllers (5, 6), then the
// actor's combat controller is sent the state change event.
void CombatPath::SetState(STATE aeState)
{
    STATE eOldState = eState;
    if (eOldState != aeState)
    {
        eState = aeState;
        switch (aeState)
        {
        case 2:
            RetryTimer.fStartTime = -FLT_MAX;
            break;
        case 5:
            for (CombatPathController* pController = spPathController; pController;)
            {
                CombatPathController* pNextController = pController->pNext;
                pController->unknown040(this);
                pController = pNextController;
            }
            break;
        case 6:
            for (CombatPathController* pController = spPathController; pController;)
            {
                CombatPathController* pNextController = pController->pNext;
                pController->unknown048(this);
                pController = pNextController;
            }
            break;
        }
        CombatHandlePtr<Actor> spActor(hActor);
        if (spActor)
        {
            CombatController* pCombatController = spActor->pCombatController;
            if (pCombatController && !QFlag(4))
            {
                CombatPathStateChangeEvent event;
                event.pAttacker = spActor;
                event.pPath = this;
                event.uiOldState = eOldState;
                event.uiNewState = eState;
                pCombatController->Notify<const CombatPathStateChangeEvent>(event);
            }
        }
    }
}

void CombatPath::BuildRequest(CombatFlagsT<__int64> aParameters)
{
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor)
    {
        BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(CreateRequest());
        spRequest->SetTraversalFlags(spactor->GetTraversalFlags());
        spRequest->Flags.Flags |= static_cast<int>(aParameters.Flags) & 0xFFFF0000;
        spRequest->SetOrigin(DAT_1458cd038->MakePathingLocation(spactor));
        // The actor attributes are set up through the request's accessor (QActorAttributes returns a reference).
        BSPathingActorAttributes& rAttributes = spRequest->QActorAttributes();
        rAttributes.fActorRadius = (spactor->nFlyState != 0 && spactor->nFlyState != 5) ? spactor->GetFlightRadius() : spactor->GetPathingRadius();
        rAttributes.fActorHeight = spactor->GetHeight();
        rAttributes.fActorFloatHeight = spactor->GetFloatHeight();
        rAttributes.uiFlags = (rAttributes.uiFlags & ~4u) | ((((unsigned char)~(unsigned char)(spactor->pRace->unknown1A0 >> 20) & 1) | 2) << 2);
        if (spactor->FightsInWater())
            rAttributes.uiTraversalFlags |= 2;
        else
            rAttributes.uiTraversalFlags &= ~2;
        rAttributes.uiTraversalFlags |= 0x20;
        spRequest->SearchParameters.unknown00A &= 0xFFFE;
        spRequest->SetActorAvoidanceParametersAllActors();
        rAttributes.uiFlags &= ~0x400u;
        spRequest->Goal.Location.uiClientData &= ~2;
        spRequest->Goal.Location.uiClientData |= 1;
        spRequest->SearchParameters.unknown00A |= 0x40;
        float fRadius = spactor->GetRadius();
        spRequest->Goal.unknown044 = fRadius > 0.0f ? fRadius : DAT_142c48d68;
        spRequest->fTargetHeight = DAT_1437240c8;
        spRequest->SetActor(hActor);
        if (spactor->MovementState.GetCurrentSpeed() > DAT_143724248)
        {
            spRequest->Start.fInitialPathHeading = spactor->MovementState.GetMovementHeading();
            spRequest->Start.Location.uiClientData &= ~2;
            spRequest->Start.Location.uiClientData |= 1;
        }
        if ((rAttributes.uiFlags & 0xC) != 8)
        {
            BSTSmartPointer<PathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData(new PathingLockData(hActor, true));
            spRequest->SetActorLockData(spLockData);
        }
        SetSpeed((SPEED)(aParameters.Flags & 7));
        SetupDestination();
        SetupRequest();
        if (spactor->pCombatController)
        {
            if (!spactor->pCombatController->SetupPath(this) || !spactor->pCombatController->SetupPathingRequest(spRequest.pPtr))
                SetState((STATE)6);
        }
    }
}
}   // namespace f4m_1411db660

// @f4 0x1411dbc50
namespace f4m_1411dbc50 {
// CombatPath::UpdateCurrentRequest
// src: PDB 1.10.155 (class, struct, member, method, parameter, local and enumeration names, bases, layouts,
// virtual slots and template arguments of the stand-in types; untouched ranges are gaps named by their offset)

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;
class CombatPath;
class CombatPathController;
class CombatPathingRequest;
class HandleManager;
class BSPathingLocation;
class BSPathingRequest;
class NiPoint3;
class CombatController;

// src: PDB 1.10.155 (members, the constructors, the destructor, the assignment from a pointer, the conversion,
// the dereference and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    template <class U>
    NiPointer(const NiPointer<U>& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (members, the start and target times, the timer statics, QTimer, Check, Reset and IsSet
// with their bodies as the game's own copies have them); a private stand-in because the shared header
// declares data members only
class AITimer
{
public:
    static float QTimer() { return fTimer; }

    bool Check() const { return QTimer() - fStartTime >= fTargetTime; }
    bool IsSet() const { return -FLT_MAX < fTargetTime; }
    bool IsStarted() const { return -FLT_MAX < fStartTime; }

    void Reset(float afDuration)
    {
        fTargetTime = afDuration;
        fStartTime = QTimer();
    }
    void Restart() { fStartTime = QTimer(); }

    float fStartTime;  // 00
    float fTargetTime; // 04

    static float fTimer;
    static float fLastTime;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low
// ten bits of the count are the references, the bits from eleven up the object's handle entry; a private
// stand-in because the shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, SetBitwiseNull, QIndex and QAge); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x140023740): the handle's entry gives the
// object, kept only while the entry is in use, of the handle's age, and still names that entry; a stale handle
// is cleared
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (members, the constructor from a handle and its parameter, the conversion and the
// dereference, QObject)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : spObject(), pObject(0) {}
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator T*() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
    T* QObject() const { return pObject; }

    bool operator==(T* apObject) const { return pObject == apObject; }
    bool operator!=(T* apObject) const { return pObject != apObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (member, the constructor and its parameter, the conversion to the flag word, Check and its
// parameter)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slot 2, the size, 0x10)
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase(const CombatObjectBase&);
    CombatObjectBase();
    CombatObjectBase& operator=(const CombatObjectBase&);

    virtual ~CombatObjectBase();
    virtual unsigned int GetObjectType() const = 0;
};

// src: PDB 1.10.155 (the class template, from its instance CombatObjectT<CombatObject,
// CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> (the parameter names are ours), base,
// virtual slots 3 to 4 (overload groups in descending slot order), the size, 0x10)
template <class T0, class T1, class T2, class T3>
class CombatObjectT : public CombatObjectBase
{
public:
    virtual void SaveGame(T2*) const = 0;
    virtual void LoadGame(T3*) = 0;
};

// src: PDB 1.10.155 (base, the size, 0x10)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
private:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (base, the virtual destructor, members; the size, 0x8)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base, the virtual destructor and its slots, DoUpdatePathingRequest, UpdatePathingRequest
// and its parameter, DenormalizeSpeed and its parameter; the size, 0x8)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr) RefManager<T>::Acquire(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arPointer) : pPtr(arPointer.pPtr)
    {
        if (pPtr) RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T>
struct BSTSmartPointerPolicyUnused;

struct IMovementState : public IMovementInterface
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(unsigned int&) const = 0;
    virtual float DoGetMovementRadius() const = 0;
    virtual float DoGetMovementWidth() const = 0;
    virtual float DoGetMovementLength() const = 0;
    virtual float DoGetMovementHeight() const = 0;
    virtual float DoGetMovementPitch() const = 0;
    virtual float DoGetLookingHeight() const = 0;
    virtual float DoGetPathingRadius() const = 0;
    virtual bool DoMakeDefaultMovementParameters(unsigned int&) const = 0;
    virtual unsigned int DoGetDefaultMovementParameters() const = 0;
    virtual float DoGetFlightAngleGain() const = 0;
    virtual unsigned int DoGetCharacterState() const = 0;
    virtual bool DoGetUseVelocityObstacles() const = 0;
    virtual unsigned int DoGetCollisionFilter() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest>&) const = 0;
    bool UpdatePathingRequest(const BSTSmartPointer<BSPathingRequest>& arRequest) const { return DoUpdatePathingRequest(arRequest); }
    virtual void DoGetFaceTargetSource(NiPoint3&, NiPoint3&) const = 0;
    virtual bool DoGetFaceTargetAllowRoll() const = 0;
    virtual bool DoShouldDecelerateToStop(const float, float&) const = 0;
    virtual void DoGetMaxAngles(NiPoint3&) const = 0;
    virtual void DoGetLookingLocation(NiPoint3&) const = 0;
    virtual bool DoGetSprinting() const = 0;
    virtual bool DoIsHovering() const = 0;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0, DoGetSprinting in slot 31, members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
    virtual bool DoGetSprinting() const;
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (base; the size, 0x128)
class ActorMid : public TESObjectREFR
{
private:
    uint8_t unknown110[0x18];
};

// src: PDB 1.10.155 (bases; the size, 0x490)
class Actor : public ActorMid, public ActorState
{
public:
    uint8_t unknown138[0x1f0];
    CombatController* pCombatController;  // 328
    uint8_t unknown330[0x160];
};

// src: PDB 1.10.155 (base, the virtual destructor, members; the size, 0x140)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest*) const;
    virtual void Write(unsigned int) const;
    virtual void Read(unsigned int);
    virtual void CheckValid() const;
    virtual void PrintDebugText(unsigned int) const;
    virtual bool UpdateRequest();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        BSPathingRequest* p = this;
        if (!p->DecRef())
            delete p;
    }

    unsigned int uiRefCount;  // 08
    unsigned char unknown00c[0x134];
};

// src: PDB 1.10.155 (base, members, the virtual destructor, UpdateRequest in slot 7, the size, 0x168)
class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual bool UpdateRequest();

    unsigned char unknown140[0x28];
};

// src: PDB 1.10.155 (base, virtual slots 5 to 10 (overload groups in descending slot order), the overrides
// declared, the size, 0x18, member)
class CombatPathController : public CombatObject
{
public:
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*) = 0;
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath*);
    virtual void Shutdown(CombatPath*);
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatPathController> spNextController;  // 10
};

// src: PDB 1.10.155 (the empty base)
class CombatEvent
{
};

// src: PDB 1.10.155 (the class template, from its instance CombatEventT<CombatPathStateChangeEvent> (the
// parameter names are ours), base, static member, the size, 0x1)
template <class TEvent>
class CombatEventT : public CombatEvent
{
public:
    static unsigned int uiEventID;
};

// src: PDB 1.10.155 (base, the constructor and its parameters, members at their offsets, the size, 0x18)
class CombatPathStateChangeEvent : public CombatEventT<CombatPathStateChangeEvent>
{
public:
    CombatPathStateChangeEvent(Actor* pAttacker, CombatPath* pPath, unsigned int uiOldState, unsigned int uiNewState)
        : pAttacker(pAttacker), pPath(pPath), uiOldState(uiOldState), uiNewState(uiNewState)
    {
    }

    Actor* pAttacker;          // 00
    CombatPath* pPath;         // 08
    unsigned int uiOldState;   // 10
    unsigned int uiNewState;   // 14
};

// src: PDB 1.10.155 (members, the destructor, the constructor, Register and Unregister, the template Notify and
// NotifyInternal and their parameters; the size, 0x40)
class CombatEventSource
{
public:
    CombatEventSource();
    ~CombatEventSource();

    template <class TEvent>
    bool Notify(const TEvent& arEvent)
    {
        return NotifyInternal<const TEvent>(arEvent);
    }

protected:
    template <class TEvent>
    bool NotifyInternal(const TEvent& arEvent);

    unsigned char unknown000[0x40];
};

// src: PDB 1.10.155 (base, the member at its offset, the size, 0x190)
class CombatController : public CombatEventSource
{
};

// src: PDB 1.10.155 (base, members, the enumerations' names, the size, 0x40)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK = 1,
        SPEED_FAST_WALK = 2,
        SPEED_JOG = 3,
        SPEED_SLOW_RUN = 4,
        SPEED_RUN = 5,
        SPEED_FAST_RUN = 6,
        SPEED_SPRINT = 7,
        SPEED_COUNT = 8
    };
    enum DIRECTION
    {
        FORWARD = 0,
        BACKWARD = 1,
        LEFT = 2,
        RIGHT = 3,
        DIRECTION_COUNT = 4
    };

    virtual ~CombatPath();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void* GetPathDestination(unsigned int) = 0;
    virtual bool GetPathDistance(float& arfPathDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arPathLocation) const;
    virtual void SetSpeed(CombatPath::SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAccelerationMult, float afDecelerationMult);
    virtual void* GetPathRequest(unsigned int) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;
    virtual BSPathingRequest* GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
protected:
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
public:
    virtual void UpdateDestination() = 0;
    virtual void SetupDestination() = 0;
    virtual void SetupRequest() = 0;
    virtual bool StartRequest() = 0;
    virtual bool QueueRequest() = 0;
    virtual bool BuildPath() = 0;
    virtual CombatPathingRequest* CreateRequest() = 0;
    virtual CombatPathingRequest* CloneRequest() = 0;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void Repath();
    float CalculateSpeed(CombatPath::SPEED aeSpeed) const;
    bool QFlag(int aFlag) const { return Flags.Check(aFlag); }
    void Fail();
    void StopMoving(float afDecelerationMult);
    bool StartRetryWaitTimer();
    void SetState(CombatPath::STATE aeState);
    STATE QState() const { return eState; }

protected:
    void GetSpeedName(char* apSpeedName, unsigned int auiLength) const;
    void UpdateRequest();
    bool UpdateCurrentRequest();
    bool CanRetryPath() const;
    void RetryPath();

public:
    static const float DEFAULT_RADIUS;
    static const float SMALL_RADIUS;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 10
    CombatPath::STATE eState;                                      // 14
    CombatPath::STATE eLastState;                                  // 18
    CombatPath::SPEED eSpeed;                                      // 1c
    AITimer RetryTimer;                                            // 20
    AITimer WaitTimer;                                             // 28
    NiPointer<CombatPathController> spPathController;              // 30
    CombatFlagsT<int> Flags;                                       // 38
};

// src: PC_PDB_2019 0x1411dbc50

bool CombatPath::UpdateCurrentRequest()
{
    CombatHandlePtr<Actor> spactor(hActor);
    CombatPathingRequest* pRequest = GetRequest();
    BSTSmartPointer<CombatPathingRequest> spRequest(pRequest);
    if (!spactor.QObject() || !spactor->UpdatePathingRequest(pRequest))
    {
        STATE eOldState = eState;
        if (eOldState != FAILED)
        {
            eState = FAILED;
            CombatPathController* pController = spPathController;
            while (pController)
            {
                CombatPathController* pNextController = pController->spNextController;
                pController->Fail(this);
                pController = pNextController;
            }
            CombatHandlePtr<Actor> spfailactor(hActor);
            Actor* pActor = spfailactor.QObject();
            if (pActor)
            {
                CombatController* pCombatController = pActor->pCombatController;
                if (pCombatController && !QFlag(0x10))
                {
                    CombatPathStateChangeEvent stateChange(pActor, this, eOldState, eState);
                    pCombatController->Notify(stateChange);
                }
            }
        }
    }
    return eState != FAILED;
}
}   // namespace f4m_1411dbc50
