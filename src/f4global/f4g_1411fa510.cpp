// src: PC_PDB_2019 0x1411fa510
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

extern float DAT_145ac7a08;
extern const float DAT_143724668;
extern const float DAT_1437246b0;
extern const float DAT_1437246c8;
extern const float DAT_1437246e0;
extern const float DAT_1437246f8;
extern const float DAT_143724710;
extern const float DAT_143724728;
extern const float DAT_143724740;
extern const float DAT_143724758;
extern const float DAT_143724770;
extern const float DAT_143724788;

class BSNavmeshInfo;
class BSTArrayHeapAllocator;
template <class T0, class T1> class BSTArray;

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& arOther);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

template <class T>
class NiPointer
{
public:
    __forceinline NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    __forceinline NiPointer& operator=(T* p)
    {
        if (m_pObject != p)
        {
            if (p)
                p->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = p;
        }
        return *this;
    }
    __forceinline operator T*() const { return m_pObject; }
    __forceinline T* operator->() const { return m_pObject; }
    __forceinline T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

struct PaddedActorPtr
{
    NiPointer<Actor> sp;
    unsigned long long pad;
};
template <class T>
class CombatFlagsT
{
public:
    __forceinline bool TestBit(int bit) const
    {
        return (static_cast<unsigned char>(static_cast<unsigned int>(flags) >> bit) & 1) != 0;
    }
    __forceinline void SetFlag(T flag) { flags |= flag; }
    __forceinline void ClearFlag(T flag) { flags &= ~flag; }

    T flags;
};

class __declspec(novtable) CombatObject
{
public:
    virtual ~CombatObject();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    unsigned int uiFlags;
};

class CombatAimController : public CombatObject
{
public:
    void ClearAim();
    unsigned char unk10[0x24];
    CombatFlagsT<int> Flags;
};

class CombatController;
extern void FUN_14089ed40(CombatController* apController, int aeStance);

class CombatPathController;

class CombatPath : public CombatObject
{
public:
    enum STATE { STATE_NONE = 0 };
    enum SPEED { SPEED_WALK = 0, SPEED_RUN = 1 };

