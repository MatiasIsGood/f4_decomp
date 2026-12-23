// src/f4staging/f4blk_140f60000_0_f4_mbstarray-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140f60320
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140f60320 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& aPtr) : m_pObject(aPtr.m_pObject)
    {
        T* pObject = aPtr.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& aPtr)
    {
        if (m_pObject != aPtr.m_pObject) {
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = aPtr.m_pObject;
            if (m_pObject) m_pObject->IncRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspSmartPointerOut)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspSmartPointerOut = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge
                || (aspSmartPointerOut->BSHandleRefObject::m_uiRefCount >> 11) != uiIndex)
                aspSmartPointerOut = 0;
        } else {
            aspSmartPointerOut = 0;
        }
        return aspSmartPointerOut != 0;
    }
};

class ProcessLists
{
public:
    unsigned char pad_0000[0x30];
    bool bRunDetection;   // 0x30
};
extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS
extern const NiPoint3 DAT_145c08da0;

enum DETECTION_TYPE {};
enum ACTOR_LOS_LOCATION {};

class DetectionLevels
{
public:
    short sVisualLevel;
    short sSoundLevel;
};

struct DetectionData
{
    DetectionData();

    ACTOR_LOS_LOCATION eLOSLocation;   // 0x00
    unsigned char pad_0004[0x60];
    bool bUseLOS;                      // 0x64
    bool bHasLOSPoint;                 // 0x65
    unsigned char pad_0066[0xe];
    NiPoint3 kDetectPoint;             // 0x74
    DetectionLevels kLevels;           // 0x80
    DETECTION_TYPE eType;              // 0x84
};

class Actor : public TESObjectREFR
{
public:
    virtual void UnknownVirtual074();
    virtual void UnknownVirtual075();
    virtual void UnknownVirtual076();
    virtual void UnknownVirtual077();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual079();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual081();
    virtual void UnknownVirtual082();
    virtual void UnknownVirtual083();
    virtual void UnknownVirtual084();
    virtual void UnknownVirtual085();
    virtual void UnknownVirtual086();
    virtual void UnknownVirtual087();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual089();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual091();
    virtual void UnknownVirtual092();
    virtual void UnknownVirtual093();
    virtual void UnknownVirtual094();
    virtual void UnknownVirtual095();
    virtual void UnknownVirtual096();
    virtual void UnknownVirtual097();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual099();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void UnknownVirtual136();
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual139();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual141();
    virtual void UnknownVirtual142();
    virtual void UnknownVirtual143();
    virtual void UnknownVirtual144();
    virtual void UnknownVirtual145();
    virtual void UnknownVirtual146();
    virtual void UnknownVirtual147();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual149();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual151();
    virtual void UnknownVirtual152();
    virtual void UnknownVirtual153();
    virtual void UnknownVirtual154();
    virtual void UnknownVirtual155();
    virtual void UnknownVirtual156();
    virtual void UnknownVirtual157();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual159();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual161();
    virtual void UnknownVirtual162();
    virtual void UnknownVirtual163();
    virtual void UnknownVirtual164();
    virtual void UnknownVirtual165();
    virtual void UnknownVirtual166();
    virtual void UnknownVirtual167();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual169();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual171();
    virtual void UnknownVirtual172();
    virtual void UnknownVirtual173();
    virtual void UnknownVirtual174();
    virtual void UnknownVirtual175();
    virtual void UnknownVirtual176();
    virtual void UnknownVirtual177();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual179();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual181();
    virtual void UnknownVirtual182();
    virtual void UnknownVirtual183();
    virtual void UnknownVirtual184();
    virtual void UnknownVirtual185();
    virtual void UnknownVirtual186();
    virtual void UnknownVirtual187();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual189();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual191();
    virtual void UnknownVirtual192();
    virtual void UnknownVirtual193();
    virtual void UnknownVirtual194();
    virtual void UnknownVirtual195();
    virtual void UnknownVirtual196();
    virtual void UnknownVirtual197();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual199();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual201();
    virtual void UnknownVirtual202();
    virtual void UnknownVirtual203();
    virtual void UnknownVirtual204();
    virtual void UnknownVirtual205();
    virtual void UnknownVirtual206();
    virtual void UnknownVirtual207();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual209();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual211();
    virtual void UnknownVirtual212();
    virtual void UnknownVirtual213();
    virtual void UnknownVirtual214();
    virtual void UnknownVirtual215();
    virtual void UnknownVirtual216();
    virtual void UnknownVirtual217();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual219();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual221();
    virtual void UnknownVirtual222();
    virtual void UnknownVirtual223();
    virtual void UnknownVirtual224();
    virtual void UnknownVirtual225();
    virtual void UnknownVirtual226();
    virtual void UnknownVirtual227();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual229();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual231();
    virtual void UnknownVirtual232();
    virtual void UnknownVirtual233();
    virtual void UnknownVirtual234();
    virtual void UnknownVirtual235();
    virtual void UnknownVirtual236();
    virtual void UnknownVirtual237();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual239();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual241();
    virtual void UnknownVirtual242();
    virtual void UnknownVirtual243();
    virtual void UnknownVirtual244();
    virtual void UnknownVirtual245();
    virtual void UnknownVirtual246();
    virtual void UnknownVirtual247();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual249();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual251();
    virtual void UnknownVirtual252();
    virtual void UnknownVirtual253();
    virtual void UnknownVirtual254();
    virtual void UnknownVirtual255();
    virtual void UnknownVirtual256();
    virtual void UnknownVirtual257();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual259();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual261();
    virtual void UnknownVirtual262();
    virtual void UnknownVirtual263();
    virtual void UnknownVirtual264();
    virtual void UnknownVirtual265();
    virtual void UnknownVirtual266();
    virtual void UnknownVirtual267();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual269();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual271();
    virtual void UnknownVirtual272();
    virtual void UnknownVirtual273();
    virtual void UnknownVirtual274();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;   // slot 275 (+0x898)

