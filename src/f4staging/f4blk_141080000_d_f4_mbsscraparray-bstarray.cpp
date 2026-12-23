// src/f4staging/f4blk_141080000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"

// @f4 0x14108db50
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14108db50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
};

class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

// A smart pointer that releases its object when it goes away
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
    bool operator==(const NiPointer& arRhs) const { return m_pObject == arRhs.m_pObject; }
    T* m_pObject;
};

// CombatHandlePtr releases an actor itself, through the actor's handle reference object
template <>
class NiPointer<Actor>
{
public:
    NiPointer() : m_pObject(0) {}
    Actor* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? DAT_1438cce04 : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static __forceinline CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
};

// The engine's dynamic array with the element destructors and the allocator release of its Clear and destructor
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    void Clear(bool abFreeMemory = false)
    {
        if (data)
        {
            T* pData = static_cast<T*>(data);
            const unsigned int uiSize = size;
            for (unsigned int uiIndex = 0; uiIndex < uiSize; uiIndex++)
                pData[uiIndex].~T();
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    ~BSTArray()
    {
        Clear(true);
    }

    // The position of the item apItem points to, or false when it is not in the array
    template <class TO>
    __forceinline bool GetIndexOf(const TO* apItem, unsigned int& arIndex) const
    {
        arIndex = -1;
        for (unsigned int uiIndex = 0; uiIndex < size && arIndex == -1; uiIndex++)
        {
            if (static_cast<const T*>(data)[uiIndex].m_pObject == apItem)
                arIndex = uiIndex;
        }
        return arIndex != -1;
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestination) const;
};

// The same array on the scrap heap
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct AITimeStamp
{
    float fTimeStamp;
};

struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

class CombatThreat : public NiRefObject
{
public:
    unsigned int uiThreatID;
    unsigned int hThreatRef;
    unsigned char pad18[0x30];
    AITimeStamp fStartTimeStamp;
};

class CombatNewThreatEvent
{
public:
    AITimeStamp fStartTime;

    CombatNewThreatEvent() {}
    CombatNewThreatEvent(const AITimeStamp& arStartTime) : fStartTime(arStartTime) {}
};

class CombatThreatMap;
extern CombatThreatMap* DAT_1458d3478;
extern const float DAT_143723348;

class CombatThreatMap
{
public:
    static CombatThreatMap* GetSingleton() { return DAT_1458d3478; }

    unsigned char pad00[0x14];
    volatile unsigned int uiFree;
    unsigned int uiSize;

    float FindAnticipatedThreats(Actor* apAttacker, float afArg2, float afArg3, BSScrapArray<NiPointer<CombatThreat>>& arThreats, const CombatThreat* apPrevThreat) const;
};

class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent);

    friend class CombatState;
};

class CombatController : public CombatEventSource
{
public:
    unsigned char pad08[0x68];
    ActorHandle hAttacker;
    unsigned char pad6c[0x10c];
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    unsigned char pad20[0x5c];
    float fThreatScore;
    BSTArray<NiPointer<CombatThreat> > AnticipatedThreatArray;
    unsigned char pad98[0x18];
    AITimer ThreatRatioUpdateTimer;
    AITimer ThreatUpdateTimer;

    void UpdateAnticipatedThreats();
};

// src: PC_PDB_2019 0x14108db50
void CombatState::UpdateAnticipatedThreats()
{
    CombatThreatMap* pThreatMap = CombatThreatMap::GetSingleton();
    if (CombatThreatMap::GetSingleton()->uiFree != pThreatMap->uiSize)
    {
        CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
        BSScrapArray<NiPointer<CombatThreat>> threatArray;
        fThreatScore = CombatThreatMap::GetSingleton()->FindAnticipatedThreats(spattacker.get(), 0.0f, DAT_143723348, threatArray, 0);
        bool bFound = false;
        CombatNewThreatEvent event;
        const unsigned int uiCount = threatArray.size;
        if (uiCount > AnticipatedThreatArray.size)
        {
            bFound = true;
        }
        else
        {
            for (unsigned int i = 0; i < uiCount && !bFound; i++)
            {
                CombatThreat* pThreat = threatArray[i].m_pObject;
                event.fStartTime = pThreat->fStartTimeStamp;
                unsigned int uiIndex;
                bFound = event.fStartTime.fTimeStamp > ThreatUpdateTimer.fStartTime || !AnticipatedThreatArray.GetIndexOf(pThreat, uiIndex);
            }
        }
        threatArray.CopyTo(AnticipatedThreatArray);
        if (bFound)
        {
            pCombatController->NotifyInternal<const CombatNewThreatEvent>(event);
        }
    }
    else
    {
        AnticipatedThreatArray.Clear();
    }
}
}   // namespace f4m_14108db50
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