    float GetPathDistance() const;
    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed);

    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void SetSpeed(float afSpeed);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class __declspec(novtable) CombatPathController : public CombatObject
{
public:
    virtual void Update(CombatPath* apPath) = 0;
    unsigned char unk10[0x8];
};

class CombatFollowTargetPathController : public CombatPathController
{
public:
    virtual void Update(CombatPath* apPath);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    float fDistance;
    AITimer UpdateTimer;
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
};

class CombatPathingSolution
{
public:
    __forceinline CombatPathingSolution() : spSolution(0), fUnk08(0.0f) {}
    __forceinline ~CombatPathingSolution()
    {
        BSPathingSolution* p = spSolution;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
        {
            p->~BSPathingSolution();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    BSPathingSolution* spSolution;
    float fUnk08;
};

class Pathing
{
public:
    static Pathing* QInstancePtr() { return pinstanceS; }
    BSPathingLocation MakePathingLocation(const Actor* apActor);

    static Pathing* pinstanceS;
};
extern Pathing* DAT_1458cd038;

template <class THandle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager {};
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB);
};

float CalculateRelativeSpeed(const Actor& arActorA, const Actor& arActorB);

class CombatPathUtilities
{
public:
    static bool GetCurrentPath(Actor& arActor, CombatPathingSolution& arSolution);
    static bool CheckLocationNearPath(const CombatPathingSolution& arSolution, BSPathingLocation& arLocation, float afRadius, NiPoint3& arOut);
    __forceinline static bool CheckLocationNearPathWrap(const CombatPathingSolution& arSolution, const BSPathingLocation& arLocation, float afRadius, NiPoint3& arOut)
    {
        BSPathingLocation loc(arLocation);
        return CheckLocationNearPath(arSolution, loc, afRadius, arOut);
    }
};

// src: PC_PDB_2019 0x1411fa510
void CombatFollowTargetPathController::Update(CombatPath* apPath)
{
    if (DAT_145ac7a08 - UpdateTimer.fStartTime < UpdateTimer.fTargetTime)
        return;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorCopy;
    hActorCopy = apPath->hActor;
    PaddedActorPtr spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorCopy, spactor.sp);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetCopy;
    hTargetCopy = hTarget;
    PaddedActorPtr sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTargetCopy, sptarget.sp);

    
    if (Actor* pactor = spactor.sp)
    {
        if (Actor* ptarget = sptarget.sp)
        {
        if (!Flags.TestBit(0))
        {
            float extra = CalculateRelativeSpeed(*pactor, *ptarget);
            extra = (extra > 0.0f) ? extra : 0.0f;

            float distSq = CombatUtilities::CalculateDistanceSquared(pactor, ptarget);
            float pathDist = 0.0f;
            if (distSq >= fDistance * fDistance)
                pathDist = apPath->GetPathDistance();

            float denom = DAT_1437246b0;
            float speedA = CombatPath::CalculateSpeed(pactor, apPath->eSpeed);
            float speedB = CombatPath::CalculateSpeed(pactor, CombatPath::SPEED_RUN);
            float speed = pathDist / denom + extra;
            if (speed <= speedA)
                speedA = (speed < speedB) ? speedB : speed;
            apPath->SetSpeed(speedA);

            if (pathDist < (Flags.TestBit(1) ? DAT_143724728 : DAT_143724710))
                Flags.SetFlag(2);
            else
                Flags.ClearFlag(2);

            if (pathDist < (Flags.TestBit(2) ? DAT_1437246f8 : DAT_1437246e0))
                Flags.SetFlag(4);
            else
                Flags.ClearFlag(4);

            bool inCombat = Flags.TestBit(2) && ((static_cast<const ActorState*>(ptarget)->nStance - 2 <= 3) || ptarget->nStance == 1);
            if (pactor->pCombatController)
            {
                bool actorCombat = (pactor->nStance == 1);
                if (inCombat != actorCombat)
                    FUN_14089ed40(pactor->pCombatController, inCombat ? 2 : 1);
            }

            bool clearAim = Flags.TestBit(1) && static_cast<int>(ptarget->nWeaponState) >= 3;
            if (spAimController)
            {
                if (!spAimController->Flags.TestBit(1) != clearAim)
                {
                    if (clearAim)
                        spAimController->Flags.ClearFlag(2);
                    else
                    {
                        CombatAimController* aim = spAimController;
                        aim->Flags.SetFlag(2);
                        aim->ClearAim();
                    }
                }
            }
        }
        else
        {
            CombatPathingSolution path;
            const float fZero = 0.0f;
            float distSq = CombatUtilities::CalculateDistanceSquared(pactor, ptarget);
            float dist = sqrtf(distSq) - fDistance;
            dist = (dist > fZero) ? dist : fZero;

            NiPoint3 nearPt;
            if (dist > DAT_143724758 && CombatPathUtilities::GetCurrentPath(*pactor, path) && CombatPathUtilities::CheckLocationNearPathWrap(path, DAT_1458cd038->MakePathingLocation(ptarget), DAT_143724740 + fDistance, nearPt))
            {
                dist = fZero;
            }
            else
            {
                IMovementState* state = static_cast<ActorState*>(ptarget);
                typedef float (*GetCurSpeedFn)(IMovementState*);
                float curSpeed = (*reinterpret_cast<GetCurSpeedFn**>(state))[7](state);
                if (curSpeed < DAT_143724770)
                    dist += DAT_143724788;
            }

            CombatPath::SPEED eSpeed = apPath->eSpeed;
            float denom2 = DAT_1437246c8;
            float minSpeed = CombatPath::CalculateSpeed(pactor, CombatPath::SPEED_RUN);
            float targetSpeed = CombatPath::CalculateSpeed(pactor, eSpeed);
            float adjusted = targetSpeed - dist / denom2;
            adjusted = (adjusted > minSpeed) ? adjusted : minSpeed;
            apPath->SetSpeed(adjusted);
        }
    }
        }

    float targetTime = DAT_143724668;
    float startTime = DAT_145ac7a08;
    UpdateTimer.fStartTime = startTime;
    UpdateTimer.fTargetTime = targetTime;
}