    void CalculateDetectionFormula(Actor& arTarget, DetectionData& arData);
};

class DetectionState : public NiRefObject
{
public:
    DetectionState();
    void Clear();
    void Copy(const DetectionState* apSource);
    void SetDetectionData(DetectionLevels aLevels, DETECTION_TYPE aeType, bool abUseLOS, bool abHasLOSPoint, ACTOR_LOS_LOCATION aeLOS, const NiPoint3& arTargetPos, const NiPoint3& arDetectPoint, const NiPoint3& arLOSPoint);
    void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    void operator delete(void* pv) { MemoryManager::Instance().Deallocate(pv, false); }

    unsigned char pad_0010[0x48];
};

namespace detection
{
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& GetLast() { return static_cast<T*>(this->data)[size - 1]; }
    void RemoveLast()
    {
        static_cast<T*>(this->data)[size - 1].~T();
        --size;
    }
    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        return uiIndex;
    }
};
}

class ActorKnowledge : public NiRefObject
{
public:
    void UpdateDetectionState(DetectionState* apState);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;    // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x14
    int eFactionFightReaction;   // 0x18
    float fShouldAttackTargetTimeStamp;   // 0x1c
    float fDamagePerSecond;   // 0x20
    NiPointer<DetectionState> spDetectionState;   // 0x28
    unsigned char ListenerArray[0x18];   // 0x30
    int iFlags;   // 0x48
    float fDetectionQueuedTimeStamp;   // 0x4c
    unsigned char Lock[8];   // 0x50
};

class DetectionManager
{
protected:
    void RunDetection(ActorKnowledge* apActorKnowledge);
    bool CanRunDetection(Actor& arOwner, Actor& arTarget) const;
public:
    unsigned char DetectionQueue[0x18];
    unsigned char DetectionQueueLock[8];
    detection::BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator> UpdatedDetectionStates;   // 0x20
    detection::BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator> DetectionStateCache;      // 0x38
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// src: PC_PDB_2019 0x140f60320
void DetectionManager::RunDetection(ActorKnowledge* apActorKnowledge)
{
    NiPointer<Actor> spowner;
    ActorHandleManager::GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(apActorKnowledge->hOwner), spowner);
    NiPointer<Actor> sptarget;
    ActorHandleManager::GetSmartPointer(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(apActorKnowledge->hTarget), sptarget);

    bool bRunDetection = DAT_1458cee98->bRunDetection;
    if (apActorKnowledge->GetRefCount() > 1 && spowner && sptarget
        && !static_cast<bool>((spowner->iFormFlags >> 11) & 1) && !static_cast<bool>((spowner->iFormFlags >> 5) & 1)) {
        if (!CanRunDetection(*spowner, *sptarget))
            bRunDetection = false;
    } else {
        bRunDetection = false;
        apActorKnowledge->iFlags |= 1;
    }

    NiPointer<DetectionState> spstate;
    if (DetectionStateCache.size > 0) {
        spstate = DetectionStateCache.GetLast();
        spstate->Clear();
        DetectionStateCache.RemoveLast();
    } else {
        spstate = new DetectionState;
    }

    NiPointer<DetectionState> spsource = apActorKnowledge->spDetectionState;
    if (spsource) {
        UpdatedDetectionStates.Add(spsource);
        spstate->Copy(spsource);
    }

    DetectionData detectionData;
    if (bRunDetection)
        spowner->CalculateDetectionFormula(*sptarget, detectionData);

    spstate->SetDetectionData(detectionData.kLevels, detectionData.eType, detectionData.bUseLOS, detectionData.bHasLOSPoint,
        detectionData.eLOSLocation, sptarget ? sptarget->data.Location : DAT_145c08da0, detectionData.kDetectPoint,
        detectionData.bHasLOSPoint ? sptarget->CalculateLOSLocation(detectionData.eLOSLocation) : DAT_145c08da0);
    apActorKnowledge->UpdateDetectionState(spstate);
}
}   // namespace f4m_140f60320
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
