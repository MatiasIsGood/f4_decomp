// src/f4staging/f4blk_140620000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140623250
namespace f4m_140623250 {
class BGSScene;
class TESTopic;
class TESGlobal;
class HandleManager;

enum TOPIC_INFO_RESULT_SCRIPT
{
    TOPIC_INFO_RESULT_BEGIN = 0,
    TOPIC_INFO_RESULT_END = 1
};

namespace TESTopicInfoEvent
{
    enum TopicInfoEventType
    {
        kBegin = 0,
        kEnd = 1
    };
}

template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : HandleT(arOther) {}
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const
    {
        return m_pObject;
    }

    T* m_pObject;
};

template <class T, class HandleManagerT = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut);
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObj)
    {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
        {
            delete apObj;
        }
    }
};

template <class T, class RefCountT = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        RefCountT::Release(pObject);
    }

    T* pObject;
};

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback();

        uint32_t uiRefCount;
    };
}

namespace TESObjectREFR_Events
{
    void SendTopicInfo(
        uint32_t auiTopicInfoID,
        const NiPointer<TESObjectREFR>& arRef,
        TESTopicInfoEvent::TopicInfoEventType aeEventType,
        uint16_t ausStage,
        const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>& arCallback);
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiVal, uint32_t auiSeed);
}

extern uint16_t DAT_142cbbbc0;

struct TopicInfoStagePair
{
    TopicInfoStagePair() : usBeginStage(DAT_142cbbbc0), usEndStage(DAT_142cbbbc0) {}

    uint16_t usBeginStage;
    uint16_t usEndStage;
};

class TESTopicInfo;

struct TopicInfoStageEntry
{
    const TESTopicInfo* pKey;
    TopicInfoStagePair kValue;
    TopicInfoStageEntry* pNext;
};

class TopicInfoStageTable
{
public:
    const TopicInfoStageEntry* FindEntry(const TESTopicInfo* apKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(apKey), 0);
        const TopicInfoStageEntry* pFound = 0;
        if (pEntries)
        {
            const TopicInfoStageEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                const TopicInfoStageEntry* pSentinelLocal = pSentinel;
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinelLocal);
            }
        }
        return pFound;
    }

    bool GetAt(const TESTopicInfo* apKey, TopicInfoStagePair& arOut) const
    {
        const TopicInfoStageEntry* pEntry = FindEntry(apKey);
        if (pEntry)
        {
            arOut = pEntry->kValue;
            return true;
        }
        return false;
    }

    uint32_t uiHeaderReserved;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    TopicInfoStageEntry* pSentinel;
    uint64_t uiAllocatorHeader;
    TopicInfoStageEntry* pEntries;
};

extern TopicInfoStageTable DAT_143717b60;

struct TOPIC_INFO_DATA
{
    uint16_t usFlags;
    uint16_t usTimeUntilReset;
};

class TESTopicInfo : public TESForm
{
public:
    BGSScene* RunResult(
        TOPIC_INFO_RESULT_SCRIPT aeScript,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        bool abSkipSceneStart);

    void SetAllSaidTrackingData();
    BGSScene* GetScene() const;
    void StartScene(TESObjectREFR* apRef);

    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    uint64_t objConditions;
    uint16_t iInfoIndex;
    uint8_t ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    uint64_t m_ListResponses;
};

// src: PC_PDB_2019 0x140623250
BGSScene* TESTopicInfo::RunResult(
    TOPIC_INFO_RESULT_SCRIPT aeScript,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
    bool abSkipSceneStart)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (!spref)
    {
        return 0;
    }

    TopicInfoStagePair kStages;
    DAT_143717b60.GetAt(this, kStages);
    uint16_t usBegin = kStages.usBeginStage;
    uint16_t usEnd = kStages.usEndStage;
    TESObjectREFR_Events::SendTopicInfo(
        iFormID,
        spref,
        (aeScript == TOPIC_INFO_RESULT_BEGIN) ? TESTopicInfoEvent::kBegin : TESTopicInfoEvent::kEnd,
        (aeScript == TOPIC_INFO_RESULT_BEGIN) ? usBegin : usEnd,
        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>());

    if (TESTopicInfo* pData = pDataInfo)
    {
        TopicInfoStagePair kDataStages;
        DAT_143717b60.GetAt(pData, kDataStages);
        TESObjectREFR_Events::SendTopicInfo(
            pData->iFormID,
            spref,
            (aeScript == TOPIC_INFO_RESULT_BEGIN) ? TESTopicInfoEvent::kBegin : TESTopicInfoEvent::kEnd,
            (aeScript == TOPIC_INFO_RESULT_BEGIN) ? kDataStages.usBeginStage : kDataStages.usEndStage,
            BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>());
    }

    if (aeScript == TOPIC_INFO_RESULT_END)
    {
        SetAllSaidTrackingData();
        AddChange(0x40000000);
        m_Data.usFlags |= 0x4000;
    }

    BGSScene* pScene = 0;
    if (!abSkipSceneStart)
    {
        pScene = GetScene();
        if (aeScript == TOPIC_INFO_RESULT_BEGIN && (m_Data.usFlags & 1) == 0)
        {
            StartScene(spref);
        }
    }
    return pScene;
}
}   // namespace f4m_140623250

