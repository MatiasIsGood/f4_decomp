// src/f4staging/f4blk_1405d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405de200
namespace f4m_1405de200 {
// src: PC_PDB_2019 0x1405de200
// Loads every child form of a quest from each file that touches it, initializes the
// loaded forms, then finishes the scenes and marks the quest's children as loaded.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern __declspec(thread) bool DAT_146a8c6f9;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    struct iterator
    {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)pBuffer); }
    iterator end() const { return iterator(!size ? 0 : (T*)pBuffer + size); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)data); }
    iterator end() const { return iterator(!size ? 0 : (T*)data + size); }
};

class TESFile;

struct TESFileArray
{
    TESFile** pFiles;
    uint32_t uiCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    void InitItem();

    bool GetInitialized() const { return (uiFormFlags >> 3) & 1; }
    uint32_t GetFileCount() const { return pSourceFiles ? pSourceFiles->uiCount : 0; }

    TESFileArray* pSourceFiles;  // +0x08
    uint32_t uiFormFlags;        // +0x10
    uint32_t uiFormID;           // +0x14
    uint16_t usInGameFormFlags;  // +0x18
    uint8_t cFormType;           // +0x1a
};

class BGSScene : public TESForm
{
public:
    void CopyInheritedPhasesAndActions();
};

class IOManager
{
public:
    void Pause();
    void Resume();

    bool PauseIfOtherThread()
    {
        if (GetCurrentThreadId() != uiThreadID)
        {
            Pause();
            return true;
        }
        return false;
    }

    uint8_t unk0000[0x1420];
    uint32_t uiThreadID;  // +0x1420
};
extern IOManager* DAT_145fff088;

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
    void InitForms(bool abFull);

    bool GetLoading() const { return (uiFlags >> 1) & 1; }

    uint8_t unk000[0x360];
    uint32_t uiFlags;  // +0x360
};
extern BGSSaveLoadGame* DAT_145a73360;

struct QUEST_DATA
{
    float fQuestDelayTime;
    uint16_t usFlags;
    uint8_t cPriority;
    uint8_t cQuestType;
};

class TESQuest : public TESForm
{
public:
    void LoadAllChildData();
    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedForms);

    struct TopicInfoInit
    {
        char unused;
    };
    void FUN_1405eb0c0(TopicInfoInit& arFunctor);

    bool GetChildDataLoaded() const { return (data.usFlags >> 15) & 1; }

    uint8_t unk020[0xf0 - 0x20];
    QUEST_DATA data;                  // +0xf0
    uint8_t unk0f8[0x290 - 0xf8];
    BSTArray<BGSScene*> ScenesA;      // +0x290
};

void TESQuest::LoadAllChildData()
{
    if (GetChildDataLoaded())
        return;

    const bool bpaused = DAT_145fff088->PauseIfOtherThread();

    const bool bold = DAT_146a8c6f9;
    DAT_146a8c6f9 = true;

    BSScrapArray<TESForm*> loadedformsA;
    const uint32_t uiFiles = GetFileCount();
    for (uint32_t i = 0; i < uiFiles; ++i)
        LoadAllChildDataFromFile(GetFile(i), loadedformsA);

    for (TESForm* pform : loadedformsA)
    {
        if (pform && !pform->GetInitialized())
            pform->InitItem();
    }
    for (TESForm* pform : loadedformsA)
    {
        if (pform->cFormType == 0x7e)
            static_cast<BGSScene*>(pform)->CopyInheritedPhasesAndActions();
    }

    TopicInfoInit kinit = TopicInfoInit();
    FUN_1405eb0c0(kinit);

    for (BGSScene* pscene : ScenesA)
    {
        DAT_145a73360->LoadForm(pscene);
        pscene->uiFormFlags &= ~0x200000;
    }
    if (!DAT_145a73360->GetLoading())
        DAT_145a73360->InitForms(false);

    DAT_146a8c6f9 = bold;
    data.usFlags |= 0x8000;
    if (bpaused)
        DAT_145fff088->Resume();
}
}   // namespace f4m_1405de200
