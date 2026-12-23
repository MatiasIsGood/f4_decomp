// src: PC_PDB_2019 0x140f0a3e0
#include "f4_common.h"
#include "Actor.h"
#include "BSSimpleList.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"

// Collects the crimes whose yield window has passed: each one is taken off
// its global list and the victim's player crime list, the victim and the
// crime's faction stop being hostile to the player, and the crime is returned
// in a newly allocated list.

inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class Crime;

class ExtraDataList
{
public:
    BSSimpleList<Crime*>* GetPlayerCrimeList();
};

class TESFaction
{
public:
    void SetPCAnEnemy(bool abEnemy, bool abResetCrime);
};

void FUN_140d87870(Actor* apActor, bool abAngry);
void FUN_1400aa840(BSSimpleList<Crime*>* apNode);

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

class HandleManager;

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: forced inline: the lookup is expanded in the caller, as in the game
    static __forceinline bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

extern float DAT_145ac7a08;

inline float GetTimeElapsed(AITimeStamp aStamp)
{
    return DAT_145ac7a08 - aStamp.fTimeStamp;
}

class Crime
{
public:
    uint64_t unk00;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVictim;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCriminal;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    AITimeStamp YieldStamp;
    uint64_t unk58;
    TESFaction* pFaction;
};

// Q14: the simple list's inline members, written over the shared node type
struct CrimeList : public BSSimpleList<Crime*>
{
    CrimeList() { m_item = 0; m_pkNext = 0; }
    CrimeList(Crime* const& apItem) { m_item = apItem; m_pkNext = 0; }

    static void DeleteNode(BSSimpleList<Crime*>* apNode)
    {
        FUN_1400aa840(apNode);
        operator delete(apNode);
    }

    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void AddHead(Crime* const& apItem)
    {
        // Q14: the head item is stored in each branch, which decides the saved-register seating in the caller
        if (m_item)
        {
            BSSimpleList<Crime*>* pNode = new CrimeList(m_item);
            pNode->m_pkNext = m_pkNext;
            m_pkNext = pNode;
            m_item = apItem;
        }
        else
        {
            m_item = apItem;
        }
    }

    void RemoveHead()
    {
        BSSimpleList<Crime*>* pNext = m_pkNext;
        if (pNext)
        {
            m_pkNext = pNext->m_pkNext;
            m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            DeleteNode(pNext);
        }
        else
        {
            m_item = 0;
        }
    }

    void Remove(Crime* const& apItem)
    {
        if (IsEmpty())
            return;
        BSSimpleList<Crime*>* pNode = this;
        BSSimpleList<Crime*>* pPrev = this;
        while (pNode && pNode->m_item != apItem)
        {
            pPrev = pNode;
            pNode = pNode->m_pkNext;
        }
        if (pNode)
        {
            if (pNode == this)
            {
                BSSimpleList<Crime*>* pNext = m_pkNext;
                if (pNext)
                {
                    m_pkNext = pNext->m_pkNext;
                    m_item = pNext->m_item;
                    pNext->m_pkNext = 0;
                    DeleteNode(pNext);
                }
                else
                {
                    m_item = 0;
                }
            }
            else
            {
                pPrev->m_pkNext = pNode->m_pkNext;
                pNode->m_pkNext = 0;
                DeleteNode(pNode);
            }
        }
    }
};

struct PositionPlayerEvent;

class ProcessLists
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSSimpleList<Crime*>* RemoveCrimesForYieldCheck(float afTime);
    bool IsEnemyFactionofOtherCrime(TESFaction* apFaction, Crime* apCrime);

    void* MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> LowActorHandleArray;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MiddleHighActorHandleArray;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MiddleLowActorHandleArray;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* AllProcessArrays[4];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];
};

extern ProcessLists* DAT_1458cee98;

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

BSSimpleList<Crime*>* ProcessLists::RemoveCrimesForYieldCheck(float afTime)
{
    BSSimpleList<Crime*>* pYieldList = 0;
    for (BSSimpleList<Crime*>* pNode : GlobalCrimeListArray)
    {
        BSSimpleList<Crime*>* pPrev = 0;
        while (pNode && !static_cast<CrimeList*>(pNode)->IsEmpty())
        {
            Crime* pCrime = pNode->m_item;
            if (!(GetTimeElapsed(pCrime->YieldStamp) > afTime))
            {
            NiPointer<TESObjectREFR> spVictim;
            Actor* pVictim = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pCrime->hVictim, spVictim) ? AsActor(spVictim) : 0;
            if (pVictim)
            {
                TESFaction* pFaction = pCrime->pFaction;
                if (pFaction && !DAT_1458cee98->IsEnemyFactionofOtherCrime(pFaction, pCrime))
                    pFaction->SetPCAnEnemy(false, false);
                BSSimpleList<Crime*>* pPlayerCrimes = pVictim->spExtraList.pPtr->GetPlayerCrimeList();
                if (pPlayerCrimes)
                    static_cast<CrimeList*>(pPlayerCrimes)->Remove(pCrime);
                FUN_140d87870(pVictim, false);
                if (pCrime->pFaction)
                    pCrime->pFaction->SetPCAnEnemy(false, false);
                if (pPrev)
                {
                    static_cast<CrimeList*>(pPrev)->Remove(pCrime);
                    pNode = pPrev->m_pkNext;
                }
                else
                {
                    static_cast<CrimeList*>(pNode)->Remove(pCrime);
                }
                if (!pYieldList)
                    pYieldList = new CrimeList;
                static_cast<CrimeList*>(pYieldList)->AddHead(pCrime);
            }
            else
            {
                pPrev = pNode;
                pNode = pNode->m_pkNext;
            }
            }
            else
            {
                pPrev = pNode;
                pNode = pNode->m_pkNext;
            }
        }
    }
    return pYieldList;
}
