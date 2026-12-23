// src/f4staging/f4blk_140f00000_8_f5_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "MagicTarget.h"
#include "ActorState.h"

// @f4 0x140f08160
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140f08160 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class HandleManager;
class PlayerCharacter;
class TESActorBase;
class TESFaction;
class TESObjectCELL;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias models /GL+/LTCG knowledge that GetSmartPointer does not modify unrelated locals
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPointerOut);
};

class TESBoundAnimObject
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

class TESActorBaseData
{
public:
    char GetFactionRank(const TESFaction* apFactionC, bool abPC) const;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NORMAL = 3
};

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
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;

    virtual void vfunc_074();
    virtual void vfunc_075();
    virtual void vfunc_076();
    virtual void vfunc_077();
    virtual void vfunc_078();
    virtual void vfunc_079();
    virtual void vfunc_080();
    virtual void vfunc_081();
    virtual void vfunc_082();
    virtual void vfunc_083();
    virtual void vfunc_084();
    virtual void vfunc_085();
    virtual void vfunc_086();
    virtual void vfunc_087();
    virtual void vfunc_088();
    virtual void vfunc_089();
    virtual void vfunc_090();
    virtual void vfunc_091();
    virtual void vfunc_092();
    virtual void vfunc_093();
    virtual void vfunc_094();
    virtual void vfunc_095();
    virtual void vfunc_096();
    virtual void vfunc_097();
    virtual void vfunc_098();
    virtual void vfunc_099();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual void vfunc_128();
    virtual void vfunc_129();
    virtual void vfunc_130();
    virtual void vfunc_131();
    virtual void vfunc_132();
    virtual void vfunc_133();
    virtual void vfunc_134();
    virtual void vfunc_135();
    virtual void vfunc_136();
    virtual void vfunc_137();
    virtual void vfunc_138();
    virtual void vfunc_139();
    virtual void vfunc_140();
    virtual void vfunc_141();
    virtual void vfunc_142();
    virtual void vfunc_143();
    virtual void vfunc_144();
    virtual void vfunc_145();
    virtual void vfunc_146();
    virtual void vfunc_147();
    virtual void vfunc_148();
    virtual void vfunc_149();
    virtual void vfunc_150();
    virtual void vfunc_151();
    virtual void vfunc_152();
    virtual void vfunc_153();
    virtual void vfunc_154();
    virtual void vfunc_155();
    virtual void vfunc_156();
    virtual void vfunc_157();
    virtual void vfunc_158();
    virtual void vfunc_159();
    virtual void vfunc_160();
    virtual void vfunc_161();
    virtual void vfunc_162();
    virtual void vfunc_163();
    virtual void vfunc_164();
    virtual void vfunc_165();
    virtual void vfunc_166();
    virtual void vfunc_167();
    virtual void vfunc_168();
    virtual void vfunc_169();
    virtual void vfunc_170();
    virtual void vfunc_171();
    virtual void vfunc_172();
    virtual void vfunc_173();
    virtual void vfunc_174();
    virtual void vfunc_175();
    virtual void vfunc_176();
    virtual void vfunc_177();
    virtual void vfunc_178();
    virtual void vfunc_179();
    virtual void vfunc_180();
    virtual void vfunc_181();
    virtual void vfunc_182();
    virtual void vfunc_183();
    virtual void vfunc_184();
    virtual void vfunc_185();
    virtual void vfunc_186();
    virtual void vfunc_187();
    virtual void vfunc_188();
    virtual void vfunc_189();
    virtual void vfunc_190();
    virtual void vfunc_191();

    TESObjectCELL* pParentCell;
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
    uint64_t data3;
    uint64_t data4;
    uint64_t data5;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    void* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    TESActorBase* GetActorBase() const;
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);

    virtual bool IsDead(bool abNotEssential) const;
};

class PlayerCharacter : public Actor
{
public:
};

extern NiPointer<PlayerCharacter> pPlayer;
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema;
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

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(
        TESFaction* apFaction, bool abDetection, bool abClosetoPlayer);
};

// src: PC_PDB_2019 0x140f08160
BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ProcessLists::GetActorRefInHigh(
    TESFaction* apFaction, bool abDetection, bool abClosetoPlayer)
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hResult = DAT_1438cce04;
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray)
    {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor && !spactor->IsDead(false) && spactor->nLifeState != 3)
        {
            if (spactor->GetActorBase()->GetFactionRank(apFaction, spactor == pPlayer) > -1)
            {
                if (!abDetection || spactor->RequestDetectionLevel(pPlayer, DETECTION_PRIORITY_NORMAL) > 0)
                {
                    if (!abClosetoPlayer)
                    {
                        hResult = hactor;
                        break;
                    }
                    if (spactor->GetDistanceSqFromReference(pPlayer, false, false, true) < 100000000.0f)
                    {
                        hResult = hactor;
                        break;
                    }
                }
            }
        }
    }
    return hResult;
}
}   // namespace f4m_140f08160
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
