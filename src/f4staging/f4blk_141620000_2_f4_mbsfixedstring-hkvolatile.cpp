// src/f4staging/f4blk_141620000_2_f4_mbsfixedstring-hkvolatile.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"
#include <string.h>

// @f4 0x141622430
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace f4m_141622430 {
#define HKVOLATILE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern BSFixedString DAT_145b02d08;

namespace BSResource
{
    struct ID
    {
        unsigned int iFile;
        unsigned int iExt;
        unsigned int iDir;
    };
}

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PDB 1.10.155
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// src: PDB 1.10.155
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    T1 first;
    T2 second;
};

// src: PDB 1.10.155
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase() {}

    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAlloc() {}
    ~BSTObjectArenaScrapAlloc() {}
    void* Allocate(unsigned int auiSize) const;
};

// src: PDB 1.10.155
template <class T, class TAlloc, unsigned int uiChunkCount>
class BSTObjectArena : public TAlloc
{
public:
    struct Page
    {
        char cBuffer[uiChunkCount * sizeof(T)];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(T* apCurrPos, Page* apCurrPage)
            : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        Iterator(const Iterator& arOther)
            : pCurrPos(arOther.pCurrPos), pCurrPage(arOther.pCurrPage) {}

        bool operator==(const Iterator& arRhs) const
        {
            return pCurrPos == arRhs.pCurrPos;
        }
        bool operator!=(const Iterator& arRhs) const
        {
            return !(*this == arRhs);
        }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                {
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
                }
            }
            return *this;
        }
        T& operator*() const
        {
            return *pCurrPos;
        }
        T* operator->() const
        {
            return pCurrPos;
        }

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurr(0)
        , pAvail(0)
        , pCurrAddPos(0)
        , pCurrHeadPos(0)
        , Size(0)
    {
    }

    ~BSTObjectArena();

    unsigned int QSize() const { return Size; }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pNewPage = pAvail;
            if (pNewPage)
            {
                pAvail = pNewPage->pNext;
            }
            else
            {
                pNewPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (pNewPage)
            {
                pNewPage->pNext = 0;
                *ppTail = pNewPage;
                ppTail = &pNewPage->pNext;
                pCurr = pNewPage;
                pCurrAddPos = pNewPage->cBuffer;
            }
            else
            {
                pCurrAddPos = 0;
                pCurr = 0;
            }
            if (!pCurrHeadPos)
            {
                pCurrHeadPos = pCurrAddPos;
            }
        }
        ++Size;
        char* pRet = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        return pRet;
    }

    unsigned int Add(const T& arItem)
    {
        void* pMem = Reserve();
        if (pMem)
        {
            ::new (reinterpret_cast<hkPlacementNewArg*>(pMem)) T(arItem);
        }
        return Size;
    }

    Iterator Begin()
    {
        return (pCurrHeadPos == pCurrAddPos)
            ? End()
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator End()
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= PageEnd(pCurr))
        {
            if (pCurr->pNext)
            {
                pPos = pCurr->pNext->cBuffer;
            }
        }
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Iterator begin() { return Begin(); }
    Iterator end() { return End(); }

    static const char* PageEnd(const Page* apPage)
    {
        return apPage->cBuffer + sizeof(apPage->cBuffer);
    }
    static const T* PageEndT(const Page* apPage)
    {
        return reinterpret_cast<const T*>(PageEnd(apPage));
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    const T* pCurrent;
};

