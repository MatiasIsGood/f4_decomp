// src/f4staging/f4blk_141080000_6_f4_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x141086030
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141086030 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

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

template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

class TESBoundObject;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
struct __declspec(align(16)) NiPoint3A : public NiPoint3 {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* pPtr; };
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pUnknown20; 
};

class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class MagicTarget
{
public:
    virtual ~MagicTarget();
    void* pUnknown08; 
    unsigned char ucUnknown10; 
};
class ActorState
{
public:
    virtual ~ActorState();
    unsigned int uiUnknown08; 
    unsigned int uiUnknown0C; 
};
template <class T, class Owner> class NiTFlags { public: T Flags; };

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class CombatGroup;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual void UnknownVirtual460();
    virtual void UnknownVirtual468();
    virtual void UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void UnknownVirtual648();
    virtual void UnknownVirtual650();
    virtual void UnknownVirtual658();
    virtual void UnknownVirtual660();
    virtual void UnknownVirtual668();
    virtual void UnknownVirtual670();
    virtual void UnknownVirtual678();
    virtual void UnknownVirtual680();
    virtual void UnknownVirtual688();
    virtual void UnknownVirtual690();
    virtual void UnknownVirtual698();
    virtual void UnknownVirtual6A0();
    virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0();
    virtual void UnknownVirtual6B8();
    virtual void UnknownVirtual6C0();
    virtual void UnknownVirtual6C8();
    virtual void UnknownVirtual6D0();
    virtual void UnknownVirtual6D8();
    virtual void UnknownVirtual6E0();
    virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0();
    virtual void UnknownVirtual6F8();
    virtual void UnknownVirtual700();
    virtual void UnknownVirtual708();
    virtual void UnknownVirtual710();
    virtual void UnknownVirtual718();
    virtual void UnknownVirtual720();
    virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void UnknownVirtual738();
    virtual void UnknownVirtual740();
    virtual void UnknownVirtual748();
    virtual void UnknownVirtual750();
    virtual void UnknownVirtual758();
    virtual void UnknownVirtual760();
    virtual void UnknownVirtual768();
    virtual void UnknownVirtual770();
    virtual void UnknownVirtual778();
    virtual void UnknownVirtual780();
    virtual void UnknownVirtual788();
    virtual CombatGroup* GetCombatGroup();
    virtual void SetCombatGroup(CombatGroup* apGroup);
    NiTFlags<unsigned int, Actor> m_uFlags;
};
class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             
    BSHandleRefObject* pObject;  
};

extern HandleEntry DAT_1438cd030[];  

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(const_cast<BSPointerHandle<T>&>(ahHandle), spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  
    T* pObject;             
};



template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    
    static bool IsEmptySlot(const Entry* current, const Entry* last)
    {
        return current < last && !current->pNext;
    }

    struct ConstIterator
    {
        const Entry* pCurrent;
        const Entry* pEnd;

        void operator++()
        {
            do {
                ++pCurrent;
            } while (IsEmptySlot(pCurrent, pEnd));
        }

        bool operator!=(const ConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    };

    static bool IsValidSlot(const Entry* c, const Entry* l) { return c >= l || c->pNext != 0; }
    ConstIterator begin() const
    {
        const Entry* current = 0;
        const Entry* last = 0;
        if (pTable) {
            last = pTable + uiSize;
            current = pTable;
            while (!IsValidSlot(current, last))
                ++current;
        }
        ConstIterator it = {current, last};
        return it;
    }

    ConstIterator end() const
    {
        const Entry* last = pTable ? pTable + uiSize : 0;
        ConstIterator it = {last, last};
        return it;
    }

    uint64_t uiUnknown00;      
    unsigned int uiUnknown08;  
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;      
    Entry* pTable;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
};

class CombatUtilities
{
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
};

class CombatManager
{
public:
    unsigned int FindLocalActorsInRadius(NiPoint3 aLocation, float afRadius, float afTime, Actor* apAttackingActor,
        unsigned int* apOutNumSelf, unsigned int* apOutNumGroupMembers, unsigned int* apOutNumTargets,
        unsigned int* apOutNumNonTargets);

    uint64_t uiUnknown00;   
    void* pCombatGroups;    
    void* pUnknown10;       
    void* pUnknown18;       
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>* pLocalActorTargetingMap;
    void* pCombatBlackboard;
    BSReadWriteLock CombatGroupLock;
    BSReadWriteLock LocalActorLock;
};


// src: PC_PDB_2019 0x141086030
unsigned int CombatManager::FindLocalActorsInRadius(NiPoint3 aLocation, float afRadius, float afTime,
    Actor* apAttackingActor, unsigned int* apOutNumSelf, unsigned int* apOutNumGroupMembers,
    unsigned int* apOutNumTargets, unsigned int* apOutNumNonTargets)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(LocalActorLock);
    unsigned int uiCount = 0;
    unsigned int uiNumSelf = 0;
    unsigned int uiNumGroupMembers = 0;
    unsigned int uiNumTargets = 0;
    unsigned int uiNumNonTargets = 0;
    CombatGroup* pGroup = apAttackingActor->GetCombatGroup();
    __int64 iGroupMask = 0;
    if (pGroup)
        iGroupMask = 1i64 << pGroup->uiGroupNum;
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>::ConstIterator it = pLocalActorTargetingMap->begin();
    BSTHashMap<BSPointerHandle<Actor>, __int64, BSTDefaultScatterTable>::ConstIterator* pIt = &it;
    while (it != pLocalActorTargetingMap->end()) {
        BSPointerHandle<Actor> hActor;
        hActor.uiHandle = 0;
        __int64 iTargetMask = 0;
        if (it.pCurrent) {
            hActor = it.pCurrent->key;
            iTargetMask = it.pCurrent->value;
        }
        CombatHandlePtr<Actor> spactor((BSPointerHandle<Actor>)hActor);
        if (spactor && !spactor->IsDead(false) && !(static_cast<unsigned char>(spactor->iFormFlags >> 11) & 1) && !(static_cast<unsigned char>(spactor->iFormFlags >> 5) & 1)) {
            NiPoint3 actorLoc;
            CombatUtilities::CalculateAnticipatedLocation(spactor, afTime, actorLoc);
            NiPoint3 diff = aLocation - actorLoc;
            if (!(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z >= afRadius * afRadius)) {
                ++uiCount;
                if (spactor == apAttackingActor)
                    ++uiNumSelf;
                else if ((it.pEnd ? spactor->GetCombatGroup() : spactor->GetCombatGroup()) == pGroup)
                    ++uiNumGroupMembers;
                else if (iGroupMask & iTargetMask)
                    ++uiNumTargets;
                else
                    ++uiNumNonTargets;
            }
        }
        ++*pIt;
    }
    if (apOutNumSelf)
        *apOutNumSelf = uiNumSelf;
    if (apOutNumGroupMembers)
        *apOutNumGroupMembers = uiNumGroupMembers;
    if (apOutNumTargets)
        *apOutNumTargets = uiNumTargets;
    if (apOutNumNonTargets)
        *apOutNumNonTargets = uiNumNonTargets;
    return uiCount;
}
}   // namespace f4m_141086030
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
