// src/f4staging/f4blk_1402f0000_d_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1402fd9d0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_1402fd9d0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1402fd9d0

enum IO_TASK_PRIORITY {};
enum ENUM_LOD_MULT {};
enum MEM_CONTEXT {};

extern "C" __declspec(thread) unsigned int DAT_146a8c6d4;
extern unsigned char DAT_1436e25a0;
extern bool DAT_1436e25d0;

class QueuedFile;

class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }

    unsigned __int64 iKey;             // 0x08
    IOTask* pLeft;                     // 0x10
    IOTask* pRight;                    // 0x18
    IOTask** ppRoot;                   // 0x20
    unsigned __int64 uiParentAndBlack; // 0x28
    volatile long iRefCount;           // 0x30
    int eState;                        // 0x34
    bool bPausable;                    // 0x38
};

class QueuedFile : public IOTask
{
public:
    void QueueMe();

    MEM_CONTEXT eContext;              // 0x40
    QueuedFile* spParent;              // 0x48
    void* pChildren;                   // 0x50
    volatile unsigned int uiState;     // 0x58
};

template<class T> struct BSTSmartPointerGamebryoRefCount
{
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) { apObject->DecRefCount(); }
};

template<class T, template<class> class RefManager> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;    // 0x00
};

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent, IO_TASK_PRIORITY aePriority) : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (spCollection)
            spCollection->QueueMe();
    }
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;   // 0x08
    QueuedFile* pParent;                                                // 0x10
    IO_TASK_PRIORITY ePriority;                                         // 0x18
};

namespace BSModelDB
{
    namespace DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;      // 0x00 // src: PDB 1.10.155
            unsigned int uiLoadLevel;        // 0x04
            char bPrepareAfterLoad : 1;      // 0x08
            char bFaceGenModel : 1;
            char bUseErrorMarker : 1;
            char bPerformProcess : 1;
            char bCreateFadeNode : 1;
            char bLoadTextures : 1;
        };
    }

    class QueuedHandles : public QueuedFile
    {
    public:
        unsigned char pad60[0x70];           // 0x60
    };
}

namespace TESModelDB
{
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    };
}

struct ModelEntry
{

    unsigned char pad00[0x0c];
    volatile unsigned int uiCtrl;            // 0x0c // src: PDB 1.10.155
};

bool FUN_141b6e100(ModelEntry* apEntry);
int FUN_141b6e170(ModelEntry* apEntry);
int FUN_1400fead0(void* apObject);
void FUN_140197380();

struct ModelReleaseQueue
{
    struct Bucket
    {
        void* pField00;
        void* pField08;
        void* pField10;
    };

    Bucket buckets[512];                     // 0x0000
    volatile unsigned int uiStep;            // 0x3000
};

struct ModelEntryDB
{
    unsigned char pad000[0x180];
    unsigned char eCache[0x88580];           // 0x180
    ModelReleaseQueue releaseQueue;          // 0x88700
};

extern ModelEntryDB* DAT_1458cd0a0;

void FUN_14000e6f0(ModelReleaseQueue::Bucket* apBucket, ModelEntry* apEntry);

struct ModelHandle
{
    ModelHandle() : pEntry(nullptr) {}

    ModelEntry* pEntry;                      // 0x00
};

namespace
{
    class QueuedBGSStaticCollection : public TESModelDB::TESQueuedHandles
    {
    public:
        ModelHandle hCollectionHandle;       // 0xd0
    };
}

class BGSModelMaterialSwap
{
public:
    unsigned char pad00[0x40];
};

struct ModelID
{
    unsigned __int64 uiDataLow;              // 0x00
    unsigned int uiDataHigh;                 // 0x08
};

struct ModelDataMap
{
    unsigned char pad00[8];
    unsigned char scatterTable[8];           // 0x08
};

class BGSStaticCollection
{
public:
    void QueueFiles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);    // src: PC_PDB_2019 0x1402fd9d0

    unsigned char pad00[0x68];
    BGSModelMaterialSwap modelSwap;          // 0x68
    ModelDataMap* pDataMap;                  // 0xa8
};

void FUN_140160a20(BGSModelMaterialSwap* apModel, QueuedFile* apParent, unsigned int auiLevel);
int FUN_1401374d0(BGSModelMaterialSwap* apModel, ModelHandle* ahCollection, QueuedFile* apParent, BSModelDB::DBTraits::ArgsType* apArgs);
void FUN_1402fdee0(BGSStaticCollection* apCollection, ModelID* apID, bool abCombine);
ModelEntry* FUN_1401936c0(void* apCache, ModelID* apID, void* apNoOpFunctor);
void FUN_1401961c0(TESModelDB::TESQueuedHandles* apCollection, ModelHandle* ahCollection, bool abLoaded, const BSFixedString& arString);