template <class T, class TAlloc = BSTArrayHeapAllocator>
class BSTArray : public TAlloc, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(!this->size ? 0 : static_cast<const T*>(this->data));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(!this->size ? 0 : static_cast<const T*>(this->data) + this->size);
    }
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
    unsigned int QSize() const { return this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BShkbUtils
{
    // src: PDB 1.10.155
    struct SavedHavokQsTransformData
    {
        void GetTransform(hkQsTransformf& arOut) const
        {
            memcpy_s(&arOut, sizeof(arOut), TransformData, sizeof(TransformData));
        }

        char TransformData[48];
    };

    // src: PDB 1.10.155
    struct SavedHavokVectorData
    {
        void GetVector(hkVector4f& arOut) const
        {
            memcpy_s(&arOut, sizeof(arOut), VectorData, sizeof(VectorData));
        }

        char VectorData[16];
    };

    // src: PDB 1.10.155
    struct SavedStateMachineData
    {
        BSFixedString ActiveStateName;
        SubgraphIdentifier ActiveSubgraphIdentifier;
        int iActiveStateID;
        unsigned short usActiveTransitionInfoArrayIndex;
        unsigned short usNumActiveTransitions;
        unsigned short usIntervalTransitionInfoArrayIndex;
        unsigned short usNumIntervalTransitions;
    };

    // src: PDB 1.10.155
    struct ClipGeneratorSaveData
    {
        BSFixedString sAnimationFileName;
        float fClipLocalTime;
    };

    // src: PDB 1.10.155
    struct SavedActiveTransitionInfo
    {
        SubgraphIdentifier StateMachineTransitionHeldIdentifier;
        BSFixedString FromStateName;
        SubgraphIdentifier FromStateIdentifier;
        BSFixedString ToStateName;
        SubgraphIdentifier ToStateIdentifier;
        BSFixedString StateMachineTransitionHeldName;
        BSFixedString EventName;
        int iToStateID;
        float TimeInTransition;
        short sStateMachineTransitionHeldID;
        unsigned short usTransitionIndex;
        short sFromStateIndex;
        bool bGlobalTransition;
        bool bApplySelfTransition;
    };

    // src: PDB 1.10.155
    struct SavedIntervalTransitionInfo
    {
        BSFixedString ToStateName;
        BSFixedString EventName;
        bool bWildcardTransition;
        bool bInsideInitiateInterval;
        bool bInsideTriggerInterval;
    };

    // src: PDB 1.10.155
    struct SavedLookAtModifierBoneData
    {
        unsigned char pad[0xfc];
    };

    // src: PDB 1.10.155
    struct SavedLookAtModifierData
    {
        bool bPrevLookAtTarget;
        bool bTargetOutsideLimitsPrev;
        bool bUseCustomRefPose;
        float fRefPoseGain;
        bool bSnapToTarget;
        BSScrapArray<SavedLookAtModifierBoneData> bonesA;
        BSScrapArray<SavedLookAtModifierBoneData> eyeBonesA;
    };

    // src: PDB 1.10.155
    struct SavedTweenerModifierData
    {
        SavedHavokQsTransformData CurrentTransform;
        SavedHavokQsTransformData StartTransform;
        float fDuration;
        float fTime;
    };

    // src: PDB 1.10.155
    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData StartWS;
        SavedHavokQsTransformData StartMS;
        SavedHavokQsTransformData EndWS;
        float fCurrentLerp;
        bool bLeadChar;
        bool bAtMark;
    };

    // src: PDB 1.10.155
    struct SavedPoseMatchingGenData
    {
        int iCurrentMatch;
        int iBestMatch;
        float fTimeSinceBetterMatch;
        float fError;
        short sMode;
        bool bResetCurrentMatchLocalTime;
    };

    // src: PDB 1.10.155
    struct SavedDirectAtModifierData
    {
        bool bFirstModify;
        float fHeadingOffset;
        float fPitchOffset;
        bool bUseSourceBonePoseCapture;
        float fSourceBonePoseGain;
        SavedHavokQsTransformData SourceBonePoseCapture;
        SavedHavokQsTransformData SourceBonePose;
        SavedHavokVectorData SourceBoneDirWS;
        bool SnapToTarget;
    };

    // src: PDB 1.10.155
    struct SavedLayerGeneratorData
    {
        unsigned int LayerStartIndex;
        unsigned int NumberOfLayers;
    };

    // src: PDB 1.10.155
    struct SavedLayerData
    {
        BSFixedString LayersGeneratorName;
        float OnFraction;
        unsigned char FadingState;
    };

    // src: PDB 1.10.155
    struct SavedManualSelectorGeneratorData
    {
        BSFixedString CurrentGeneratorName;
        short CurrentGeneratorIndex;
        unsigned short ActiveTransitionInfoArrayIndex;
        unsigned short NumActiveTransitions;
    };

    // src: PDB 1.10.155
    struct DataToSave
    {
        DataToSave();
        ~DataToSave();

        BSTObjectArena<BSTTuple<BSFixedString, SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32> StateMachineData;
        BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32> ClipData;
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> GamebryoSequenceData;
        BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32> EventDrivenModifierData;
        BSTObjectArena<SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32> ActiveTransitionDataA;
        BSTObjectArena<SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32> IntervalTransitionDataA;
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> TimerModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> LimbIKModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32> LookAtModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32> PassByTargetTriggerModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32> TweenerModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedSyncClipGenData>, BSTObjectArenaScrapAlloc, 32> SyncClipGeneratorData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32> PoseMatchGeneratorData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32> DirectAtModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32> LayerGeneratorData;
        BSTObjectArena<SavedLayerData, BSTObjectArenaScrapAlloc, 32> LayerData;
        BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32> LimbCycleModifierData;
        BSTObjectArena<BSTTuple<BSFixedString, SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32> ManualSelectorGeneratorData;
    };
}

