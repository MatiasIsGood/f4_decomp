#include "f4_common.h"
#include <string.h>

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game's global array new/delete: its heap, no failure check.
inline void* __cdecl operator new[](size_t uiSize)
{
    return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
}

inline void __cdecl operator delete[](void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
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

class TESFile;
class TESFileContainer;
class TESForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void UnknownVirtual08();   // placeholder slot, unused here
    virtual void UnknownVirtual10();   // placeholder slot, unused here
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* apOwner);
};

class TESForm : public BaseFormComponent
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer* SourceFiles;     // 0x08
    unsigned int iFormFlags;           // 0x10
    unsigned int iFormID;              // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;           // 0x1a
};

class TESIdleForm : public TESForm
{
public:
    bool CheckIdleEvent() const;
};

class BGSIdleCollection : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);
    void RemoveIdleAtIndex(unsigned int auiIndex);

    unsigned char cIdleFlags;          // 0x08
    unsigned char cIdleCount;          // 0x09
    TESIdleForm** pIdleArray;          // 0x10
    float fTimerCheckForIdle;          // 0x18
};

// Same unit as the target; the compiler inlines it at one call site.  src: PC_PDB_2019 0x1401406e0
inline void BGSIdleCollection::RemoveIdleAtIndex(unsigned int auiIndex)
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(0x62), false, 0, 0);
    if (auiIndex < cIdleCount)
    {
        if (cIdleCount == 1)
        {
            cIdleCount = 0;
            delete[] pIdleArray;
            pIdleArray = 0;
        }
        else
        {
            --cIdleCount;
            TESIdleForm** pNewArray = new TESIdleForm*[cIdleCount];
            if ((int)auiIndex > 0)
                memcpy(pNewArray, pIdleArray, (int)auiIndex * sizeof(TESIdleForm*));
            int iRemaining = cIdleCount - auiIndex;
            if (iRemaining > 0)
                memcpy(&pNewArray[auiIndex], &pIdleArray[auiIndex + 1], iRemaining * sizeof(TESIdleForm*));
            delete[] pIdleArray;
            pIdleArray = pNewArray;
        }
    }
}

// src: PC_PDB_2019 0x1401400c0
void BGSIdleCollection::InitComponent(TESForm* apOwner)
{
    for (unsigned int i = 0; i < cIdleCount; ++i)
    {
        unsigned int iid = (unsigned int)(uintptr_t)pIdleArray[i];
        TESForm::AddCompileIndex(iid, apOwner->GetFile(-1));
        TESIdleForm* pIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(iid));
        if (pIdle)
        {
            if (pIdle->CheckIdleEvent())
            {
                pIdleArray[i] = pIdle;
            }
            else
            {
                RemoveIdleAtIndex(i);
                --i;
            }
        }
        else
        {
            RemoveIdleAtIndex(i);
            --i;
        }
    }
}
