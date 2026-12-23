// src/f4staging/f4blk_140570000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"

// @f4 0x140574be0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140574be0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apEntry) : pEntry(apEntry) {}

    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pEntry != arRhs.pEntry; }
    BSTArrayConstIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    const T& operator*() const { return *pEntry; }

    const T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& arVisitor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = arVisitor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class BGSBaseAlias
{
public:
    char pad00[0x1c];
    unsigned int uiFlags;    // 0x1C
};

class TESGlobal;

class TESQuest
{
public:
    bool HasJournalEntry() const;

    char pad00[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;    // 0x70
    char pad88[0x2a8 - 0x88];
    BSTArray<TESGlobal*>* pTextGlobalA;   // 0x2A8
};

class BGSQuestInstanceText
{
public:
    struct StringData;
    struct GlobalValueData;

    BGSQuestInstanceText(unsigned int auiID) : uiID(auiID), usJournalStage(0), ucJournalStageItem(0) {}

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    static BGSQuestInstanceText* CreateInstanceData(const TESQuest* apQuest, unsigned int auiInstanceID);
    void AddAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    void AddGlobal(const TESGlobal* apGlobal);

    unsigned int uiID;
    BSTArray<StringData> StringDataA;
    BSTArray<GlobalValueData> ValueDataA;
    unsigned short usJournalStage;
    unsigned char ucJournalStageItem;
};

// Visits a quest's text aliases and text globals, building the instance text on the first one.  src: symbol map (name)
struct QuestInstanceDataCollectFunc
{
    // @f4-second-body 0x140576330
    BSContainer::ForEachResult operator()(const BGSBaseAlias* apAlias)
    {
        if (apAlias) {
            bool bStoresText = (apAlias->uiFlags >> 8) & 1;    // src: reasoned (flag 0x100: the alias fills quest text)
            if (bStoresText) {
                AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6c), false, 0, 0);
                if (!pInstanceData)
                    pInstanceData = new BGSQuestInstanceText(uiInstanceID);
                pInstanceData->AddAlias(apAlias, pQuest);
            }
        }
        return BSContainer::kContinue;
    }

    // @f4-second-body 0x140576400
    BSContainer::ForEachResult operator()(const TESGlobal* apGlobal)
    {
        if (apGlobal) {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6c), false, 0, 0);
            if (!pInstanceData)
                pInstanceData = new BGSQuestInstanceText(uiInstanceID);
            pInstanceData->AddGlobal(apGlobal);
        }
        return BSContainer::kContinue;
    }

    const TESQuest* pQuest;                    // src: reasoned
    unsigned int uiInstanceID;                 // src: reasoned
    BGSQuestInstanceText* pInstanceData;       // src: reasoned
};

// src: PC_PDB_2019 0x140574be0
BGSQuestInstanceText* BGSQuestInstanceText::CreateInstanceData(const TESQuest* apQuest, unsigned int auiInstanceID)
{
    QuestInstanceDataCollectFunc kCollect = { apQuest, auiInstanceID, 0 };
    apQuest->pAliasesA.ForEach(kCollect);
    if (apQuest->pTextGlobalA)
        apQuest->pTextGlobalA->ForEach(kCollect);
    if (!kCollect.pInstanceData && apQuest->HasJournalEntry())
        kCollect.pInstanceData = new BGSQuestInstanceText(auiInstanceID);
    return kCollect.pInstanceData;
}
}   // namespace f4m_140574be0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