// src: PDB 1.10.155
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite();
    // Overloaded virtuals in reverse vtable slot order for MSVC ABI (slots 14..1)
    virtual bool WriteImpl(const char* const&) = 0;
    virtual bool WriteImpl(const unsigned __int64&) = 0;
    virtual bool WriteImpl(const unsigned int&) = 0;
    virtual bool WriteImpl(const int&) = 0;
    virtual bool WriteImpl(const unsigned short&) = 0;
    virtual bool WriteImpl(const short&) = 0;
    virtual bool WriteImpl(const unsigned char&) = 0;
    virtual bool WriteImpl(const bool&) = 0;
    virtual bool WriteImpl(const float&) = 0;
    virtual bool WriteImpl(const BSResource::ID&) = 0;
    virtual bool WriteImpl(const hkVector4f&) = 0;
    virtual bool WriteImpl(const hkQuaternionf&) = 0;
    virtual bool WriteImpl(const hkQsTransformf&) = 0;
    virtual bool WriteImpl(const SubgraphIdentifier&) = 0;

    template <class T>
    bool Write(const T& arData)
    {
        return WriteImpl(arData);
    }

    bool Write(const BSFixedString& arData)
    {
        const char* pStr = arData.QString();
        return WriteImpl(pStr);
    }

};

class hkbNode;
class hkbVariableValueSet;

// src: PDB 1.10.155
class hkbEventPayload : public hkReferencedObject
{
};

// src: PDB 1.10.155
class hkbStringEventPayload : public hkbEventPayload
{
public:
    hkStringPtr m_data;
};

// src: PDB 1.10.155
class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

// src: PDB 1.10.155
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;
};

// src: PDB 1.10.155
template <typename T>
class hkQueue
{
public:
    hkQueue()
        : m_data(0)
        , m_capacity(0)
        , m_head(0)
        , m_tail(0)
        , m_elementsInUse(0)
    {
    }

    ~hkQueue()
    {
        int cap = m_capacity;
        if (cap)
        {
            T* data = m_data;
            hkMemoryRouter::getInstance().heap().blockFree(data, cap * sizeof(T));
        }
    }

    hkBool isEmpty() const
    {
        return m_elementsInUse == 0;
    }

    void dequeue(T& element)
    {
        element = m_data[m_head++];
        if (m_head == m_capacity)
        {
            m_head = 0;
        }
        --m_elementsInUse;
    }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PDB 1.10.155
class hkbEventQueue
{
public:
    hkbEventQueue() {}
    ~hkbEventQueue() {}

    bool isEmpty() const { return m_queue.isEmpty(); }
    void enqueueAll(hkbEventQueue& other);

    const hkbEvent dequeue()
    {
        hkbEvent e;
        m_queue.dequeue(e);
        return e;
    }

    hkQueue<hkbEvent> m_queue;
};

// src: PDB 1.10.155
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    unsigned char pad10[0x50];
    hkbVariableValueSet* m_variableInitialValues;
    unsigned char pad68[0x8];
};

// src: PDB 1.10.155
class hkbBehaviorGraph : public hkReferencedObject
{
public:
    unsigned char pad10[0xb8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    unsigned char padD0[0x40];
    hkbVariableValueSet* m_variableValueSet;
    unsigned char pad118[0x98];
};

// src: PDB 1.10.155
class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char pad10[0xa8];
    hkbEventQueue* m_eventQueue;
    unsigned char padC0[0x18];
};

namespace BShkbUtils
{
    void CollectSaveInformation(hkbCharacter& arCharacter, bool abSaveClipInfo, DataToSave& arOutData);
}

// src: PDB 1.10.155
template <class TKey, class TValue>
struct BSTScatterTableEntrySimple
{
    TKey Key;
    TValue Value;
    BSTScatterTableEntrySimple* pNext;
};

template <class TKey, class TValue>
class BSTHashMapSimple
{
public:
    typedef BSTScatterTableEntrySimple<TKey, TValue> EntryType;

