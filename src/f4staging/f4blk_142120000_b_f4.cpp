// src/f4staging/f4blk_142120000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14212bbe0
namespace f4m_14212bbe0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, LoaderImpl::BindMovieAndWait
// src: PC_PDB_2019 0x14212bbe0

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
};

typedef unsigned long long UPInt;
typedef long long SPInt;
typedef unsigned long UInt32;

class StringBuffer
{
    char*       pData;
    UPInt       Size;
    UPInt       BufferSize;
    UPInt       GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap* pHeap;
public:
    StringBuffer(MemoryHeap* pheap = DAT_146577eb0);
    ~StringBuffer();
    const char* ToCStr() const { return pData ? pData : ""; }
    void        operator += (const char* psrc)       { AppendString(psrc); }
    void        operator += (char ch)                { AppendChar(ch); }
    void        AppendChar(UInt32 ch);
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
};

template<class C> class Ptr
{
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C* operator -> () const { return pObject; }
};

namespace GFx {

template<class C>
class LogBase
{
public:
    void LogError(const char* fmt, ...) const;
};

class LogStateHead { char pad[0x18]; };
class LogState : public LogStateHead, public LogBase<LogState>
{
};

class LoaderTask
{
public:
    virtual ~LoaderTask();
    virtual void Execute();
};

class MovieBindProcess : public LoaderTask
{
public:
    char pad[0x60 - 0x8];
};

class LoadStates
{
public:
    bool SubmitBackgroundTask(LoaderTask* ptask);
    LogState* GetLogState() const { return pLog.GetPtr(); }

    char pad0[0x18];
    Ptr<LogState> pLog;
};

class Resource
{
public:
    virtual ~Resource();
    virtual void r1(); virtual void r2(); virtual void r3(); virtual void r4(); virtual void r5();
    virtual void r6(); virtual void r7(); virtual void r8(); virtual void r9(); virtual void r10(); virtual void r11();
    virtual const char* GetFileURL() const;
    void Release();
};

class MovieDefImpl : public Resource
{
public:
    enum BindStateType { BSF_Frame1Loaded = 0x100, BSF_LastFrameLoaded = 0x200 };
    class BindTaskData
    {
    public:
        bool WaitForBindStateFlags(unsigned flags);
    };
    bool WaitForBindStateFlags(unsigned flags) { return pBindData->WaitForBindStateFlags(flags); }

    char pad[0x38 - 8];
    Ptr<BindTaskData> pBindData;
};

class LoaderImpl
{
public:
    struct LoadStackItem
    {
        MovieDefImpl*  pDefImpl;
        LoadStackItem* pNext;
    };
    enum { LoadWaitCompletion = 1, LoadWaitFrame1 = 2 };

    static MovieDefImpl* BindMovieAndWait(MovieDefImpl* pm, MovieBindProcess* pbp,
                                          LoadStates* pls, unsigned loadConstants, LoadStackItem* ploadStack);
};

MovieDefImpl* LoaderImpl::BindMovieAndWait(MovieDefImpl* pm, MovieBindProcess* pbp,
                                           LoadStates* pls, unsigned loadConstants, LoadStackItem* ploadStack)
{
    if (pbp)
    {
        if (loadConstants & LoadWaitCompletion || !pls->SubmitBackgroundTask(pbp))
            pbp->Execute();
    }

    bool waitSuceeded = true;
    bool needWait = true;

    LoadStackItem* pstack = ploadStack;
    while(pstack)
    {
        if (pstack->pDefImpl == pm)
        {
            if(pstack->pNext)
            {
                waitSuceeded = false;
                if (pls->GetLogState())
                {
                    StringBuffer buffer;

                    while(ploadStack)
                    {
                        buffer += ploadStack->pDefImpl->GetFileURL();
                        buffer += '\n';
                        ploadStack = ploadStack->pNext;
                    }

                    buffer += pm->GetFileURL();
                    pls->GetLogState()->LogError("Recursive import detected. Import stack:\n%s", buffer.ToCStr());
                }
            }
            needWait = false;
            break;
        }
        pstack = pstack->pNext;
    }
    if (needWait && (loadConstants & LoadWaitCompletion))
    {
        waitSuceeded = pm->WaitForBindStateFlags(MovieDefImpl::BSF_LastFrameLoaded);
    }
    else if (needWait && (loadConstants & LoadWaitFrame1))
    {
        waitSuceeded = pm->WaitForBindStateFlags(MovieDefImpl::BSF_Frame1Loaded);
    }
    if (!waitSuceeded)
    {
        pm->Release();
        pm = 0;
    }
    return pm;
}

} }
}   // namespace f4m_14212bbe0