struct QueueFunctor
{
    void* pQueuedCollection;                 // 0x00
    BSModelDB::DBTraits::ArgsType* pArgs;    // 0x08
};

void* FUN_140300e30(void* apTable, QueueFunctor* apFunctor);

// src: PC_PDB_2019 0x1402fd9d0
void BGSStaticCollection::QueueFiles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    if (pDataMap == nullptr)
        return;

    unsigned int uiLoadLevel = DAT_146a8c6d4;
    BSModelDB::DBTraits::ArgsType args;
    args.eLODFadeMult = (ENUM_LOD_MULT)FUN_1400fead0(this);
    args.uiLoadLevel = uiLoadLevel;
    args.bPrepareAfterLoad = 1;
    args.bFaceGenModel = 0;
    args.bUseErrorMarker = 0;
    args.bPerformProcess = 1;
    args.bCreateFadeNode = 1;
    args.bLoadTextures = 1;

    ModelHandle hcollection;

    if (!DAT_1436e25a0 || FUN_1401374d0(&modelSwap, &hcollection, apParent, &args) == 1)
    {
        ModelID id;
        id.uiDataLow = 0;
        id.uiDataHigh = 0;
        FUN_1402fdee0(this, &id, DAT_1436e25d0);
        int action = 8;
        ModelEntry* pCachedEntry = FUN_1401936c0(&DAT_1458cd0a0->eCache, &id, (void*)&FUN_140197380);
        if (pCachedEntry != nullptr)
        {
            if (hcollection.pEntry == pCachedEntry && hcollection.pEntry != nullptr)
            {
                ModelEntry* pEntry = hcollection.pEntry;
                hcollection.pEntry = nullptr;
                if (pEntry != nullptr)
                {
                    ModelEntryDB* pDB = DAT_1458cd0a0;
                    if (FUN_141b6e100(pEntry))
                    {
                        unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
                        uiIndex &= 0x1ff;
                        ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
                        FUN_14000e6f0(buckets + uiIndex, pEntry);
                    }
                }
            }
            action = FUN_141b6e170(pCachedEntry);
        }
        if (pCachedEntry != hcollection.pEntry)
        {
            ModelEntry* pOldEntry = hcollection.pEntry;
            hcollection.pEntry = pCachedEntry;
            if (pOldEntry != nullptr)
            {
                ModelEntryDB* pDB = DAT_1458cd0a0;
                if (FUN_141b6e100(pOldEntry))
                {
                    unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
                    uiIndex &= 0x1ff;
                    ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
                    FUN_14000e6f0(buckets + uiIndex, pOldEntry);
                }
            }
        }
        if (action != 0)
        {
            BSAutoQueuedResourceCollection<QueuedBGSStaticCollection> queuedCollection(apParent, aePriority);
            QueuedBGSStaticCollection* pQueuedCollection = queuedCollection.operator->().pPtr;
            if (hcollection.pEntry != pQueuedCollection->hCollectionHandle.pEntry)
            {
                ModelEntry* pQueuedEntry = pQueuedCollection->hCollectionHandle.pEntry;
                pQueuedCollection->hCollectionHandle.pEntry = hcollection.pEntry;
                hcollection.pEntry = pQueuedEntry;
            }
            QueueFunctor functor;
            functor.pQueuedCollection = &queuedCollection;
            functor.pArgs = &args;
            FUN_140300e30((unsigned char*)pDataMap + 8, &functor);
        }
    }
    else
    {
        FUN_140160a20(&modelSwap, apParent, uiLoadLevel);
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedHandles(apParent, aePriority);
        TESModelDB::TESQueuedHandles* pHandles = queuedHandles.operator->().pPtr;
        bool bLoaded = false;
        if (hcollection.pEntry != nullptr)
        {
            unsigned int state = hcollection.pEntry->uiCtrl & 0x70000000;
            bLoaded = state == 0x10000000 || state == 0x20000000;
        }
        FUN_1401961c0(pHandles, &hcollection, bLoaded, BSFixedString());
    }

    ModelEntry* pEntry = hcollection.pEntry;
    if (pEntry != nullptr)
    {
        ModelEntryDB* pDB = DAT_1458cd0a0;
        if (FUN_141b6e100(pEntry))
        {
            unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
            uiIndex &= 0x1ff;
            ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
            FUN_14000e6f0(buckets + uiIndex, pEntry);
        }
    }
}
}   // namespace f4m_1402fd9d0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
