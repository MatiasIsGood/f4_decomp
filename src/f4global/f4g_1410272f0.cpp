#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Actor.h"

class HandleManager;
template<class T>
__forceinline T* arr_begin(BSTArray<T, BSTArrayHeapAllocator>& ar) {
    if (!ar.size) return 0;
    return static_cast<T*>(ar.data);
}
template<class T>
__forceinline T* arr_end(BSTArray<T, BSTArrayHeapAllocator>& ar) {
    if (!ar.size) return 0;
    return static_cast<T*>(ar.data) + ar.size;
}


template<class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template<class T0, class T1> class BSTArray;
class CombatGroup;
class CombatBlackboard;
class CombatTarget
{
public:
    unsigned char pad_0000[0xd0];
};
struct TIter { CombatTarget* p; TIter(CombatTarget* x) : p(x) {} };
class CombatCluster;
class CombatSearchLocation;
class CombatSearchDoor;

class BSPathingLOSGridMap
{
public:
    BSPathingLOSGridMap();
    void CopyTo(BSPathingLOSGridMap& arDest) const;
    virtual ~BSPathingLOSGridMap();
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() { if (_InterlockedDecrement(&uiRefCount) == 0) delete this; }
    unsigned char pad_0008[0x78];
    long uiRefCount;
    unsigned char pad_0084[4];
};