// @f4 0x1406234f0
namespace f4m_1406234f0 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class TESTopic;
class TESGlobal;
class TESConditionItem;
class TESResponse;
class BGSScene;

// src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    TESConditionItem* pHead;
};

// src: PC_PDB_2019 TOPIC_INFO_DATA
struct TOPIC_INFO_DATA {
    unsigned short usFlags;
    unsigned short usTimeUntilReset;
};

// src: PC_PDB_2019 ResponseListWrapper
class ResponseListWrapper {
public:
    TESResponse* pHead;
};

// A dialogue topic response.  src: PC_PDB_2019 TESTopicInfo
class TESTopicInfo : public TESForm {
public:
    // src: f4decomp_symbols.json (TESTopicInfo::GetScene)
    BGSScene* GetScene() const;
    // src: f4decomp_symbols.json (TESTopicInfo::StartScene)
    void StartScene(TESObjectREFR* apRef);
    BGSScene* StartSceneOnEnd(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    ResponseListWrapper m_ListResponses;
};

// Starts the response's scene on the reference when the response starts its scene at its end (flag 1); returns
// that scene.
// src: PC_PDB_2019 0x1406234f0
BGSScene* TESTopicInfo::StartSceneOnEnd(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    BGSScene* pScene = nullptr;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        if (m_Data.usFlags & 1) {
            pScene = GetScene();
            StartScene(spref);
        }
    }
    return pScene;
}
}   // namespace f4m_1406234f0

// @f4 0x140623680
namespace f4m_140623680 {
class TESQuest;
class TESObjectREFR;
class BGSScenePhase;
class HandleManager;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

__declspec(noalias) bool FUN_14000ac90(BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject) { return FUN_14000ac90(ahHandle, aspObject); }
};

class BGSScene;

class TESForm
{
public:
    virtual void TESForm_v00();
    virtual void TESForm_v01();
    virtual void TESForm_v02();
    virtual void TESForm_v03();
    virtual void TESForm_v04();
    virtual void TESForm_v05();
    virtual void TESForm_v06();
    virtual void TESForm_v07();
    virtual void TESForm_v08();
    virtual void TESForm_v09();
    virtual void TESForm_v0a();
    virtual void TESForm_v0b();
    virtual void TESForm_v0c();
    virtual void TESForm_v0d();
    virtual void TESForm_v0e();
    virtual void TESForm_v0f();
    virtual void TESForm_v10();
    virtual void TESForm_v11();
    virtual void TESForm_v12();
    virtual void TESForm_v13();
    virtual void TESForm_v14();
    virtual void SetDelete(bool abDeleted);

