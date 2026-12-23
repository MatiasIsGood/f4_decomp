// src/f4staging/f4blk_1400f0000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x1400fd390
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1400fd390 {
#define BSTARRAY_SPECIAL_MEMBERS

enum IO_TASK_PRIORITY {};
enum MEM_CONTEXT {};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // the thread's memory context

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

class QueuedChildren;

class IOTask
{
public:
    virtual ~IOTask();

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long iCount = _InterlockedDecrement(&iRefCount);
        if (iCount == 0)
            delete this;
    }

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    long iRefCount;
    unsigned int eState;
    bool bPausable;
};

class QueuedFile : public IOTask
{
public:
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);
    void QueueMe();

    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

namespace BSResource
{
    enum ErrorCode {};

    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
            unsigned int uiUnknown08;      // meaning unknown
            PostFlushNotify* pUnknown10;   // meaning unknown
        };
    };

    template <class Traits>
    class EntryDB;
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable);

    unsigned int uiUnknown78;   // meaning unknown
    unsigned int uiUnknown7C;   // meaning unknown
    bool bUnknown80;            // meaning unknown
};

template <class DB, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:

        struct SmallAlloc : public BSTSmallArrayHeapAllocator<48>
    {
        SmallAlloc() { *reinterpret_cast<unsigned int*>(ExtendedBuffer) = 0x80000000; }
    };
    struct SmallArray : public SmallAlloc, public BSTArrayBase {};
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
        : BSQueuedResourceCollectionBase(aePriority, apParent, abPausable)
    {
    }
    virtual ~BSQueuedResourceCollection();
    SmallArray kArray;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : lodMult(0), loadGroup(0)
            {
                useLOD = true;
                loadCollision = false;
                loadAnimation = true;
                allowInstancing = true;
                useMaterialSwaps = false;
                keepModelHandle = true;
            }

            unsigned int lodMult;
            unsigned int loadGroup;
            unsigned char useLOD : 1;
            unsigned char loadCollision : 1;
            unsigned char loadAnimation : 1;
            unsigned char allowInstancing : 1;
            unsigned char useMaterialSwaps : 1;
            unsigned char keepModelHandle : 1;
        };
    };

    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>
    {
    public:
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
            : BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>(aePriority, apParent, abPausable)
        {
        }
        BSResource::ErrorCode AddRequest(const char* apName, const DBTraits::ArgsType& arArgs);
    };
}

namespace TESModelDB
{
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abPausable)
            : BSModelDB::QueuedHandles(aePriority, apParent, abPausable), iUnknownC8(~0u)
        {
        }
        virtual ~TESQueuedHandles();

        unsigned int iUnknownC8;   // meaning unknown
    };
}

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : ePriority(aePriority), pParent(apParent), bPausable(true)
    {
    }
    T* operator->()
    {
        if (!spHandles)
            spHandles = new T(ePriority, pParent, bPausable);
        return spHandles;
    }
    ~BSAutoQueuedResourceCollection()
    {
        if (spHandles)
            spHandles->QueueMe();
    }
    IO_TASK_PRIORITY ePriority;
    NiPointer<T> spHandles;
    QueuedFile* pParent;
    bool bPausable;
};

class NiTexture : public NiRefObject
{
public:
    virtual ~NiTexture();
};

namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiTexture>& arspTexture, bool abUnknown1, bool abUnknown2,
                                 unsigned int auiUnknown, bool abUnknown3, bool abUnknown4, bool abUnknown5);
}

int FormatTextBuffer(char* apBuffer, uint64_t auiSize, const char* apFormat, ...);

extern const char* DAT_143727ae8;   // a default model path
extern const char* DAT_14372b550;   // a default model path
extern const char* DAT_143727b30;   // the blood decal texture path
extern const char* DAT_1458d09d0[2];   // pnamesA: the default model paths, filled on first use
extern unsigned int DAT_1458d09e0;     // pnamesA's first-use guard

class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESObjectCELL;
class TESRegion;
class Sky;
class TESWorldSpace;

class TES
{
public:
    void PreloadDefaultModels();

    void* pSinkVtables[2];   // the two event sink bases
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    void* listActiveImageSpaceModifiers[2];   // BSSimpleList<NiPointer<ImageSpaceModifierInstance> >
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    void* DeadCount[3];   // BSTArray<BSTTuple<TESActorBase*, unsigned short>, BSTArrayHeapAllocator>
    NiPointer<QueuedFile> spPreloadedAddonNodes;
    NiPointer<NiTexture> BloodDecalPreload1;
    NiPointer<QueuedFile> spPreloadedForms;
    NiPointer<QueuedFile> spPreloadedDefaultModels;
};

// src: PC_PDB_2019 0x1400fd390
static_assert(sizeof(QueuedFile)==0x60 && sizeof(TESModelDB::TESQueuedHandles)==0xd0,"allocation sizes");
static_assert(offsetof(TES, spPreloadedDefaultModels) == 0x110, "spPreloadedDefaultModels");
static_assert(offsetof(TES, BloodDecalPreload1) == 0x100, "BloodDecalPreload1");
static_assert(offsetof(IOTask, iRefCount) == 0x30, "iRefCount");



static_assert(offsetof(TESModelDB::TESQueuedHandles, iUnknownC8) == 0xc8, "iUnknownC8");
void TES::PreloadDefaultModels()
{
    if (!spPreloadedDefaultModels)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(92), false, 0, 0);
        if (!(DAT_1458d09e0 & 1))
        {
            DAT_1458d09e0 |= 1;
            DAT_1458d09d0[0] = DAT_143727ae8;
            DAT_1458d09d0[1] = DAT_14372b550;
        }
        spPreloadedDefaultModels = new QueuedFile(static_cast<IO_TASK_PRIORITY>(5), 0, true);
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queued(static_cast<IO_TASK_PRIORITY>(5),
                                                                            spPreloadedDefaultModels);
        for (unsigned int i = 0; i < 2; ++i)
        {
            BSModelDB::DBTraits::ArgsType args;
            queued->AddRequest(DAT_1458d09d0[i], args);
        }

        if (*DAT_143727b30)
        {
            char texname[260];
            FormatTextBuffer(texname, 260, "%s\\%s\\%s", "Data", "Textures", DAT_143727b30);
            BloodDecalPreload1 = 0;
            NiPointer<NiTexture> spTexture;
            if (!BSTextureDB::Demand(texname, spTexture, true, false, 0, false, false, true))
                BloodDecalPreload1 = static_cast<NiTexture*>(spTexture);
        }
    }
}
}   // namespace f4m_1400fd390
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