// @f4 0x14212bd50
namespace f4m_14212bd50 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
        Lock* pLock;
    };
    struct { uint64_t a, b, c, d, e; } cs;
};
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void FUN_14210ec90();   // RefCountVImpl::Release
    int RefCount;
};
namespace GFx {
class Task;
class State : public RefCountVImpl {
public:
    enum StateType { State_TaskManager = 0x18 };
};
class TaskManager : public State {
public:
    virtual void v1();
    virtual void AbandonTask(Task* ptask);   // 10
};
class StateBag {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual State* GetStateAddRef(State::StateType state) const;   // 18
};
class StateBagImpl : public RefCountVImpl, public StateBag {};
template <class C>
class Ptr {
public:
    Ptr(C& obj) : pObject(&obj) {}
    ~Ptr() { if (pObject) pObject->FUN_14210ec90(); }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
template <class C>
class PtrS {
public:
    C* operator->() const { return pObject; }
    C* pObject;
};
template <class T>
struct ListNode {
    T* pPrev;   // 00
    T* pNext;   // 08
};
struct LoadProcessNode : public ListNode<LoadProcessNode> {
    Task* pTask;              // 10
};
template <class T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return reinterpret_cast<const ListNode<T>*>(p) == &Root; }
    static void Remove(T* p) {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }
    ListNode<T> Root;
};
class LoaderImpl {
public:
    void CancelLoading();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PtrS<StateBagImpl> pStateBag;                 // 20
    void* pWeakResourceLib;                       // 28
    List<LoadProcessNode> LoadProcesses;          // 30
    Lock LoadProcessesLock;                       // 40
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14212bd50
void LoaderImpl::CancelLoading() {
    Ptr<TaskManager> ptm = *static_cast<TaskManager*>(pStateBag->GetStateAddRef(State::State_TaskManager));
    if (ptm.GetPtr()) {
        Lock::Locker guard(&LoadProcessesLock);
        LoadProcessNode* pnode = LoadProcesses.GetFirst();
        while (!LoadProcesses.IsNull(pnode)) {
            LoadProcesses.Remove(pnode);
            ptm->AbandonTask(pnode->pTask);
            DAT_146577eb0->Free(pnode);
            pnode = LoadProcesses.GetFirst();
        }
    }
}
}   // namespace f4m_14212bd50

