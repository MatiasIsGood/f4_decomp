// src/f4staging/f4blk_140f50000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "Actor.h"
#include "BSTArray_inst.h"

// @f4 0x140f59490
namespace f4m_140f59490 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

extern unsigned int DAT_1438cce04;
extern float DAT_14371aad8;

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &aOther) : m_pObject(aOther.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T &operator*() const { return *m_pObject; }
    T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &aRhs) { iBits = aRhs.iBits; return *this; }
    unsigned int iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
    static NiPointer<T> GetSmartPointer(const BSPointerHandle<T> &aHandle)
    {
        NiPointer<T> spResult;
        const unsigned int iBits = aHandle.iBits;
        if (iBits) {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
            spResult = static_cast<T *>(rEntry.spPointer.m_pObject);
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
                (spResult.m_pObject->m_uiRefCount >> 11) != iIndex) {
                spResult = 0;
            }
        }
        return spResult;
    }
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) { BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this); }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual bool IsDead(bool abNotEssential) const;
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class AIProcess;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_3 = 3 };
class Actor : public TESObjectREFR {
public:
    bool IsKnockedOut() const;
    int RequestDetectionLevel(Actor *apTarget, DETECTION_PRIORITY aePriority);
    bool TestBoolFlag(unsigned int auiBit) const { return ((uiBoolFlags >> auiBit) & 1) != 0; }

    char pad_0030[0x2d0 - 0x30];
    unsigned int uiBoolFlags;
    char pad_02d4[0x300 - 0x2d4];
    AIProcess *pCurrentProcess;
    char pad_0308[0x380 - 0x308];
    BSPointerHandle<Actor> hCurrentCombatTarget;
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

class NiAVObject;
class NiNode {
public:
    struct VTable {
        void *inherited[61];
        void (*DetachChild)(NiNode *, NiAVObject *);
    };
    VTable *vtable;
};
class NiAVObject : public NiRefObject {
    unsigned char objectNETMembers[24];
public:
    NiNode *m_pkParent;
};

class SpectatorThreatInfo {
public:
    BSPointerHandle<Actor> GetSource() const { return hSource; }
    BSPointerHandle<Actor> GetTarget() const { return hTarget; }
    void Update();
    ~SpectatorThreatInfo() {
        NiAVObject *pGeometry = spDebugGeometry.m_pObject;
        if (pGeometry) {
            NiNode *pParent = pGeometry->m_pkParent;
            if (pParent)
                pParent->vtable->DetachChild(pParent, pGeometry);
            spDebugGeometry = 0;
        }
    }

    BSPointerHandle<Actor> hSource;
    BSPointerHandle<Actor> hTarget;
    unsigned int eThreatLevel;
    unsigned __int64 iLastPerceivedTime;
    float fRadius;
    NiPoint3 LastKnownPosSource, LastKnownPosTarget;
    bool bHasSource, bHasTarget;
    NiPointer<NiAVObject> spDebugGeometry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T &operator[](unsigned int i) { return static_cast<T *>(this->data)[i]; }
    T &At(__int64 i) { return static_cast<T *>(this->data)[i]; }
    void RemoveFast(unsigned int auiIndex) {
        unsigned int uiRemaining = size - auiIndex - 1;
        unsigned int uiMoved = uiRemaining < 1 ? uiRemaining : 1;
        static_cast<T *>(this->data)[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiMoved, uiMoved, sizeof(T));
        --size;
    }
};

class TESPackage {
public:
    virtual ~TESPackage();
    char pad08[0xc8 - 0x08];
};

class SpectatorPackage : public TESPackage {
public:
    void Update(Actor *pOwner);
    void AddThreatFromActorToCombatTarget(Actor &aSourceActor);
private:
    void ComputeCenterPoint();
public:
    unsigned __int64 iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    NiPointer<NiAVObject> spDebugGeometry;
};

// src: PC_PDB_2019 0x140f59490 (name, parameter and smart pointer local names)
void SpectatorPackage::Update(Actor *pOwner)
{
    bool bChanged = false;
    __int64 iSize = ThreatInfoList.size;
    for (__int64 i = 0; i < iSize; ++i) {
        SpectatorThreatInfo &rInfo = ThreatInfoList.At(i);
        if (rInfo.hSource.iBits != 0 && rInfo.hTarget.iBits != 0) {
            BSPointerHandleSmartPointer<Actor> spsource(rInfo.GetSource());
            BSPointerHandleSmartPointer<Actor> sptarget(rInfo.GetTarget());
            if (spsource) {
                BSPointerHandleSmartPointer<Actor> spsourceTarget(spsource->hCurrentCombatTarget);
                if (spsourceTarget && spsourceTarget != sptarget) {
                    AddThreatFromActorToCombatTarget(*pOwner);
                    bChanged = true;
                }
            }
        }
    }
    int iCount = ThreatInfoList.size;
    for (int i = 0; i < iCount; ++i) {
        SpectatorThreatInfo &rInfo = ThreatInfoList[i];
        NiPointer<Actor> spsource = ActorHandleManager::GetSmartPointer(rInfo.GetSource());
        NiPointer<Actor> sptarget = ActorHandleManager::GetSmartPointer(rInfo.GetTarget());
        if (!(GetTickCount64() > rInfo.iLastPerceivedTime + 2000))
            continue;
        if ((float)GetTickCount64() > DAT_14371aad8 * 1000.0f + (float)rInfo.iLastPerceivedTime) {
            ThreatInfoList.RemoveFast(i);
                --iCount;
                --i;
                bChanged = true;
        } else {
            if (sptarget && (sptarget->IsDead(false) || sptarget->IsDeleted() || sptarget->TestBoolFlag(31) || sptarget->IsKnockedOut())) {
                    rInfo.hTarget = BSPointerHandle<Actor>();
                    bChanged = true;
                    continue;
                }
                if (spsource) {
                    if (pOwner->pCurrentProcess && pOwner->RequestDetectionLevel(spsource, DETECTION_PRIORITY_3) <= 0)
                        continue;
                    BSPointerHandleSmartPointer<Actor> spcombatTarget(spsource->hCurrentCombatTarget);
                    if (sptarget && spcombatTarget != sptarget)
                        continue;
                }
                bChanged = true;
                rInfo.Update();
                continue;
        }
    }
    if (bChanged)
        ComputeCenterPoint();
}
}   // namespace f4m_140f59490

