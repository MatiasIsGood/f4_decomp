// src/f4staging/f4blk_140820000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <cstring>

// @f4 0x1408217b0
namespace f4m_1408217b0 {
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
protected:
    static void UpdateInitState(char*, unsigned*);
};

enum MEM_CONTEXT {};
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

enum IO_TASK_PRIORITY {};
enum BS_TASK_STATE {};
class FixedLengthMemoryManagementPol;
template<class T, int Capacity, class Policy> class BSStringT {
    T buffer[Capacity]; // fixed-capacity string storage
    T* pString;
    unsigned short sLen, sMaxLen;
};
template<int Capacity> class BSStaticStringT :
    public BSStringT<char, Capacity, FixedLengthMemoryManagementPol> {};
class ScrapHeap;
class BSScrapArrayAllocator {
    ScrapHeap* heap;
    void* data;
    unsigned uiCapacity;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template<class T> class NiPointer {
public:
    T* m_pObject;
    void operator=(T* task) {
        T* old = m_pObject;
        if (old != task) {
            if (task)
                _InterlockedIncrement(&task->iRefCount);
            m_pObject = task;
            if (old)
                old->DecRefCount();
        }
    }
};
class IOTask {
public:
    virtual ~IOTask();
    long DecRefCount() {
        long count = _InterlockedDecrement(&iRefCount);
        if (count == 0)
            delete this;
        return count;
    }
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile long iRefCount; // 32-bit interlocked counter
    BS_TASK_STATE eState;
    const bool bPausable;
};
class QueuedChildren;
class QueuedFile : public IOTask {
public:
    void QueueMe();
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned uiState;
};
namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify();
        unsigned uiUnknown08; // meaning unknown
        PostFlushNotify* uiUnknown10; // meaning unknown
    };
};
template<class Traits> class EntryDB;
}
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
    unsigned uiUnknown78; // meaning unknown
    unsigned uiUnknown7C; // meaning unknown
    bool uiUnknown80; // meaning unknown
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
    unsigned uiCapacity;
    union { void* pHeapBuffer; char buffer[Bytes]; }; // inline storage for handle entries
};
namespace BSStringPool { class Entry; }
template<class DB, unsigned Count> class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
    struct HandleEntry {
        void* Handle;
        BSFixedString Name;
        unsigned NextBusy;
    };
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<sizeof(HandleEntry)*Count> > handles;
    unsigned uiUnknownC8; // meaning unknown
};
namespace BShkbHkxDB {
struct DBTraits;
class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> {
    void* pArg;
    void (*pCallback)(void*);
};
}

typedef BSScrapArray<BSStaticStringT<260> > ProjectFiles;
class IAnimationGraphManagerLoadingTask : public BShkbHkxDB::QueuedHandles {
protected:
    IAnimationGraphManagerLoadingTask(const ProjectFiles&, IO_TASK_PRIORITY);
    BSStaticStringT<260> projectFiles[2]; // holds up to two project paths
    unsigned loadingState; // inferred from cancellation and completion tests
};
class SimpleAnimationGraphManagerHolder;
class SimpleAnimationGraphManagerLoadingTask : public IAnimationGraphManagerLoadingTask {
public:
    SimpleAnimationGraphManagerLoadingTask(const ProjectFiles& files, IO_TASK_PRIORITY priority,
                                          SimpleAnimationGraphManagerHolder* holder)
        : IAnimationGraphManagerLoadingTask(files, priority), holder(holder) {}
    virtual ~SimpleAnimationGraphManagerLoadingTask();
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
private:
    SimpleAnimationGraphManagerHolder* holder;
};
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};
class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* pPtr; };
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
    bool CreateBackgroundSimpleManager(const ProjectFiles& arProjectFilenameA, IO_TASK_PRIORITY aePriority);
private:
    void ClearLoadingTask();
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;
};

// src: PC_PDB_2019 0x1408217b0
bool SimpleAnimationGraphManagerHolder::CreateBackgroundSimpleManager(
    const ProjectFiles& arProjectFilenameA, IO_TASK_PRIORITY aePriority)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(115), false, 0, 0);
    if (arProjectFilenameA.size > 0) {
        ClearLoadingTask();
        spLoadingTask = new SimpleAnimationGraphManagerLoadingTask(arProjectFilenameA, aePriority, this);
        if (spLoadingTask.m_pObject) {
            spLoadingTask.m_pObject->QueueMe();
            return spLoadingTask.m_pObject->eState != 0;
        }
    }
    return false;
}
}   // namespace f4m_1408217b0

