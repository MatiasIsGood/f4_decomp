// src/f4staging/f4blk_140370000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14037d8e0
namespace f4m_14037d8e0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    void* pData;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
};

class __declspec(novtable) TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName() {}
    BSFixedStringCS sFullName;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase() {}
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual ~BGSKeywordForm();
    char pad10[0x10];
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();
    char pad08[0x18];
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long lCount = pObject->DecRefCount();
            CheckDelete(pObject, lCount);
        }
    }

    static void CheckDelete(T* apObject, const long& alCount)
    {
        if (alCount == 0)
            delete apObject;
    }

    T* m_pObject;
};

class QueuedPromoteLocationReferencesTask
{
public:
    virtual ~QueuedPromoteLocationReferencesTask();
    long DecRefCount() { return _InterlockedDecrement(&m_uiRefCount); }

    char pad08[0x28];
    volatile long m_uiRefCount;
};

template <class Key>
class BSTSet;

void FUN_1400ab2d0(BSTSet<unsigned int>* apSet);

template <class Key>
class BSTSet
{
public:
    ~BSTSet() { FUN_1400ab2d0(this); }
    char pad00[0x30];
};

class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
{
public:
    virtual ~BGSLocation();

    struct SpecialRefData { char pad[0xc]; };
    struct UniqueNPCData { char pad[0x18]; };
    struct KEYWORD_DATA { char pad[0x10]; };

    struct OverrideData
    {
        BSTArray<unsigned int> AddedDataA;
        char pad18[8];
        BSTSet<unsigned int> RemovedSet;

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }
    };

    BGSLocation* pParentLoc;                        // 50
    void* pUnreportedCrimeFaction;                  // 58
    void* pMusicType;                               // 60
    void* pZone;                                    // 68
    unsigned int hWorldLocMarker;                   // 70
    float fWorldLocRadius;                          // 74
    float fActorFadeMult;                           // 78
    unsigned int hHorseLocMarker;                   // 7c
    BSTArray<SpecialRefData> SpecialRefsA;          // 80
    BSTArray<UniqueNPCData> UniqueNPCsA;            // 98
    OverrideData* pOverrideData;                    // b0
    BSTArray<unsigned int> NewUnloadedRefsA;        // b8
    BSTArray<void*> NewSpecialRefsA;                // d0
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;  // e8
    BSTArray<unsigned int> PromotedRefsArray;       // f0
    volatile int iLoadedCount;                      // 108
    unsigned int uiFileOffset;                      // 10c
    BSTArray<KEYWORD_DATA> KeywordDataA;            // 110
    unsigned int LocLoadedLock[2];                  // 128
    unsigned int uiLastChecked;                     // 130
    bool bCleared;                                  // 134
    bool bEverCleared;                              // 135
    unsigned int kLocker[2];                        // 138
};

// src: PC_PDB_2019 0x14037d8e0
BGSLocation::~BGSLocation()
{
    MemoryContextScope kScope(0x68);
    ClearData();
    SpecialRefsA.Free();
    UniqueNPCsA.Free();
    delete pOverrideData;
}
}   // namespace f4m_14037d8e0