    char pad08[0x1a - 0x08];
    uint8_t formType;
    char pad1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void TESObjectREFR_v00();
    virtual void TESObjectREFR_v01();
    virtual void TESObjectREFR_v02();
    virtual void TESObjectREFR_v03();
    virtual void TESObjectREFR_v04();
    virtual void TESObjectREFR_v05();
    virtual void TESObjectREFR_v06();
    virtual void TESObjectREFR_v07();
    virtual void TESObjectREFR_v08();
    virtual void TESObjectREFR_v09();
    virtual void TESObjectREFR_v0a();
    virtual void TESObjectREFR_v0b();
    virtual void TESObjectREFR_v0c();
    virtual void TESObjectREFR_v0d();
    virtual void TESObjectREFR_v0e();
    virtual void TESObjectREFR_v0f();
    virtual void TESObjectREFR_v10();
    virtual void TESObjectREFR_v11();
    virtual void TESObjectREFR_v12();
    virtual void TESObjectREFR_v13();
    virtual void TESObjectREFR_v14();
    virtual void TESObjectREFR_v15();
    virtual void TESObjectREFR_v16();
    virtual void TESObjectREFR_v17();
    virtual void TESObjectREFR_v18();
    virtual void TESObjectREFR_v19();
    virtual void TESObjectREFR_v1a();
    virtual void TESObjectREFR_v1b();
    virtual void TESObjectREFR_v1c();
    virtual void TESObjectREFR_v1d();
    virtual void TESObjectREFR_v1e();
    virtual void TESObjectREFR_v1f();
    virtual void TESObjectREFR_v20();
    virtual void TESObjectREFR_v21();
    virtual void TESObjectREFR_v22();
    virtual void TESObjectREFR_v23();
    virtual void TESObjectREFR_v24();
    virtual void TESObjectREFR_v25();
    virtual void TESObjectREFR_v26();
    virtual void TESObjectREFR_v27();
    virtual void TESObjectREFR_v28();
    virtual void TESObjectREFR_v29();
    virtual void TESObjectREFR_v2a();
    virtual void TESObjectREFR_v2b();
    virtual void TESObjectREFR_v2c();
    virtual void TESObjectREFR_v2d();
    virtual void TESObjectREFR_v2e();
    virtual void TESObjectREFR_v2f();
    virtual void TESObjectREFR_v30();
    virtual void TESObjectREFR_v31();
    virtual void TESObjectREFR_v32();
    virtual void TESObjectREFR_v33();
    virtual void TESObjectREFR_v34();
    virtual void TESObjectREFR_v35();
    virtual void TESObjectREFR_v36();
    virtual void TESObjectREFR_v37();
    virtual void TESObjectREFR_v38();
    virtual void TESObjectREFR_v39();
    virtual void TESObjectREFR_v3a();
    virtual void TESObjectREFR_v3b();
    virtual void TESObjectREFR_v3c();
    virtual void TESObjectREFR_v3d();
    virtual void TESObjectREFR_v3e();
    virtual void TESObjectREFR_v3f();
    virtual void TESObjectREFR_v40();
    virtual void TESObjectREFR_v41();
    virtual void TESObjectREFR_v42();
    virtual void TESObjectREFR_v43();
    virtual void TESObjectREFR_v44();
    virtual void TESObjectREFR_v45();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
};

class Actor : public TESObjectREFR
{
public:
    char pad[0x37c - 0x30];
    BSPointerHandle<TESObjectREFR> hActorTarget;
};

extern TESObjectREFR* DAT_145aa4388;

class BGSScenePhase
{
public:
    void RunEndScript(BGSScene* apScene, uint32_t auiPhaseIndex);

    char pad00[0x10];
    uint16_t bUnk0 : 1;
    uint16_t bEndScriptRun : 1;
    bool EndRun() const { return bEndScriptRun; }
};

bool FUN_1402c21f0(BGSScene* apScene);

enum SCENE_ACTOR_FLAG
{
    SCENE_ACTOR_FLAG_1 = 1
};

enum ACTOR_ACTION_TYPE
{
    ACTOR_ACTION_TYPE_2 = 2
};


class BGSScene : public TESForm
{
public:
    bool ComputeSceneActorFlagValue(const TESObjectREFR* apActor, SCENE_ACTOR_FLAG aeFlag) const;
    void EvaluateOutsideActorAction(const TESObjectREFR* apActor, ACTOR_ACTION_TYPE aeAction, bool abForce);
    void SetSceneActive(bool abActive);
    void SetLastSpeakerID(uint32_t auiID);
    void CompleteAllActions(uint32_t auiPhase);
    uint32_t GetReferencesSceneID(const TESObjectREFR* apRef) const;
    void SetLastTarget(TESObjectREFR* apTarget);

    bool QFlag6() const { if (pTemplateScene) return pTemplateScene->bFlag6; return bFlag6; }
    static bool Flag5Of(const BGSScene* apScene, BGSScene* apTemplate) { if (apTemplate) return FUN_1402c21f0(apTemplate); return apScene->bFlag5; }
    bool QFlag5() const
    {
        if (pTemplateScene)
            return FUN_1402c21f0(pTemplateScene);
        return bFlag5;
    }

    char pad20[0x28 - 0x20];
    uint32_t uiSceneFlags0 : 20;
    uint32_t bActive : 1;
    uint32_t uiSceneFlags1 : 11;
    bool IsActive() const { return bActive; }
    void SetActive() { bActive = true; }
    char pad2c[4];
    BGSScenePhase** pPhases;
    uint32_t uiPhaseCapacity;
    char pad3c[4];
    uint32_t uiPhaseCount;
    char pad44[0xa8 - 0x44];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    uint32_t bFlag0 : 5;
    uint32_t bFlag5 : 1;
    uint32_t bFlag6 : 1;
    uint32_t bFlag7 : 25;
    char padbc[0xcc - 0xbc];
    uint32_t uiCurrentPhase;
    uint32_t uiStartPhase;
};

class TESQuest
{
public:
    void ForceRefIntoAlias(uint32_t auiAliasID, TESObjectREFR* apRef);
};

class TESTopic
{
public:
    char pad00[0x32];
    uint16_t usSubtype;
};

struct TopicSubtypeInfo
{
    int iCategory;
    char pad04[0x28 - 4];
};