    struct const_iterator
    {
        const EntryType* pCurr;
        const EntryType* pEnd;

        const_iterator() : pCurr(0), pEnd(0) {}
        const_iterator(const EntryType* apCurr, const EntryType* apEnd)
            : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const const_iterator& arRhs) const { return pCurr != arRhs.pCurr; }
        const_iterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && !pCurr->pNext);
            return *this;
        }
    };

    static const EntryType* GetOccupied(const EntryType* apStart, const EntryType* apEnd)
    {
        bool bFound = false;
        while (!bFound && apStart < apEnd)
        {
            if (apStart->pNext)
                bFound = true;
            else
                ++apStart;
        }
        return apStart;
    }

    const_iterator begin() const
    {
        const EntryType* pCurr = 0;
        const EntryType* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pCurr = GetOccupied(pTable, pEnd);
        }
        return const_iterator(pCurr, pEnd);
    }

    const_iterator end() const
    {
        if (pTable)
        {
            return const_iterator(pTable + uiSize, pTable + uiSize);
        }
        return const_iterator(0, 0);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator endIt = end();
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (; it != endIt && result == BSContainer::Continue; ++it)
        {
            result = arFunctor(it.pCurr->Key, it.pCurr->Value);
        }
        return result;
    }

    unsigned char pad00[0x0c];
    unsigned int uiSize;
    unsigned char pad10[0x18];
    EntryType* pTable;
};

namespace BShkbHkxDB
{
    // src: PDB 1.10.155
    class ProjectDBData
    {
    public:
        unsigned char pad00[0x78];
        BSTHashMapSimple<BSFixedString, int> mNameToVariableID;
        unsigned char padA8[0x30];
        BSTArray<BSFixedString, BSTArrayHeapAllocator> EventNamesA;
    };
}

namespace
{
    // src: PDB 1.10.155
    struct SaveVariablesFunctor
    {
        SaveVariablesFunctor(hkbBehaviorGraph& arhkbBehaviorGraph, IAnimationStreamWrite& arWriteTo)
            : rhkbBehaviorGraph(arhkbBehaviorGraph), rWriteTo(arWriteTo) {}

        BSContainer::ForEachResult operator()(const BSFixedString& arName, int aiVarIndex) const;

        hkbBehaviorGraph& rhkbBehaviorGraph;
        IAnimationStreamWrite& rWriteTo;
    };

    // src: PDB 1.10.155
    void WriteSavedLookAtModifierBoneData(IAnimationStreamWrite& arWriteTo, const BShkbUtils::SavedLookAtModifierBoneData& arData);
}

// src: PDB 1.10.155
class BShkbAnimationGraph
{
public:
    unsigned char pad000[0x1c8];
    mutable hkbCharacter CharacterInstance;
    unsigned char pad2A0[0xd0];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;

private:
    bool SaveImpl(IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo) const;
};

