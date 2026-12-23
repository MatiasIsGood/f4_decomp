// src/f4staging/f4blk_1407f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <intrin.h>

// @f4 0x1407fd040
namespace f4m_1407fd040 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
struct TESFileContainer {
    const class TESFileArray* pSourceFiles;
};
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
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
            // The handle index is kept in the upper bits of the object's reference count.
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

class TESTopic;
class TESGlobal;
class DialogueItem;
struct TESConditionItem;
class TESCondition { TESConditionItem* head; };

// Partial layout. Private member names describe their observed uses.
class TESTopicInfo : public TESForm {
public:
    bool IsInfoGroup() const { return (iFormFlags & (1 << 6)) != 0; }
    bool CanResetGroup() const { return (infoFlags & (1 << 11)) == 0; }
    void ClearChildInfoSaidData();

    TESTopic* parentTopic;
    TESGlobal* resetGlobal;
    TESTopicInfo* sharedInfo;
    TESCondition conditions;
    uint16_t infoIndex;
    uint8_t uiUnknown42;  // meaning unknown
    uint16_t infoFlags;
};

class TESTopic {
public:
    TESTopicInfo* GetMatchingInfo(bool&, TESObjectREFR*, TESObjectREFR*, bool, TESTopic*,
        BSSimpleList<DialogueItem*>*, TESTopicInfo*) const;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    void Remove(unsigned int index, unsigned int count);
};

class TESQuest {
public:
    class GetAllMatchingInfosFunctor {
    public:
        BSTArray<TESTopicInfo*>* candidates;
        BSPointerHandle<TESObjectREFR> actor;
        BSPointerHandle<TESObjectREFR> target;
        bool checkSaid;
        TESTopic* topic;
        uint64_t uiUnknown20;  // meaning unknown
        bool matched;
    };
};

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int minimum, unsigned int maximum);
}

namespace {
class GetRunningQuestTopicInfoFunctor {
public:
    void PickRandomTopic();
    BSTArray<TESTopicInfo*> candidates;
    TESTopicInfo* selectedInfo;
    TESQuest::GetAllMatchingInfosFunctor query;
};

// src: PC_PDB_2019 0x1407fd040
void GetRunningQuestTopicInfoFunctor::PickRandomTopic()
{
    if (!candidates.size)
        return;

    const unsigned int index = BSRandom::UnsignedInt(0, candidates.size);
    TESTopicInfo* group = candidates[index];
    selectedInfo = group;
    if (!group || !group->IsInfoGroup())
        return;

    TESTopic* topic = group->parentTopic;
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> HandleInterface;
    NiPointer<TESObjectREFR> spactor;
    HandleInterface::GetSmartPointer(query.actor, spactor);
    NiPointer<TESObjectREFR> sptarget;
    HandleInterface::GetSmartPointer(query.target, sptarget);
    selectedInfo = topic->GetMatchingInfo(query.matched, spactor, sptarget, query.checkSaid,
        0, 0, group);
    if (!selectedInfo) {
        if (group->CanResetGroup()) {
            group->ClearChildInfoSaidData();
            selectedInfo = topic->GetMatchingInfo(query.matched, spactor, sptarget, query.checkSaid,
                0, 0, group);
        }
        if (!selectedInfo) {
            candidates.Remove(index, 1);
            PickRandomTopic();
        }
    }
}
}
}   // namespace f4m_1407fd040
