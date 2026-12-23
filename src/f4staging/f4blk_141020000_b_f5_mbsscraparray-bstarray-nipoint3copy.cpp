// src/f4staging/f4blk_141020000_b_f5_mbsscraparray-bstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14102b7f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14102b7f0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern float DAT_145ac7a08;
extern float DAT_145ad76f4;
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

extern SettingT<GameSettingCollection> fCombatSearchUpdateTime;
extern SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime;
extern SettingT<GameSettingCollection> fCombatSearchSightRadius;

class CombatBlackboard;
class CombatCluster;
class CombatDialogueManager;
class CombatGroupDetectionListener;
class CombatSearchDoor;
class CombatSearchLocation;
class HandleManager;
class Pathing;
class PlayerCharacter : public Actor {};

extern Pathing* DAT_1458cd038;
extern CombatDialogueManager* DAT_145a5c978;
extern PlayerCharacter* DAT_145aa4388;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pObject) pObject->IncRefCount();
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, spObject);
        pObject = spObject.m_pObject;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

struct HandleEntry_14102b7f0 {
    uint32_t uiFlags;
    NiPointer<TESObjectREFR> spRef;
};

struct HandleManager_14102b7f0 {
    BSReadWriteLock lock;
    HandleEntry_14102b7f0 entries[0x200000];
    bool Lookup(uint32_t bits, NiPointer<TESObjectREFR>& out);
};

extern HandleManager_14102b7f0* DAT_1458cfa10;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& apOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& apOut)
{
    apOut = (T*)0;
    if (aHandle.iBits == 0)
        return false;
    HandleManager_14102b7f0* mgr = DAT_1458cfa10;
    mgr->lock.LockForRead();
    uint32_t index = aHandle.iBits & 0x1fffff;
    uint32_t age = (aHandle.iBits >> 21) & 0x3ff;
    HandleEntry_14102b7f0& entry = mgr->entries[index];
    T* resolved = 0;
    if ((entry.uiFlags & 0x3ff) == age && (entry.uiFlags & 0x40000000) != 0)
    {
        resolved = (T*)entry.spRef.m_pObject;
        if (resolved)
            apOut = resolved;
    }
    if (!resolved)
    {
        NiPointer<TESObjectREFR> temp;
        if (mgr->Lookup(aHandle.iBits, temp))
            apOut = (T*)temp.m_pObject;
        else
            aHandle.iBits = 0;
    }
    mgr->lock.UnlockRead();
    return apOut.m_pObject != 0;
}

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

bool FUN_140390d40(const BGSWorldLocation* location);
bool FUN_140daf860(Actor* actor);
bool FUN_140daf7e0(Actor* actor);
void FUN_1407688e0(Pathing* pathing, BSPathingLocation* out, const BGSWorldLocation* center);
void FUN_140768570(Pathing* pathing, BSPathingLocation* out, const Actor* actor);
bool FUN_142489f90(BSPathingLocation* location);
bool FUN_142489a90(BSPathingLocation* location);
void FUN_142489110(BSPathingLocation* out, const NiPoint3* fireLoc, const BSPathingLocation* baseLoc);
void FUN_1424891f0(BSPathingLocation* dst, const BSPathingLocation* src);
void FUN_1424891c0(BSPathingLocation* location);
void FUN_142488de0(BSPathingLocation* dst, const BSPathingLocation* src);
bool FUN_14248e6b0(Pathing* pathing, void* gridMapPtr, void* locations, void* headings);
void FUN_141022e80(CombatDialogueManager* mgr, Actor* speaker, TESObjectREFR* target, int a4, int a5, bool a6, float a7);

template <class T>
struct BSScrapArrayHelper {
    static inline void DestroyElements(T* data, uint32_t count) {
        for (uint32_t i = 0; i < count; ++i)
            FUN_1424891c0(&data[i]);
    }
};

template <>
struct BSScrapArrayHelper<float> {
    static inline void DestroyElements(float*, uint32_t) {}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray(uint32_t uiInitialSize = 0) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, uiInitialSize, sizeof(T));
    }
    ~BSScrapArray() {
        if (data != 0) {
            BSScrapArrayHelper<T>::DestroyElements((T*)data, size);
            Deallocate();
            size = 0;
        }
    }
};

class BSPathingLOSGridMap {
public:
    BSPathingLOSGridMap();
    virtual ~BSPathingLOSGridMap();
    void Initialize(const BSPathingLocation& center, float radius);
    void ClearSeen();

    uint8_t NavMeshToLOSGridMap[0x30];
    float fPercentSeen;
    BSPathingLocation Center;
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    volatile long iRefCount;
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    const BSTSmartPointer& operator=(T* p);
    void Release() {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            if (_InterlockedDecrement(&old->iRefCount) == 0)
                delete old;
        }
    }
    T* pPtr;
};