// @f4 0x1408218e0
namespace f4m_1408218e0 {
extern "C" unsigned DAT_1467347b4;                    // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;      // src: PDB 1.10.155

extern "C" const unsigned char DAT_142c496c8[];       // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];       // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

struct ScrapHeap;                                     // src: PDB 1.10.155
struct BSScrapArrayAllocator                          // src: PDB 1.10.155
{
    ScrapHeap* pScrapHeap;       // +0x00
    void* pBuffer;               // +0x08
    uint32_t uiAllocSize;        // +0x10
};

// BSStaticStringT<char, 260, FixedLengthMemoryManagementPol>.  src: PDB 1.10.155
struct StaticString260
{
    char text[0x104];            // +0x000
    uint32_t length;             // +0x104
    void* dynamicData;           // +0x108
    uint32_t flags;              // +0x110
    uint32_t pad;                // +0x114
};

// BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>.  src: PDB 1.10.155
struct StaticStringArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* allocator)
        : vftable(DAT_142c49db8), pAllocator(allocator) {}
};

// Saves and restores the thread-local allocation tag.  src: PDB 1.10.155
struct TagGuard
{
    int saved;
    TagGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
    ~TagGuard() { DAT_146a8c9c0 = saved; }
};

extern "C" void FUN_141b41ca0(BSFixedString* str);                       // BSFixedString::BSFixedString  // src: PDB 1.10.155
extern "C" void FUN_141b10d00(BSTArrayBase* base);                       // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
extern "C" bool FUN_1408029f0(void* ar3DForInfo, int, BSFixedString* strPath);  // AnimationSystemUtils::RetrieveBehaviorGraphDataFrom3D  // src: PDB 1.10.155
extern "C" const char* FUN_141b41fe0(BSFixedString* str);                // BSFixedString::QString  // src: PDB 1.10.155
extern "C" void FUN_14003b0a0(StaticString260* dest, const char* src, int);  // BSStringT::Set  // src: PDB 1.10.155
extern "C" bool FUN_1408217b0(void* holder, StaticStringArray* paths, int priority);  // CreateBackgroundSimpleManager  // src: PDB 1.10.155
extern "C" void FUN_141b114b0(BSScrapArrayAllocator* allocator);        // BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void FUN_141b10fc0(BSTArrayBase* base);                       // BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void FUN_141b41e60(BSFixedString* str);                       // BSFixedString::~BSFixedString  // src: PDB 1.10.155

// SimpleAnimationGraphManagerHolder::CreateBackgroundSimpleManager  src: PDB 1.10.155
bool FUN_1408218e0(void* holder, void* ar3DForInfo, int priority)
{
    TagGuard guard;
    bool result = false;

    BSFixedString strPath;
    FUN_141b41ca0(&strPath);

    StaticStringArray filePathA;
    filePathA.pScrapHeap = nullptr;
    filePathA.pBuffer = nullptr;
    filePathA.uiAllocSize = 0;
    FUN_141b10d00(static_cast<BSTArrayBase*>(&filePathA));

    if (FUN_1408029f0(ar3DForInfo, 0, &strPath))
    {
        ScrapAllocatorFunctor functor(&filePathA);
        uint32_t index = filePathA.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
            filePathA.uiAllocSize, 0x118u);
        functor.vftable = DAT_142c496c8;

        if (index != 0xFFFFFFFFu)
        {
            StaticString260* slot = reinterpret_cast<StaticString260*>(filePathA.pBuffer) + index;
            if (slot != nullptr)
            {
                const char* pathText = FUN_141b41fe0(&strPath);
                slot->dynamicData = nullptr;
                slot->flags = 0;
                FUN_14003b0a0(slot, pathText, 0);
            }
        }

        result = FUN_1408217b0(holder, &filePathA, priority);
    }

    if (filePathA.pBuffer != nullptr)
    {
        uint32_t count = filePathA.size;
        if (count != 0)
        {
            __int64 remaining = count;
            StaticString260* element = reinterpret_cast<StaticString260*>(filePathA.pBuffer);
            do
            {
                if (element->dynamicData != nullptr)
                    element->dynamicData = nullptr;
                ++element;
            } while (--remaining != 0);
        }
        FUN_141b114b0(&filePathA);
        filePathA.size = 0;
    }

    FUN_141b10fc0(static_cast<BSTArrayBase*>(&filePathA));
    FUN_141b41e60(&strPath);
    return result;
}
}   // namespace f4m_1408218e0
