// src/f4staging/f4blk_1405d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405d8f80
namespace f4m_1405d8f80 {
// src: PC_PDB_2019 0x1405d8f80

class BGSLoadFormBuffer;
class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(unsigned int auiChangeFlags);   // +0x68
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BGSLocation
{
public:
    char pad00[0x108];
    volatile int iLoadedCount;   // +0x108
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual BGSBaseAlias* GetLinkedAlias();   // +0x38
    void LinkToAlias(BGSBaseAlias* apAlias);
    char pad08[0x1c - 0x08];
    unsigned int uiFlags;   // +0x1c
};

class QueuedPromoteReferencesTask
{
public:
    void FUN_14018b790();   // Finish
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask
{
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSStoryTeller
{
public:
    void AddQuestToTopicArrays(TESQuest& arQuest);
};

extern "C" BGSStoryTeller* DAT_1458d0778;

class TESQuest : public TESForm
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void LoadAllChildData();
    bool GetRestartFlag() const { return static_cast<bool>((usFlags >> 14) & 1); }

    char pad08[0x70 - 0x08];
    BSTArray<BGSBaseAlias*> pAliasesA;    // +0x70
    char pad88[0xd8 - 0x88];
    BGSLocation* pNonDormantLocation;     // +0xd8
    char padE0[0xf4 - 0xe0];
    union {
        unsigned short usFlags;             // +0xf4
        struct {
            unsigned char bStartGameEnabled : 1;
        };
    };
    char padF6[0x2d0 - 0xf6];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;   // +0x2d0
};

void TESQuest::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::FinishLoadGame(apLoadGameBuffer);
    if (GetRestartFlag() && (!pNonDormantLocation || pNonDormantLocation->iLoadedCount > 0) && GetRestartFlag()) {
        if (bStartGameEnabled) {
            LoadAllChildData();
            DAT_1458d0778->AddQuestToTopicArrays(*this);
        }
        usFlags &= ~0x4000;
        AddChange(2);
    }
    if (spPromoteTask) {
        spPromoteTask->FUN_14018b790();
    }
    else {
        for (BSTArray<BGSBaseAlias*>::const_iterator kIter = pAliasesA.begin(), kEnd = pAliasesA.end(); kIter != kEnd; ++kIter) {
            BGSBaseAlias* pAlias = *kIter;
            if (pAlias && static_cast<bool>((pAlias->uiFlags >> 20) & 1)) {
                BGSBaseAlias* pLinked = pAlias->GetLinkedAlias();
                if (pLinked)
                    pAlias->LinkToAlias(pLinked);
            }
        }
    }
}
}   // namespace f4m_1405d8f80