extern TopicSubtypeInfo DAT_143716438[];

class MenuTopicManager
{
public:
    char pad00[0x52];
    bool bSceneStarting;
};

extern MenuTopicManager* DAT_1458ceb30;

class TESTopicInfo : public TESForm
{
public:
    BGSScene* GetScene() const;
    uint32_t GetForcedAlias() const;
    uint32_t GetSceneStartPhaseIndex() const;
    void StartScene(TESObjectREFR* apRef);

    TESTopic* pParentTopic;
};

void TESTopicInfo::StartScene(TESObjectREFR* apRef)
{
    BGSScene* pScene = GetScene();
    if (!pScene)
        return;
    BGSScene* pCurrent = apRef->GetCurrentScene();
    if (pCurrent && pCurrent != pScene)
    {
        if (DAT_143716438[pParentTopic->usSubtype].iCategory == 2 || (!pCurrent->QFlag6() && pCurrent->QFlag5()) || !pCurrent->ComputeSceneActorFlagValue(apRef, SCENE_ACTOR_FLAG_1))
        {
            if (pCurrent->QFlag5() && pScene->QFlag5())
                DAT_1458ceb30->bSceneStarting = true;
            BGSScene* pSceneTemplate = pScene->pTemplateScene;
            if (BGSScene::Flag5Of(pScene, pSceneTemplate) && !(pCurrent->QFlag5() && BGSScene::Flag5Of(pScene, pSceneTemplate)))
            {
                pCurrent->EvaluateOutsideActorAction(apRef, ACTOR_ACTION_TYPE_2, false);
                apRef->SetCurrentScene(0);
            }
            else
            {
                pCurrent->SetActive();
            }
            if (pCurrent->IsActive())
            {
                uint32_t uiPhase = pCurrent->uiCurrentPhase;
                if (uiPhase < pCurrent->uiPhaseCount)
                {
                    BGSScenePhase* pPhase = pCurrent->pPhases[uiPhase];
                    if (pPhase && !pPhase->EndRun())
                        pPhase->RunEndScript(pCurrent, uiPhase);
                }
            }
        }
    }
    uint32_t uiAlias = GetForcedAlias();
    if (uiAlias != 0xffffffff && pScene->pParentQuest)
        pScene->pParentQuest->ForceRefIntoAlias(uiAlias, apRef);
    pScene->SetDelete(false);
    pScene->CompleteAllActions(GetSceneStartPhaseIndex());
    pScene->SetSceneActive(true);
    pScene->uiStartPhase = GetSceneStartPhaseIndex();
    pScene->SetLastSpeakerID(pScene->GetReferencesSceneID(apRef));
    Actor* pActor = apRef->formType == 0x41 ? (Actor*)apRef : 0;
    if (pActor)
    {
        BSPointerHandle<TESObjectREFR> hTarget(pActor->hActorTarget);
        NiPointer<TESObjectREFR> spactortarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, spactortarget);
        if (spactortarget)
            pScene->SetLastTarget(spactortarget);
    }
    else
    {
        pScene->SetLastTarget(DAT_145aa4388);
    }
}
}   // namespace f4m_140623680

// @f4 0x140623f50
namespace f4m_140623f50 {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    void* pData;
};

class BSFixedStringCS
{
public:
    void* pData;
};

void FUN_141b10fc0(BSTArrayBase*) throw();

struct PAFinder_FUN_1406283f0
{
    PAFinder_FUN_1406283f0(const BSFixedString& arPlayerName, BSFixedStringCS& arOutDisplayName, BSFixedString& arOutFileName);
    ~PAFinder_FUN_1406283f0() throw()
    {
        if (entries.data)
        {
            BSFixedString* it = (BSFixedString*)entries.data;
            if (count.size)
            {
                size_t remaining = count.size;
                do
                {
                    it->~BSFixedString();
                    ++it;
                    --remaining;
                } while (remaining);
            }
            entries.Deallocate();
            count.size = 0;
        }
        FUN_141b10fc0(&count);
    }
    void FUN_14062f080();

    void* pad00;
    BSScrapArrayAllocator entries;      // 0x08
    BSTArrayBase count;                 // 0x20
    char pad24[0x3c - 0x24];
    bool found;                         // 0x3c
    char pad3d[3];
};

// src: PC_PDB_2019 0x140623f50
bool FindPlayerAddressData(const BSFixedString& arPlayerName, BSFixedStringCS& arOutDisplayName, BSFixedString& arOutFileName)
{
    PAFinder_FUN_1406283f0 finder(arPlayerName, arOutDisplayName, arOutFileName);
    finder.FUN_14062f080();
    return finder.found;
}
}   // namespace f4m_140623f50