template <class T>
struct CombatFlagsT {
    bool TestBit(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    T flags;
};

class CombatActor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<unsigned int> Flags;
};

struct BGSEquipIndex {
    BGSEquipIndex() {}
    uint32_t index;
};

BGSEquipIndex* FUN_140dfff60(const Actor* actor, BGSEquipIndex* out);
bool FUN_140e044d0(const Actor* actor, BGSEquipIndex equipIndex, NiPoint3* out);
TESForm* FUN_14040f1d0(const TESObjectREFR* refr);
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* FUN_140d89690(Actor* actor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* out);

class CombatTarget : public CombatActor {
public:
    uint32_t DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
    unsigned short usAttackerCount;
};

class CombatMember : public CombatActor {
public:
    NiPointer<CombatCluster> spCluster;
};

struct EmptyLambda_14102b7f0 {
    uint8_t dummy;
};

class CombatGroup;
CombatTarget* FUN_14102b6d0(CombatGroup* group, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* hTarget);

class CombatGroup {
public:
    void UpdateSearch();
    void ClearSearch();
    void StartSearch();
    bool UpdateSearchArea();
    Actor* FindRandomMember(Actor* exclude) const;
    CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget);
    void FUN_1410366b0(const EmptyLambda_14102b7f0& fn, Actor* exclude);

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    unsigned int uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    unsigned int uiInitializedMemberCount;
    unsigned int uiFleeingMemberCount;
    unsigned int uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

static inline void StartTimer(AITimer& timer, float duration)
{
    timer.fStartTime = DAT_145ac7a08;
    timer.fTargetTime = duration;
}

template <class T>
static inline T* ScrapArrayAddUninitialized(BSScrapArray<T>& arr)
{
    uint32_t idx;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arr);
        idx = arr.AddUninitialized(functor, arr.capacity, sizeof(T));
    }
    if (idx == 0xffffffff)
        return 0;
    return (T*)arr.data + idx;
}

template <class T>
static inline T* ScrapArrayAddNoIdxCheck(BSScrapArray<T>& arr)
{
    uint32_t idx;
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arr);
        idx = arr.AddUninitialized(functor, arr.capacity, sizeof(T));
    }
    return (T*)arr.data + idx;
}