struct BSPathingLOSGridMapSmartPtr
{
    BSPathingLOSGridMapSmartPtr& operator=(BSPathingLOSGridMap* apNew)
    {
        BSPathingLOSGridMap* pOld = pObject;
        if (apNew != pOld) {
            if (apNew)
                apNew->IncRef();
            pObject = apNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    BSPathingLOSGridMap* operator->() const { return pObject; }
    BSPathingLOSGridMap& operator*() const { return *pObject; }
    operator bool() const { return pObject != 0; }
    BSPathingLOSGridMap* pObject;
};

struct CopyHandle {
    unsigned int iBits;
    CopyHandle() {}
    CopyHandle(const CopyHandle& o) : iBits(o.iBits) {}
};
__forceinline bool MatchHandle(const unsigned int& arMemberBits, CopyHandle ah) {
    return arMemberBits == ah.iBits;
}
class CombatMember
{
public:
    void MergeData(const CombatMember& arOther);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned char pad_0004[0x14];
};

struct BSTObjectArenaScrapAlloc { };

template<class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

template<class T, class A, int N>
class BSTObjectArena
{
public:
    struct Chunk
    {
        T items[N];
        Chunk* pNext;
    };
    struct Iterator
    {
        Iterator(T* apCur, Chunk* apChunk) : pCur(apCur), pChunk(apChunk) {}
        T* pCur;
        Chunk* pChunk;
        void Advance()
        {
            Chunk* pOld = pChunk;
            ++pCur;
            if (pCur >= pOld->items + N) {
                pChunk = pOld->pNext;
                if (pChunk)
                    pCur = reinterpret_cast<T*>(pChunk);
            }
        }
    };
    T* Normalize(T* apPos) const
    {
        Chunk* pLast = pLastChunk;
        if (pLast) {
            if (apPos >= pLast->items + N) {
                if (pLast->pNext)
                    apPos = reinterpret_cast<T*>(pLast->pNext);
            }
        }
        return apPos;
    }
    Iterator GetBegin() const
    {
        return pBegin == pEnd ? Iterator(Normalize(pEnd), 0) : Iterator(pFirstChunk ? pBegin : 0, pFirstChunk);
    }
    T* GetEnd() const { return Normalize(pEnd); }

    unsigned char pad_0000[8];
    Chunk* pFirstChunk;
    unsigned char pad_0010[8];
    Chunk* pLastChunk;
    unsigned char pad_0020[8];
    T* pEnd;
    T* pBegin;
};

typedef BSTTuple<Actor*, CombatMember*> ActorMember;
typedef BSTObjectArena<ActorMember, BSTObjectArenaScrapAlloc, 32> MemberArena;

class CombatManager
{
public:
    CombatGroup* CreateCombatGroup();
};

class BSPathingLOSGridMapPtr
{
public:
    BSPathingLOSGridMap* pPtr;
};

struct WorldLocation
{
    WorldLocation& operator=(const WorldLocation& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        cell = arOther.cell;
        return *this;
    }
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int pad;
    unsigned long long cell;
};

class CombatGroup
{
public:
    CombatGroup* SplitGroup(const MemberArena& arCombatMemberArena);
    bool AddMember(Actor* apActor);
    bool CopyTarget(const CombatTarget& arTarget);
    __forceinline const WorldLocation& GetSearchCenter() const { return SearchCenter; }
    __forceinline WorldLocation& GetSearchCenterMut() { return SearchCenter; }

private:
    void RemoveMember(unsigned int auiIndex);
public:
    unsigned char pad_0000[8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    unsigned char pad_0038[8];
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    unsigned char pad_0058[0x20];
    CombatBlackboard* pCombatBlackboard;
    unsigned char pad_0080[0x18];
    unsigned int uiSearchCount;
    unsigned char pad_009c[4];
    BSPathingLOSGridMapSmartPtr spPathingLOSGridMap;
    unsigned long long SearchUpdateTimer;
    unsigned long long SearchAreaUpdateTimer;
    unsigned int fSearchStartedTimeStamp;
    unsigned int hSearchingMember;
    WorldLocation SearchCenter;
    unsigned char pad_00d8[8];
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    unsigned char pad_0110[0xc];
    char cCombatMusicState;
    unsigned char pad_011d[3];
    BSReadWriteLock Lock;
};

extern CombatManager* DAT_1459d9dc8;

void FUN_141b109b0(BSReadWriteLock* apLock);
void FUN_141b10c00(BSReadWriteLock* apLock);
bool FUN_140023740(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle, Actor*& arPtr);

struct ActorSmartPtr
{
    Actor* pObject;
    Actor* pCopy;
};
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* FUN_140d89690(Actor* apActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apOut);
void FUN_1400229c0(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apOut, Actor* apActor);
void FUN_141034510(const BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>* apSrc, BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>* apDst);
void FUN_1410341e0(const BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>* apSrc, BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>* apDst);
void FUN_141035390(BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>* apArray, void* apFunctor);
void FUN_1410015c0(CombatBlackboard* apDst, const CombatBlackboard* apSrc);
extern unsigned int DAT_1438cce04;

struct WriteLockGuard
{
    BSReadWriteLock* pLock;
    WriteLockGuard(BSReadWriteLock* apLock) : pLock(apLock) { FUN_141b109b0(apLock); }
    ~WriteLockGuard() { if (pLock) FUN_141b10c00(pLock); }
};

struct ClusterLambda { CombatGroup** ppGroup; };
struct ClusterLambdaRef { ClusterLambda* pLambda; };

// src: PC_PDB_2019 0x1410272f0
CombatGroup* CombatGroup::SplitGroup(const MemberArena& arCombatMemberArena)
{
    WriteLockGuard lock(&Lock);
    CombatGroup* pnewGroup = DAT_1459d9dc8->CreateCombatGroup();

    MemberArena::Iterator it = arCombatMemberArena.GetBegin();
    ActorMember* pStop = arCombatMemberArena.GetEnd();
    while (it.pCur != pStop) {
        CombatGroup* pGroup = pnewGroup;
        CombatMember* pMember = it.pCur->second;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMember = pMember->hActor;
        ActorSmartPtr spActor;
        spActor.pObject = 0;
        FUN_140023740(hMember, spActor.pObject);
        Actor* pActor = spActor.pObject;
        spActor.pCopy = pActor;
        if (pActor) {
            if (pGroup->AddMember(pActor)) {
                (*reinterpret_cast<void (**)(Actor*, CombatGroup*)>(*reinterpret_cast<char**>(pActor) + 0x798))(pActor, pGroup);
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTmp;
                BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* phActor = FUN_140d89690(pActor, &hTmp);
                unsigned int uiIndex = 0xffffffffu;
                for (unsigned int i = 0; i < pGroup->MemberArray.size && uiIndex == 0xffffffffu; ++i) {
                    if (MatchHandle(static_cast<CombatMember*>(pGroup->MemberArray.data)[i].hActor.iBits, *reinterpret_cast<const CopyHandle*>(phActor)))
                        uiIndex = i;
                }
                if (uiIndex < pGroup->MemberArray.size) {
                    CombatMember* pDest = &static_cast<CombatMember*>(pGroup->MemberArray.data)[uiIndex];
                    if (pDest)
                        pDest->MergeData(*pMember);
                }
            }
            pActor->DecRefCount();
        }
        it.Advance();
    }

    pnewGroup->cCombatMusicState = cCombatMusicState;
    pnewGroup->uiSearchCount = uiSearchCount;
    pnewGroup->SearchUpdateTimer = SearchUpdateTimer;
    pnewGroup->SearchAreaUpdateTimer = SearchAreaUpdateTimer;
    pnewGroup->fSearchStartedTimeStamp = fSearchStartedTimeStamp;
    const CombatGroup* __restrict pSrc = this;
    pnewGroup->GetSearchCenterMut() = pSrc->GetSearchCenter();
    FUN_141034510(&SearchLocations, &pnewGroup->SearchLocations);
    FUN_1410341e0(&SearchTeleportDoors, &pnewGroup->SearchTeleportDoors);

    if (spPathingLOSGridMap) {
        pnewGroup->spPathingLOSGridMap = new BSPathingLOSGridMap();
        spPathingLOSGridMap->CopyTo(*pnewGroup->spPathingLOSGridMap);
    }

    ClusterLambda lambda = { &pnewGroup };
    ClusterLambdaRef ref = { &lambda };
    FUN_141035390(&ClusterArray, &ref);
    FUN_1410015c0(pnewGroup->pCombatBlackboard, pCombatBlackboard);

    {
        TIter itT(arr_begin(TargetArray));
        TIter itTEnd(arr_end(TargetArray));
        for (; itT.p != itTEnd.p; ++itT.p)
            pnewGroup->CopyTarget(*itT.p);
    }

    MemberArena::Iterator it2 = arCombatMemberArena.GetBegin();
    ActorMember* pStop2 = arCombatMemberArena.GetEnd();
    while (it2.pCur != pStop2) {
        Actor* pActor = it2.pCur->first;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
        if (pActor && (pActor->m_uiRefCount & 0x3ff) == 0)
            hActor.iBits = DAT_1438cce04;
        else
            FUN_1400229c0(&hActor, pActor);
        for (unsigned int i = 0; i < MemberArray.size; ++i) {
            if (static_cast<CombatMember*>(MemberArray.data)[i].hActor.iBits == hActor.iBits) {
                RemoveMember(i);
                break;
            }
        }
        it2.Advance();
    }
    return pnewGroup;
}