// src: PC_PDB_2019 0x141622430
bool BShkbAnimationGraph::SaveImpl(IAnimationStreamWrite& arWriteTo, bool abSaveClipInfo) const
{
    BShkbUtils::DataToSave saveData;
    BShkbUtils::CollectSaveInformation(CharacterInstance, abSaveClipInfo, saveData);

    arWriteTo.Write(saveData.StateMachineData.QSize());
    for (auto it = saveData.StateMachineData.Begin(); it != saveData.StateMachineData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second.iActiveStateID);
        arWriteTo.Write(it->second.ActiveStateName);
        arWriteTo.Write(it->second.ActiveSubgraphIdentifier);
        arWriteTo.Write(it->second.usActiveTransitionInfoArrayIndex);
        arWriteTo.Write(it->second.usNumActiveTransitions);
        arWriteTo.Write(it->second.usIntervalTransitionInfoArrayIndex);
        arWriteTo.Write(it->second.usNumIntervalTransitions);
    }

    arWriteTo.Write(saveData.ClipData.QSize());
    for (auto it = saveData.ClipData.Begin(); it != saveData.ClipData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second.sAnimationFileName);
        arWriteTo.Write(it->second.fClipLocalTime);
    }

    arWriteTo.Write(saveData.GamebryoSequenceData.QSize());
    for (auto it = saveData.GamebryoSequenceData.Begin(); it != saveData.GamebryoSequenceData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    if (sphkbBehaviorGraph.val() &&
        sphkbBehaviorGraph.val()->m_data.val() &&
        sphkbBehaviorGraph.val()->m_data.val()->m_variableInitialValues &&
        sphkbBehaviorGraph.val()->m_variableValueSet)
    {
        SaveVariablesFunctor saveVarFunctor(*sphkbBehaviorGraph.val(), arWriteTo);
        pProjectDBData->mNameToVariableID.ForEach(saveVarFunctor);
    }
    arWriteTo.Write(DAT_145b02d08);

    arWriteTo.Write(saveData.EventDrivenModifierData.QSize());
    for (auto it = saveData.EventDrivenModifierData.Begin(); it != saveData.EventDrivenModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.ActiveTransitionDataA.QSize());
    for (auto it = saveData.ActiveTransitionDataA.Begin(); it != saveData.ActiveTransitionDataA.End(); ++it)
    {
        arWriteTo.Write(it->StateMachineTransitionHeldName);
        arWriteTo.Write(it->StateMachineTransitionHeldIdentifier);
        arWriteTo.Write(it->FromStateName);
        arWriteTo.Write(it->FromStateIdentifier);
        arWriteTo.Write(it->ToStateName);
        arWriteTo.Write(it->ToStateIdentifier);
        arWriteTo.Write(it->TimeInTransition);
        arWriteTo.Write(it->iToStateID);
        arWriteTo.Write(it->sStateMachineTransitionHeldID);
        arWriteTo.Write(it->sFromStateIndex);
        arWriteTo.Write(it->usTransitionIndex);
        arWriteTo.Write(it->EventName);
        arWriteTo.Write(it->bGlobalTransition);
        arWriteTo.Write(it->bApplySelfTransition);
    }

    arWriteTo.Write(saveData.IntervalTransitionDataA.QSize());
    for (auto it = saveData.IntervalTransitionDataA.Begin(); it != saveData.IntervalTransitionDataA.End(); ++it)
    {
        arWriteTo.Write(it->ToStateName);
        arWriteTo.Write(it->EventName);
        arWriteTo.Write(it->bWildcardTransition);
        arWriteTo.Write(it->bInsideInitiateInterval);
        arWriteTo.Write(it->bInsideTriggerInterval);
    }

    arWriteTo.Write(saveData.TimerModifierData.QSize());
    for (auto it = saveData.TimerModifierData.Begin(); it != saveData.TimerModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.LimbIKModifierData.QSize());
    for (auto it = saveData.LimbIKModifierData.Begin(); it != saveData.LimbIKModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.LookAtModifierData.QSize());
    for (auto it = saveData.LookAtModifierData.Begin(); it != saveData.LookAtModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        const BShkbUtils::SavedLookAtModifierData& rData = it->second;
        arWriteTo.Write(rData.bPrevLookAtTarget);
        arWriteTo.Write(rData.bTargetOutsideLimitsPrev);
        arWriteTo.Write(rData.bUseCustomRefPose);
        arWriteTo.Write(rData.fRefPoseGain);
        arWriteTo.Write(rData.bSnapToTarget);
        arWriteTo.Write(rData.bonesA.QSize());
        arWriteTo.Write(rData.eyeBonesA.QSize());
        for (const auto& bone : rData.bonesA)
        {
            WriteSavedLookAtModifierBoneData(arWriteTo, bone);
        }
        for (const auto& eyeBone : rData.eyeBonesA)
        {
            WriteSavedLookAtModifierBoneData(arWriteTo, eyeBone);
        }
    }

    arWriteTo.Write(saveData.PassByTargetTriggerModifierData.QSize());
    for (auto it = saveData.PassByTargetTriggerModifierData.Begin(); it != saveData.PassByTargetTriggerModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.TweenerModifierData.QSize());
    for (auto it = saveData.TweenerModifierData.Begin(); it != saveData.TweenerModifierData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        hkQsTransformf currentTransform;
        hkQsTransformf startTransform;
        it->second.CurrentTransform.GetTransform(currentTransform);
        it->second.StartTransform.GetTransform(startTransform);
        arWriteTo.Write(currentTransform);
        arWriteTo.Write(startTransform);
        arWriteTo.Write(it->second.fDuration);
        arWriteTo.Write(it->second.fTime);
    }

    arWriteTo.Write(saveData.SyncClipGeneratorData.QSize());
    for (auto it = saveData.SyncClipGeneratorData.Begin(); it != saveData.SyncClipGeneratorData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        hkQsTransformf tempTransf;
        it->second.StartWS.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        it->second.StartMS.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        it->second.EndWS.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        arWriteTo.Write(it->second.fCurrentLerp);
        arWriteTo.Write(it->second.bLeadChar);
        arWriteTo.Write(it->second.bAtMark);
    }

    hkbEventQueue* pEventQueue = CharacterInstance.m_eventQueue;
    BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32> eventToWriteA;
    if (pEventQueue && !pEventQueue->isEmpty() && pProjectDBData)
    {
        hkbEventQueue tempQueue;
        tempQueue.enqueueAll(*pEventQueue);
        const BShkbHkxDB::ProjectDBData* pDBData = pProjectDBData;
        BSTTuple<BSFixedString, BSFixedString> eventToAdd;
        while (!tempQueue.isEmpty())
        {
            const hkbEvent evt = tempQueue.dequeue();
            if (evt.m_id > 0 && static_cast<unsigned int>(evt.m_id) < pDBData->EventNamesA.QSize())
            {
                eventToAdd.first = pDBData->EventNamesA[evt.m_id];
                eventToAdd.second = BSFixedString(
                    (evt.m_payload ? static_cast<const hkbStringEventPayload*>(evt.m_payload)->m_data : hkStringPtr("")).cString());
                eventToWriteA.Add(eventToAdd);
            }
        }
    }

    arWriteTo.Write(eventToWriteA.QSize());
    for (auto it = eventToWriteA.Begin(); it != eventToWriteA.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second);
    }

    arWriteTo.Write(saveData.PoseMatchGeneratorData.QSize());
    for (auto it = saveData.PoseMatchGeneratorData.Begin(); it != saveData.PoseMatchGeneratorData.End(); ++it)
    {
        arWriteTo.Write(it->first);
        arWriteTo.Write(it->second.sMode);
        arWriteTo.Write(it->second.iBestMatch);
        arWriteTo.Write(it->second.iCurrentMatch);
        arWriteTo.Write(it->second.fError);
        arWriteTo.Write(it->second.bResetCurrentMatchLocalTime);
        arWriteTo.Write(it->second.fTimeSinceBetterMatch);
    }

    arWriteTo.Write(saveData.DirectAtModifierData.QSize());
    for (auto& elem : saveData.DirectAtModifierData)
    {
        hkQsTransformf tempTransf;
        hkVector4f tempVec;
        const auto& rData = elem.second;
        arWriteTo.Write(elem.first);
        arWriteTo.Write(rData.bFirstModify);
        arWriteTo.Write(rData.fHeadingOffset);
        arWriteTo.Write(rData.fPitchOffset);
        arWriteTo.Write(rData.bUseSourceBonePoseCapture);
        arWriteTo.Write(rData.fSourceBonePoseGain);
        rData.SourceBonePoseCapture.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        rData.SourceBonePose.GetTransform(tempTransf);
        arWriteTo.Write(tempTransf);
        rData.SourceBoneDirWS.GetVector(tempVec);
        arWriteTo.Write(tempVec);
        arWriteTo.Write(rData.SnapToTarget);
    }

    arWriteTo.Write(saveData.LayerGeneratorData.QSize());
    for (auto& elem : saveData.LayerGeneratorData)
    {
        arWriteTo.Write(elem.first);
        arWriteTo.Write(elem.second.LayerStartIndex);
        arWriteTo.Write(elem.second.NumberOfLayers);
    }

    arWriteTo.Write(saveData.LayerData.QSize());
    for (auto& elem : saveData.LayerData)
    {
        arWriteTo.Write(elem.LayersGeneratorName);
        arWriteTo.Write(elem.OnFraction);
        arWriteTo.Write(elem.FadingState);
    }

    arWriteTo.Write(saveData.LimbCycleModifierData.QSize());
    for (auto& elem : saveData.LimbCycleModifierData)
    {
        arWriteTo.Write(elem.first);
        arWriteTo.Write(elem.second);
    }

    arWriteTo.Write(saveData.ManualSelectorGeneratorData.QSize());
    for (auto& elem : saveData.ManualSelectorGeneratorData)
    {
        arWriteTo.Write(elem.first);
        arWriteTo.Write(elem.second.ActiveTransitionInfoArrayIndex);
        arWriteTo.Write(elem.second.NumActiveTransitions);
        arWriteTo.Write(elem.second.CurrentGeneratorName);
        arWriteTo.Write(elem.second.CurrentGeneratorIndex);
    }

    return true;
}
}   // namespace f4m_141622430
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