// src: PC_PDB_2019 0x14102b7f0
void CombatGroup::UpdateSearch()
{
    if (uiInitializedMemberCount != 0)
    {
        bool clearSearch = false;
        if (TargetArray.size == 0 || uiFleeingMemberCount >= uiInitializedMemberCount)
            clearSearch = true;
        if (uiSearchCount > 0)
        {
            if (clearSearch)
            {
                ClearSearch();
            }
            else
            {
                const uint32_t targetCount = TargetArray.size;
                for (uint32_t i = 0; i < targetCount; ++i)
                {
                    if (!((CombatTarget*)TargetArray.data)[i].Flags.TestBit(17))
                    {
                        ClearSearch();
                        EmptyLambda_14102b7f0 fn;
                        FUN_1410366b0(fn, 0);
                        break;
                    }
                }
            }
        }
        else if (!clearSearch)
        {
            uint32_t lostCount = 0;
            uint32_t attackerTargetCount = 0;
            for (uint32_t i = 0; i < TargetArray.size; ++i)
            {
                if (((CombatTarget*)TargetArray.data)[i].Flags.TestBit(17))
                    ++lostCount;
                if (((CombatTarget*)TargetArray.data)[i].usAttackerCount != 0)
                    ++attackerTargetCount;
            }
            if (attackerTargetCount != 0 && lostCount == TargetArray.size)
                StartSearch();
        }
    }

    if (uiSearchCount > 0)
    {
        CombatHandlePtr<Actor> spsearchingMember(hSearchingMember);
        if (!spsearchingMember || FUN_140daf860(spsearchingMember) || !FUN_140daf7e0(spsearchingMember))
            hSearchingMember.iBits = DAT_1438cce04.iBits;

        if (DAT_145ac7a08 - SearchUpdateTimer.fStartTime >= SearchUpdateTimer.fTargetTime)
        {
            BSTSmartPointer<BSPathingLOSGridMap, ::BSTSmartPointerIntrusiveRefCount>& gridMap = spPathingLOSGridMap;
            if (gridMap.pPtr != 0 && gridMap.pPtr->fPercentSeen > 0.99f)
            {
                gridMap.pPtr->ClearSeen();
                ++uiSearchCount;
                SearchAreaUpdateTimer.fTargetTime = -1.0f;
            }

            bool areaUpdated = false;
            if (DAT_145ac7a08 - SearchAreaUpdateTimer.fStartTime >= SearchAreaUpdateTimer.fTargetTime)
            {
                areaUpdated = UpdateSearchArea();
                StartTimer(SearchAreaUpdateTimer, fCombatSearchAreaUpdateTime.Float());
            }

            if (FUN_140390d40(&SearchCenter))
            {
                if (gridMap.pPtr == 0 || areaUpdated)
                {
                    BSPathingLocation searchPathingCenter;
                    FUN_1407688e0(DAT_1458cd038, &searchPathingCenter, &SearchCenter);
                    if (FUN_142489f90(&searchPathingCenter))
                    {
                        if (gridMap.pPtr == 0)
                        {
                            BSPathingLOSGridMap* created = new BSPathingLOSGridMap();
                            gridMap = created;
                        }
                        searchPathingCenter.Location = SearchCenter.Point;
                        gridMap.pPtr->Initialize(searchPathingCenter, fSearchRadius);
                        gridMap.pPtr->fSightRadius = fCombatSearchSightRadius.Float();
                    }
                    FUN_1424891c0(&searchPathingCenter);
                }
            }
            else
            {
                gridMap.Release();
            }

            if (gridMap.pPtr != 0)
            {
                const BSTArray<CombatMember, BSTArrayHeapAllocator>& members = MemberArray;
                const uint32_t memberCount = members.size;
                BSScrapArray<BSPathingLocation> memberLocationArray(memberCount);
                BSScrapArray<float> memberHeadingArray(memberCount);

                for (uint32_t i = 0; i < memberCount; ++i)
                {
                    const CombatMember& entry = ((CombatMember*)members.data)[i];
                    CombatHandlePtr<Actor> spmember(entry.hActor);
                    Actor* member = spmember;
                    if (member == 0)
                        continue;
                    TESForm* searchSpace = SearchCenter.pSpace;
                    if (FUN_14040f1d0(member) != searchSpace)
                        continue;
                    BSPathingLocation memberPathingLocation;
                    FUN_140768570(DAT_1458cd038, &memberPathingLocation, member);
                    if (FUN_142489a90(&memberPathingLocation))
                    {
                        if (member->nStance >= 2 && member->nStance <= 5 &&
                            (member->nGunState == 6 || member->nGunState == 8))
                        {
                            BGSEquipIndex equipIndex;
                            NiPoint3 currentFireLocation;
                            if (FUN_140e044d0(member, *FUN_140dfff60(member, &equipIndex), &currentFireLocation))
                            {
                                BSPathingLocation coverPathingLocation;
                                FUN_142489110(&coverPathingLocation, &currentFireLocation, &memberPathingLocation);
                                if (FUN_142489a90(&coverPathingLocation))
                                    FUN_1424891f0(&memberPathingLocation, &coverPathingLocation);
                                FUN_1424891c0(&coverPathingLocation);
                            }
                        }
                        if (BSPathingLocation* dst = ScrapArrayAddUninitialized(memberLocationArray))
                            FUN_142488de0(dst, &memberPathingLocation);
                        typedef float (__fastcall* GetHeadingFn)(Actor*);
                        float heading = fmodf((*(GetHeadingFn**)member)[0x728 / 8](member), DAT_145ad76f4);
                        if (heading < 0.0f)
                            heading += DAT_145ad76f4;
                        if (float* headDst = ScrapArrayAddNoIdxCheck(memberHeadingArray))
                            *headDst = heading;
                    }
                    FUN_1424891c0(&memberPathingLocation);
                }
                if (memberLocationArray.size != 0)
                    FUN_14248e6b0(DAT_1458cd038, &gridMap, &memberLocationArray, &memberHeadingArray);
            }

            StartTimer(SearchUpdateTimer, fCombatSearchUpdateTime.Float());

            uint32_t hasTime = 1;
            Actor* randomMember = FindRandomMember(DAT_145aa4388);
            if (randomMember != 0)
            {
                CombatHandlePtr<Actor> sptarget(randomMember->hCurrentCombatTarget);
                Actor* targetActor = sptarget;
                if (targetActor != 0)
                {
                    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actorHandle;
                    CombatTarget* combatTarget = FUN_14102b6d0(this, (const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*)FUN_140d89690(targetActor, &actorHandle));
                    if (combatTarget != 0)
                    {
                        if (combatTarget->fLastDetectedTimeStamp.fTimeStamp == -FLT_MAX &&
                            combatTarget->fLastAttackTimeStamp.fTimeStamp == -FLT_MAX)
                            hasTime = 0;
                        FUN_141022e80(DAT_145a5c978, randomMember, targetActor, 5, (((uint8_t)hasTime) ? 1 : 0) + 0x3f, false, -1.0f);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14102b7f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