// @f4 0x140f59a90
namespace f4m_140f59a90 {
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
    BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& other) {
        uiHandle = other.uiHandle;
        return *this;
    }
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T* pObject;
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
    static BSPointerHandle<T> CreateHandle(T* apObject);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor;
class BGSDialogueBranch;
enum DIALOGUE_TYPE { DIALOGUE_TYPE_COMBAT = 7 };
enum DIALOGUE_SUBTYPE { DIALOGUE_SUBTYPE_OBSERVE_COMBAT = 0x54 };

class AIProcess {
public:
    void SetGreetingFlag(bool abFlag);
    bool GetGreetingFlag() const;
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
};

class Actor : public TESObjectREFR {
public:
    void StopMoving(float afDelta);
    char pad30[0x300 - 0x30];
    AIProcess* currentProcess;
    char pad308[0x37c - 0x308];
    BSPointerHandle<Actor> dialogueItemTarget;
};

static inline BSPointerHandle<Actor> GetHandle(Actor* apObject)
{
    if (apObject && !(apObject->uiRefCount & 0x3ff))
        return BSPointerHandle<Actor>();
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apObject);
}

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int aMax);
}

extern const float DAT_142c48d60;
extern float DAT_14371a940;
extern float DAT_14371aac0;
extern float DAT_145b5b6d0;

class SpectatorThreatInfo {
public:
    BSPointerHandle<Actor> GetSource() const { return hSource; }
    BSPointerHandle<Actor> GetTarget() const { return hTarget; }

    BSPointerHandle<Actor> hSource;
    BSPointerHandle<Actor> hTarget;
    char pad08[0x38];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
};

class TESPackage {
public:
    virtual ~TESPackage();
    char pad08[0xc8 - 0x08];
};

class SpectatorPackage : public TESPackage {
public:
    void MakeCombatComment(Actor* apActor, bool bflag);

    unsigned __int64 iLastPathRequestTime;
    float fTimer;
    float fConversationTimer;
    float fEventRadius;
    bool bFlagCompleted;
    float EventCenter[3];
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    void* spDebugGeometry;
};

// src: PC_PDB_2019 0x140f59a90
void SpectatorPackage::MakeCombatComment(Actor* apActor, bool bflag)
{
    if (!bflag) {
        apActor->currentProcess->SetGreetingFlag(false);
        apActor->StopMoving(DAT_142c48d60);
        return;
    }
    if (ThreatInfoList.size > 0) {
        int iChance = BSRandom::UnsignedInt(0xffffffff) % 100;
        NiPointer<Actor> sptarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ThreatInfoList[0].GetTarget(), sptarget);
        if (sptarget) {
            Actor* ptarget = sptarget->cFormType == 0x41 ? sptarget.pObject : 0;
            if (ptarget) {
                if (apActor->currentProcess && !apActor->currentProcess->GetGreetingFlag()
                    && !((float)iChance >= DAT_14371a940) && fConversationTimer <= 0.0f) {
                    apActor->dialogueItemTarget = GetHandle(ptarget);
                    apActor->currentProcess->ProcessGreet(apActor, DIALOGUE_TYPE_COMBAT, DIALOGUE_SUBTYPE_OBSERVE_COMBAT, sptarget, 0, false, false, true, false);
                    fConversationTimer = DAT_14371aac0;
                }
                fConversationTimer -= DAT_145b5b6d0;
            }
        }
    }
}
}   // namespace f4m_140f59a90