// @f4 0x14212bf20
namespace f4m_14212bf20 {
// The engine's critical section, as declared by the platform's own headers.
struct RTL_CRITICAL_SECTION
{
    uint64_t opaque[5];
};

extern "C" __declspec(dllimport) void EnterCriticalSection(RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(RTL_CRITICAL_SECTION* section);

namespace Scaleform
{
namespace GFx
{
class StateBagImpl
{
public:
    // Hash set of state objects, keyed by state type. src: PDB 1.10.155
    class StateSet
    {
    public:
        void** pTable;
    };

    // src: PDB 1.10.155
    class Lock
    {
    public:
        // Locks the section until the guard goes out of scope.
        class Locker
        {
        public:
            explicit Locker(Lock* plock) : pLock(plock) { EnterCriticalSection(&pLock->cs); }
            ~Locker() { LeaveCriticalSection(&pLock->cs); }

        private:
            Lock* pLock;
        };

        RTL_CRITICAL_SECTION cs;
    };

    void CopyStatesFrom(StateBagImpl* pother);

    char RefCountAndDelegate[0x28]; // RefCountBase, StateBag, LogBase and pDelegate
    StateSet States;                // 0x28
    Lock StateLock;                 // 0x30
};

// Copies psrc's entries into pdest, replacing what pdest holds. pcurrent is the
// set pdest was reached through. src: PDB 1.10.155
void FUN_14212ba30(StateBagImpl::StateSet* pdest, StateBagImpl::StateSet* pcurrent,
                   const StateBagImpl::StateSet* psrc);
}
}

// Replaces this bag's states with a copy of pother's, holding both bags' locks
// while the sets are copied.
void Scaleform::GFx::StateBagImpl::CopyStatesFrom(StateBagImpl* pother)
{
    Lock::Locker thisLock(&StateLock);
    Lock::Locker otherLock(&pother->StateLock);

    FUN_14212ba30(&States, &States, &pother->States);
}
}   // namespace f4m_14212bf20

// @f4 0x14212bf90
namespace f4m_14212bf90 {
// src: PC_PDB_2019 0x14212bf90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(size_t size) { return DAT_146577eb0->Alloc(size, 0); }
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (members, HeapType, constructors, GetData)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        union
        {
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (class, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    // src: PDB 1.10.155 (base, operator new in the global heap)
    template <class T, int Id>
    class RefCountBase : public RefCountImpl
    {
    public:
        static void* operator new(size_t size) { return Memory::Alloc(size); }
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        // takes over the reference of a new object
        Ptr(T& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class StateBag;
        class MovieDefBindStates;
        class ResourceWeakLib;

        // src: PDB 1.10.155 (LoadOnThread value)
        class Loader
        {
        public:
            enum LoadConstants
            {
                LoadOnThread = 0x40
            };
        };

        // src: PDB 1.10.155 (FileUse value, LocationInfo)
        class URLBuilder
        {
        public:
            enum FileUse
            {
                File_Regular = 0
            };

            struct LocationInfo
            {
                LocationInfo(FileUse use, const String& fileName = "", const String& parentPath = "")
                    : Use(use), FileName(fileName), ParentPath(parentPath)
                {
                }

                FileUse Use;
                String FileName;
                String ParentPath;
            };
        };

        class LoaderImpl;

        // src: PDB 1.10.155 (base, constructor, members, GetLib)
        class LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            LoadStates(LoaderImpl* pimpl, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }

            uint8_t unknown010[0x48];
            Ptr<ResourceWeakLib> pWeakResourceLib;
            uint8_t unknown060[0x10];
            bool ThreadedLoading;
            uint8_t unknown071[0x1f];
        };

        // src: PDB 1.10.155 (class)
        class MovieDef
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieDefImpl : public MovieDef
        {
        };

        // src: PDB 1.10.155 (CreateMovie, CreateMovie_LoadState, LoadStackItem)
        class LoaderImpl
        {
        public:
            struct LoadStackItem;

            MovieDef* CreateMovie(const char* pfilename, unsigned int loadConstants, unsigned __int64 memoryArena);
            static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int,
                                                       LoadStackItem*, unsigned __int64);
        };

        MovieDef* LoaderImpl::CreateMovie(const char* pfilename, unsigned int loadConstants, unsigned __int64 memoryArena)
        {
            // the loading states are captured once for this load
            Ptr<LoadStates> states = *new LoadStates(this);

            // a load started from another thread is always a threaded load
            if (loadConstants & Loader::LoadOnThread)
            {
                states->ThreadedLoading = true;
            }

            // without a resource library nothing can be loaded
            if (!states->GetLib())
            {
                return 0;
            }

            URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename);
            return CreateMovie_LoadState(states.GetPtr(), loc, loadConstants, 0, memoryArena);
        }
    }
}
}   // namespace f4m_14212bf90
