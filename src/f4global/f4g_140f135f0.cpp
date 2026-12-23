// src: PC_PDB_2019 0x140f135f0
// <lambda_461d7bad8322c7c51e9bcb07ab552659>::operator() - Game/ai/ProcessLists.cpp
// For one actor whose package locations wait on a path: pop the pathing message,
// place the actor at the closest point found, then clear its initializing flag.

#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSHandleRefObject.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include <stdlib.h>

class HandleManager;
class TESWorldSpace;
class BSPathingCell;
class BSActorPathingMessage;

struct BSHandleEntry
{
    BSHandleRefObject* pObject;
    uint32_t uiFlags;
};
extern BSHandleEntry DAT_1438cd030[];

template <class T, class U>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class U>
bool BSPointerHandleManagerInterface<T, U>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
    NiPointer<T>& spSmartPointerOut)
{
    uint32_t uiHandle = aHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        spSmartPointerOut = pObj ? static_cast<T*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
        {
            T* p = static_cast<T*>(spSmartPointerOut);
            if (p && (static_cast<uint32_t>(static_cast<BSHandleRefObject*>(p)->m_uiRefCount) >> 11) == uiIndex)
            {
                return static_cast<T*>(spSmartPointerOut) != 0;
            }
        }
        spSmartPointerOut = 0;
        return static_cast<T*>(spSmartPointerOut) != 0;
    }
    spSmartPointerOut = 0;
    return static_cast<T*>(spSmartPointerOut) != 0;
}

class BSActorPathingMessageQueue
{
public:
    bool TryPop(BSActorPathingMessage& arMessage);
};

// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    float GetZAngle(const NiPoint3& arLocation, float afMaxAngle) const;
    float GetZAngle(float afMaxAngle) const { return GetZAngle(Location.Location, afMaxAngle); }

    NiPoint3 TargetPoint;   // 0x0
    float fTargetAngleTolerance;   // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;   // 0x40
    float fGoalRadius;   // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
};

// src: PC_PDB_2019 BSPathingRequest (only the goal is used here)
class BSPathingRequest
{
public:
    unsigned char StartData[0x48];   // 0x0: vtable, reference count and the BSPathingStart
    BSPathingGoal Goal;   // 0x48
};

class PathingCell
{
public:
    TESObjectCELL* GetCell() const;
    TESWorldSpace* GetWorldSpace() const;
};

const BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>& FUN_142489a50(const BSPathingLocation* apLocation);
void FUN_140d89200(Actor* apActor, const NiPoint3& arLocation, float afAngle, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

class BSPathManager;
extern BSPathManager DAT_1458cd0a8;
extern unsigned int DAT_1458cd0c8;
extern const float DAT_142c48d68;
void FUN_1424a4830(BSPathManager* apManager);
void FUN_142b51850();

class BSPathManager
{
public:
    bool QPaused();
};

template <class T>
struct ProcessListsSmartPointer
{
    T* pPtr;
};

struct PackageLocationsAwaitingPaths
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    ProcessListsSmartPointer<BSPathingRequest> spRequest;
    ProcessListsSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
};

struct ActorVTable
{
    void* precedingSlots[199];
    float (*GetHeading)(Actor* apActor);
};

static inline AIProcess* GetProcess(Actor* apActor)
{
    return apActor->pCurrentProcess;
}

struct lambda_461d7bad8322c7c51e9bcb07ab552659
{
    BSActorPathingMessage* pMessage;

    int operator()(const PackageLocationsAwaitingPaths& i, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140f135f0
int lambda_461d7bad8322c7c51e9bcb07ab552659::operator()(const PackageLocationsAwaitingPaths& i, bool& abRemove) const
{
    AIProcess* pProcess = 0;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(i.hActor, spActor);
    Actor* pActor = spActor;
    if (pActor)
    {
        if (i.spMessageQueue.pPtr->TryPop(*pMessage))
        {
            BSPathingRequest* pRequest = i.spRequest.pPtr;
            const BSPathingLocation& rLoc = pRequest->Goal.Location;
            if (static_cast<unsigned char>(rLoc.uiFlags & 2) <= 0)
            {
                float fAngle;
                if ((pRequest->Goal.Location.uiClientData & 0xc) == 4)
                    fAngle = pRequest->Goal.GetZAngle(DAT_142c48d68);
                else
                    fAngle = (*reinterpret_cast<ActorVTable**>(pActor))->GetHeading(pActor);

                BSPathingCell* pPathingCell = FUN_142489a50(&rLoc).pPtr;
                TESObjectCELL* pCell = 0;
                TESWorldSpace* pWorldSpace = 0;
                if (pPathingCell)
                {
                    pCell = reinterpret_cast<PathingCell*>(pPathingCell)->GetCell();
                    pWorldSpace = reinterpret_cast<PathingCell*>(pPathingCell)->GetWorldSpace();
                }
                FUN_140d89200(pActor, rLoc.Location, fAngle, pCell, pWorldSpace);
            }
            abRemove = true;
        }
        else
        {
            if (!(DAT_1458cd0c8 & 1))
            {
                DAT_1458cd0c8 |= 1;
                FUN_1424a4830(&DAT_1458cd0a8);
                atexit(FUN_142b51850);
            }
            abRemove = DAT_1458cd0a8.QPaused();
        }
    }
    else
    {
        abRemove = true;
    }

    if (abRemove)
    {
        NiPointer<Actor> spRemoveActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(i.hActor, spRemoveActor);
        pProcess = spRemoveActor ? GetProcess(spRemoveActor) : 0;
        if (pProcess)
            pProcess->InitializingPosition = false;
    }
    return 1;
}