// @f4 0x140f59dd0
namespace f4m_140f59dd0 {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};
// src: reasoned layout (an entry of the handle table: the handle bits, then the object)
class BSPointerHandleManagerEntry
{
public:
    unsigned int uiHandle;
    BSHandleRefObject* pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template<class T, class M> class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const ActorHandle& arHandle, NiPointer<T>& arSmartPointer)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle) {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject));
            if (!(entry.uiHandle & 0x4000000) || (entry.uiHandle & 0x3e00000) != uiAge ||
                (static_cast<TESObjectREFR*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;
class SpectatorThreatInfo {
public:
    ActorHandle hThreatSource;   // 00  src: reasoned name (the actor making the threat)
    ActorHandle hThreatTarget;   // 04  src: reasoned name (the actor it threatens)
    int32_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    float uiUnknown18; // meaning unknown
    NiPoint3 uiUnknown1C; // meaning unknown
    NiPoint3 uiUnknown28; // meaning unknown
    bool uiUnknown34; // meaning unknown
    bool uiUnknown35; // meaning unknown
    NiPointer<NiRefObject> uiUnknown38; // meaning unknown
    void SetupThreatFromActorToCombatTarget(Actor&);
};
template<> class BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int);
};
struct PACKAGE_DATA
{
    unsigned int uiUnknown00; // meaning unknown
    char uiUnknown04; // meaning unknown
    unsigned char uiUnknown05; // meaning unknown
    unsigned char uiUnknown06; // meaning unknown
    unsigned short uiUnknown08; // meaning unknown
    unsigned short uiUnknown0A; // meaning unknown
};

struct PackageSchedule
{
    unsigned char uiUnknown00; // meaning unknown
    unsigned char uiUnknown01; // meaning unknown
    unsigned char uiUnknown02; // meaning unknown
    unsigned char uiUnknown03; // meaning unknown
    unsigned char uiUnknown04; // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
};
struct BGSTopicSubtypeUnion
{
    unsigned int uiUnknown00; // meaning unknown
    unsigned int uiUnknown04; // meaning unknown
};
struct PackageEventAction
{
    class TESIdleForm* uiUnknown00; // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    BGSTopicSubtypeUnion uiUnknown0C; // meaning unknown
};
class TESCondition {
    class TESConditionItem* uiUnknown00; // meaning unknown
};
enum PACKAGE_PROCEDURE_TYPE : int;

class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;
    class TESPackageData* pPackData;
    class PackageLocation* pPackLoc;
    class PackageTarget* pPackTarg;
    class BGSIdleCollection* pIdleCollection;
    PackageSchedule packSched;
    TESCondition packConditions;
    class TESCombatStyle* pCombatStyle;
    class TESQuest* pOwnerQuest;
    PackageEventAction OnBegin, OnEnd, OnChange;
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;
    unsigned int uiRefCount;
};
class SpectatorPackage : public TESPackage {
public:
    void AddThreatFromActorToCombatTarget(Actor& aSourceActor);
private:
    uint64_t iLastPathRequestTime;
    float fTimer, fConversationTimer, fEventRadius;
    bool bFlagCompleted;
    NiPoint3 EventCenter;
    BSTArray<SpectatorThreatInfo, BSTArrayHeapAllocator> ThreatInfoList;
    void ComputeCenterPoint();
};

// src: PC_PDB_2019 0x140f59dd0
void SpectatorPackage::AddThreatFromActorToCombatTarget(Actor& aSourceActor)
{
    NiPointer<Actor> sptargetActor;
    ActorHandle target = aSourceActor.hCurrentCombatTarget;
    ActorHandleManager::GetSmartPointer(target, sptargetActor);

    SpectatorThreatInfo* info = 0;
    const unsigned int count = ThreatInfoList.size;
    for (__int64 i = 0; i < count; ++i) {
        SpectatorThreatInfo* entry = static_cast<SpectatorThreatInfo*>(ThreatInfoList.data) + i;
        ActorHandle source = entry->hThreatSource;
        NiPointer<Actor> spthreatSource;
        ActorHandleManager::GetSmartPointer(source, spthreatSource);
        ActorHandle victim = entry->hThreatTarget;
        NiPointer<Actor> spthreatTarget;
        ActorHandleManager::GetSmartPointer(victim, spthreatTarget);
        if (spthreatSource.m_pObject == &aSourceActor && spthreatTarget.m_pObject == sptargetActor.m_pObject) {
            info = entry;
            break;
        }
    }
    if (!info) {
        unsigned int index = ThreatInfoList.size;
        ThreatInfoList.SetSize(index + 1);
        info = static_cast<SpectatorThreatInfo*>(ThreatInfoList.data) + index;
    }
    info->SetupThreatFromActorToCombatTarget(aSourceActor);
    ComputeCenterPoint();
}
}   // namespace f4m_140f59dd0
