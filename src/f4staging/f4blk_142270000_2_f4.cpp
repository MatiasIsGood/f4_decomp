// src/f4staging/f4blk_142270000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x142272200
namespace f4m_142272200 {
// GFx::LoadQueueEntryMT_LoadBinary vftable
extern const void* const DAT_142edfa68[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, UPInt align);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }

        void* pData;
    };

    namespace GFx
    {
        class Task : public RefCountVImpl
        {
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_TaskManager = 0x18
            };
        };

        class TaskManager : public State
        {
        public:
            virtual bool AddTask(Task* ptask);
        };

        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<TaskManager> GetTaskManager() const { return *(TaskManager*)GetStateAddRef(State::State_TaskManager); }
        };

        class LoaderImpl;
        class MovieDefBindStates;

        class LoadStates : public RefCountVImpl
        {
        public:
            LoadStates(LoaderImpl* ploader, StateBag* pstates, MovieDefBindStates* pbindStates = 0);

            void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
            void operator delete(void* p);

            char pad10[0x90 - 0x10];
        };

        class LoadBinaryTask : public Task
        {
        public:
            LoadBinaryTask(LoadStates* pls, const String& level0Path, const String& url);

            void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
            void operator delete(void* p);

            char pad10[0x58 - 0x10];
        };

        class MovieDefImpl
        {
        public:
            void* unk00[5];
            LoaderImpl* pLoaderImpl;
        };

        class MovieImpl;
    }
}

// Scaleform::GFx::MovieImpl::GetMainMoviePath (shares its body with Submit)
bool FUN_142101230(const Scaleform::GFx::MovieImpl* self, Scaleform::String& path);

namespace Scaleform
{
    namespace GFx
    {
        class Movie
        {
        public:
            virtual void vf00();

            void* unk08;
        };

        class MovieImpl : public Movie, public StateBag
        {
        public:
            void GetMainMoviePath(String& path) const { FUN_142101230(this, path); }
            LoaderImpl* GetLoaderImpl() const { return pMainMovieDef->pLoaderImpl; }

            void* unk18[6];
            Ptr<MovieDefImpl> pMainMovieDef;
        };

        class LoadQueueEntry
        {
        public:
            virtual ~LoadQueueEntry();

            LoadQueueEntry* pNext;
            int Type;
            int Method;
            String URL;
        };

        // stand-in without virtuals: the derived ctor stores its own vftable by hand
        class LoadQueueEntryMT
        {
        public:
            LoadQueueEntryMT(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot)
                : pNext(0), pPrev(0), pMovieImpl(pmovieRoot), pQueueEntry(pqueueEntry)
            {
            }

            const void* const* vfptr;
            LoadQueueEntryMT* pNext;
            LoadQueueEntryMT* pPrev;
            MovieImpl* pMovieImpl;
            LoadQueueEntry* pQueueEntry;
        };

        class LoadQueueEntryMT_LoadBinary : public LoadQueueEntryMT
        {
        public:
            LoadQueueEntryMT_LoadBinary(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot);

            Ptr<LoadBinaryTask> pTask;
            Ptr<LoadStates> pLoadStates;
        };

        // src: PC_PDB_2019 0x142272200
        LoadQueueEntryMT_LoadBinary::LoadQueueEntryMT_LoadBinary(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot)
            : LoadQueueEntryMT(pqueueEntry, pmovieRoot), pTask((vfptr = DAT_142edfa68, (LoadBinaryTask*)0)), pLoadStates((LoadStates*)0)
        {
            pLoadStates = *new LoadStates(pMovieImpl->GetLoaderImpl(), pMovieImpl->GetStateBagImpl());
            String level0Path;
            pMovieImpl->GetMainMoviePath(level0Path);
            pTask = *new LoadBinaryTask(pLoadStates, level0Path, pqueueEntry->URL);
            pMovieImpl->GetTaskManager()->AddTask(pTask);
        }
    }
}
}   // namespace f4m_142272200

// @f4 0x142272360
namespace f4m_142272360 {
// GFx::LoadQueueEntryMT_LoadVars vftable
extern const void* const DAT_142edfa38[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, UPInt align);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
                    DAT_146577eb0->Free(this);
            }
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }

        void* pData;
    };

    namespace GFx
    {
        class Task : public RefCountVImpl
        {
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_TaskManager = 0x18
            };
        };

        class TaskManager : public State
        {
        public:
            virtual bool AddTask(Task* ptask);
        };

        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<TaskManager> GetTaskManager() const { return *(TaskManager*)GetStateAddRef(State::State_TaskManager); }
        };

        class LoaderImpl;
        class MovieDefBindStates;

        class LoadStates : public RefCountVImpl
        {
        public:
            LoadStates(LoaderImpl* ploader, StateBag* pstates, MovieDefBindStates* pbindStates = 0);

            void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
            void operator delete(void* p);

            char pad10[0x90 - 0x10];
        };

        class LoadVarsTask : public Task
        {
        public:
            LoadVarsTask(LoadStates* pls, const String& level0Path, const String& url);

            void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
            void operator delete(void* p);

            char pad10[0x48 - 0x10];
        };

        class MovieDefImpl
        {
        public:
            void* unk00[5];
            LoaderImpl* pLoaderImpl;
        };

        class MovieImpl;
    }
}

// Scaleform::GFx::MovieImpl::GetMainMoviePath (shares its body with Submit)
bool FUN_142101230(const Scaleform::GFx::MovieImpl* self, Scaleform::String& path);

namespace Scaleform
{
    namespace GFx
    {
        class Movie
        {
        public:
            virtual void vf00();

            void* unk08;
        };

        class MovieImpl : public Movie, public StateBag
        {
        public:
            void GetMainMoviePath(String& path) const { FUN_142101230(this, path); }
            LoaderImpl* GetLoaderImpl() const { return pMainMovieDef->pLoaderImpl; }

            void* unk18[6];
            Ptr<MovieDefImpl> pMainMovieDef;
        };

        class LoadQueueEntry
        {
        public:
            virtual ~LoadQueueEntry();

            LoadQueueEntry* pNext;
            int Type;
            int Method;
            String URL;
        };

        // stand-in without virtuals: the derived ctor stores its own vftable by hand
        class LoadQueueEntryMT
        {
        public:
            LoadQueueEntryMT(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot)
                : pNext(0), pPrev(0), pMovieImpl(pmovieRoot), pQueueEntry(pqueueEntry)
            {
            }

            const void* const* vfptr;
            LoadQueueEntryMT* pNext;
            LoadQueueEntryMT* pPrev;
            MovieImpl* pMovieImpl;
            LoadQueueEntry* pQueueEntry;
        };

        class LoadQueueEntryMT_LoadVars : public LoadQueueEntryMT
        {
        public:
            LoadQueueEntryMT_LoadVars(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot);

            Ptr<LoadVarsTask> pTask;
            Ptr<LoadStates> pLoadStates;
        };

        // src: PC_PDB_2019 0x142272360
        LoadQueueEntryMT_LoadVars::LoadQueueEntryMT_LoadVars(LoadQueueEntry* pqueueEntry, MovieImpl* pmovieRoot)
            : LoadQueueEntryMT(pqueueEntry, pmovieRoot), pTask((vfptr = DAT_142edfa38, (LoadVarsTask*)0)), pLoadStates((LoadStates*)0)
        {
            pLoadStates = *new LoadStates(pMovieImpl->GetLoaderImpl(), pMovieImpl->GetStateBagImpl());
            String level0Path;
            pMovieImpl->GetMainMoviePath(level0Path);
            pTask = *new LoadVarsTask(pLoadStates, level0Path, pqueueEntry->URL);
            pMovieImpl->GetTaskManager()->AddTask(pTask);
        }
    }
}
}   // namespace f4m_142272360

// @f4 0x1422724c0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422724c0 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::GFx::Task vftable
extern const void* const DAT_142eb9f00[];
// Scaleform::GFx::LoadVarsTask vftable
extern const void* const DAT_142edfa20[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    class String
    {
    public:
        String();
        String(const String& src);

        void* pData;
    };

    namespace GFx
    {
        class LoadStates : public RefCountVImpl
        {
        };

        // The game's Task vftable (DAT_142eb9f00) has no symbol-map name, so its ctor stores it by hand.
        class SF_NOVTABLE Task : public RefCountBase<Task, 2>
        {
        public:
            enum TaskId
            {
                Id_LoadVars = 0x20001
            };

            Task(TaskId id) : ThisTaskId(id)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142eb9f00;
                CurrentState = State_Idle;
            }

            enum TaskState
            {
                State_Idle
            };

            TaskId ThisTaskId;
            volatile TaskState CurrentState;
        };

        // The game's LoadVarsTask vftable (DAT_142edfa20) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE LoadVarsTask : public Task
        {
        public:
            LoadVarsTask(LoadStates* pls, const String& level0Path, const String& url);

            Ptr<LoadStates> pLoadStates;
            String Level0Path;
            String Url;
            String Data;
            int FileLen;
            volatile unsigned int Done;
            bool Succeeded;
        };

        // src: PC_PDB_2019 0x1422724c0
        LoadVarsTask::LoadVarsTask(LoadStates* pls, const String& level0Path, const String& url)
            : Task(Id_LoadVars), pLoadStates((*reinterpret_cast<const void* const**>(this) = DAT_142edfa20, pls)), Level0Path(level0Path), Url(url), FileLen(0), Done(0), Succeeded(false)
        {
            
        }
    }
}
}   // namespace f4m_1422724c0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142272570
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142272570 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::Task vftable (no symbol-map name)
extern const void* const DAT_142eb9f00[];
// GFx::MoviePreloadTask vftable (no symbol-map name)
extern const void* const DAT_142edfa08[];
// ".swf" (no symbol-map name)
extern const char DAT_142d271d0[5];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountVImpl
    {
    public:
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        operator C*() const { return pObject; }

        C* pObject;
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt GetSize() const { return Size & ~((UPInt)1 << 63); }

            UPInt Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        String(const String& src);
        ~String()
        {
            DataDesc* pdata = GetData();
            const long old = _InterlockedExchangeAdd(&pdata->RefCount, -1);
            if (old - 1 == 0)
                DAT_146577eb0->Free(pdata);
        }

        void operator=(const String& src);
        void operator+=(const char* str) { AppendString(str); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<UPInt>(pData) & ~UPInt(3)); }
        UPInt GetSize() const { return GetData()->GetSize(); }
        const char* ToCStr() const { return GetData()->Data; }

        void Clear();
        void AppendString(const char* putf8str, SPInt utf8StrSz = -1);
        static int CompareNoCase(const char* a, const char* b);

        DataDesc* pData;
    };

    namespace GFx
    {
        class LoaderImpl;
        class MovieDefBindStates;

        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
        };

        class LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            LoadStates(LoaderImpl* ploader, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            char Pad[0x80];
        };

        class MovieDefImpl
        {
        public:
            struct BindTaskData
            {
                char Pad[0x28];
                unsigned LoadFlags;
            };

            unsigned GetLoadFlags() const { return pBindData->LoadFlags; }

            char Pad[0x28];
            Ptr<LoaderImpl> pLoaderImpl;
            void* pBindStates;
            BindTaskData* pBindData;
        };

        class MovieImpl
        {
        public:
            bool GetMainMoviePath(String* ppath) const;

            void* vfptr;
            volatile int RefCount;
            StateBag mStateBag;
            char Pad18[0x30];
            MovieDefImpl* pMainMovieDef;
        };

        class Loader
        {
        public:
            enum LoadConstants
            {
                LoadWaitCompletion = 0x00010000,
                LoadQuietOpen = 0x00200000
            };
        };

        class SF_NOVTABLE Task : public RefCountBase<Task, 2>
        {
        public:
            enum TaskId
            {
                Id_MovieDataLoad = 0x20001
            };
            enum TaskState
            {
                State_Idle
            };

            Task(TaskId id) : ThreadingType(id) { *reinterpret_cast<const void* const**>(this) = DAT_142eb9f00; CurrentState = State_Idle; }

            TaskId ThreadingType;
            volatile TaskState CurrentState;
        };

        class SF_NOVTABLE MoviePreloadTask : public Task
        {
        public:
            MoviePreloadTask(MovieImpl* pmovieRoot, const String& url, bool stripped, bool quietOpen);

            Ptr<LoadStates> pLoadStates;
            unsigned LoadFlags;
            String Level0Path;
            String Url;
            String UrlStrGfx;
            Ptr<MovieDefImpl> pDefImpl;
            volatile unsigned Done;
        };

        // src: PC_PDB_2019 0x142272570
        MoviePreloadTask::MoviePreloadTask(MovieImpl* pmovieRoot, const String& url, bool stripped, bool quietOpen)
            : Task(Id_MovieDataLoad), pLoadStates((*reinterpret_cast<const void* const**>(this) = DAT_142edfa08, (LoadStates*)0)), Url(url), Done(0)
        {
            pLoadStates = *new LoadStates(pmovieRoot->pMainMovieDef->pLoaderImpl, pmovieRoot->mStateBag.GetStateBagImpl());
            LoadFlags = (pmovieRoot->pMainMovieDef->GetLoadFlags() & ~3u) | Loader::LoadWaitCompletion;
            if (quietOpen)
                LoadFlags |= Loader::LoadQuietOpen;

            pmovieRoot->GetMainMoviePath(&Level0Path);

            if (stripped)
            {
                String urlStrGfx;
                if (Url.GetSize() > 4 && String::CompareNoCase(Url.ToCStr() + (Url.GetSize() - 4), DAT_142d271d0) == 0)
                {
                    urlStrGfx.Clear();
                    urlStrGfx.AppendString(Url.ToCStr(), Url.GetSize() - 4);
                    urlStrGfx += ".gfx";
                }
                UrlStrGfx = urlStrGfx;
            }
        }
    }
}
}   // namespace f4m_142272570
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142272780
namespace f4m_142272780 {
namespace Scaleform {

// The allocator interface; only the slot this function calls is known by name.
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void Free(void* block);
};

}   // namespace Scaleform

// The global Scaleform heap (Scaleform::Memory::pGlobalHeap in the SDK).
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The virtual table of Scaleform::GFx::Task: its first slot is Task's deleting destructor. The shared symbol map
// has no name for it yet.
extern const void* const DAT_142eb9f00[];

namespace Scaleform {

enum StatBasicValues
{
    Stat_Mem = 1,
    Stat_Default_Mem = 2
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile long RefCount;     // 0x08
};

class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() {}
};

template<class C, int StatType>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
{
public:
    RefCountBase() {}
};

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile typename Ops::T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

template<class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* pObject;     // 0x00
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;                // 0x00
        volatile int RefCount;      // 0x08

        // Drops one reference and frees the block through the global heap when it was the last.
        void Release()
        {
            if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                DAT_146577eb0->Free(this);
        }
    };

    // The two low bits of the pointer carry the heap type.
    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
    }

    ~String()
    {
        GetData()->Release();
    }

    size_t HeapTypeBits;    // 0x00
};

// A block owned through the global heap: the destructor frees it, there is no header to release.
class Buffer
{
public:
    ~Buffer()
    {
        if (pBuffer)
            DAT_146577eb0->Free(pBuffer);
    }
    void* pBuffer;    // 0x00
};

namespace GFx {

class LoadStates : public RefCountBase<LoadStates, Stat_Default_Mem>
{
};

class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    // Q14: the SDK's destructor is empty and the compiler stores Task's virtual table here by itself. That table
    // has no name in the shared symbol map, so the store is written out against its address.
    virtual ~Task() { *reinterpret_cast<const void**>(this) = DAT_142eb9f00; }

    unsigned int ThisTaskId;                // 0x10
    unsigned int CurrentState;              // 0x14 (volatile in the SDK header)
};

// The game's destructor is the compiler-generated one, which stores no virtual table of its own. It is declared
// here so that this file can define it, and the class is novtable so that the declaration adds no store.
class __declspec(novtable) LoadBinaryTask : public Task
{
public:
    virtual ~LoadBinaryTask();
    Ptr<LoadStates> pLoadStates;    // 0x18
    String Level0Path;              // 0x20
    String Url;                     // 0x28
    Buffer Data;                    // 0x30
};
// Releases Data, Url, Level0Path and pLoadStates in that order, then runs Task's destructor.
// src: PC_PDB_2019 0x142272780
LoadBinaryTask::~LoadBinaryTask()
{
}
}}  // namespace Scaleform::GFx
}   // namespace f4m_142272780

// @f4 0x1422728f0
namespace f4m_1422728f0 {
namespace Scaleform {

// The allocator interface; only the slot this function calls is known by name.
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void unkSlot01();
    virtual void unkSlot02();
    virtual void unkSlot03();
    virtual void unkSlot04();
    virtual void unkSlot05();
    virtual void unkSlot06();
    virtual void unkSlot07();
    virtual void unkSlot08();
    virtual void unkSlot09();
    virtual void unkSlot10();
    virtual void unkSlot11();
    virtual void Free(void* block);
};

}   // namespace Scaleform

// The global Scaleform heap (Scaleform::Memory::pGlobalHeap in the SDK).
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The virtual table of Scaleform::GFx::Task: its first slot is Task's deleting destructor. The shared symbol map
// has no name for it yet.
extern const void* const DAT_142eb9f00[];

namespace Scaleform {

enum StatBasicValues
{
    Stat_Mem = 1,
    Stat_Default_Mem = 2
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile long RefCount;     // 0x08
};

class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() {}
};

template<class C, int StatType>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
{
public:
    RefCountBase() {}
};

// Raw 4-byte atomic operations.
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;

    static T ExchangeAdd_NoSync(volatile T* p, T val)
    {
        return _InterlockedExchangeAdd(p, val);
    }
};

template<int Size> struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_4ByteImpl
{
};

// Typed atomic operations: the value goes to the raw type and back through a union, as in the SDK.
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef volatile typename Ops::T* PT;

    union C2T_union
    {
        C c;
        T t;
    };

public:
    static C ExchangeAdd_NoSync(volatile C* p, C val)
    {
        C2T_union u;
        u.c = val;
        u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t);
        return u.c;
    }
};

template<class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* pObject;     // 0x00
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;                // 0x00
        volatile int RefCount;      // 0x08

        // Drops one reference and frees the block through the global heap when it was the last.
        void Release()
        {
            if ((AtomicOps<int>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                DAT_146577eb0->Free(this);
        }
    };

    // The two low bits of the pointer carry the heap type.
    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
    }

    ~String()
    {
        GetData()->Release();
    }

    size_t HeapTypeBits;    // 0x00
};

namespace GFx {

class LoadStates : public RefCountBase<LoadStates, Stat_Default_Mem>
{
};

class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    // Q14: the SDK's destructor is empty and the compiler stores Task's virtual table here by itself. That table
    // has no name in the shared symbol map, so the store is written out against its address.
    virtual ~Task() { *reinterpret_cast<const void**>(this) = DAT_142eb9f00; }

    unsigned int ThisTaskId;                // 0x10
    unsigned int CurrentState;              // 0x14 (volatile in the SDK header)
};

// The game's destructor is the compiler-generated one, which stores no virtual table of its own. It is declared
// here so that this file can define it, and the class is novtable so that the declaration adds no store.
class __declspec(novtable) LoadVarsTask : public Task
{
public:
    virtual ~LoadVarsTask();

    Ptr<LoadStates> pLoadStates;    // 0x18
    String Level0Path;              // 0x20
    String Url;                     // 0x28
    String Data;                    // 0x30
    int FileLen;                    // 0x38
    unsigned int Done;              // 0x3c (volatile in the SDK header)
    bool Succeeded;                 // 0x40
};

// Releases Data, Url, Level0Path and pLoadStates in that order, then runs Task's destructor.
// src: PC_PDB_2019 0x1422728f0
LoadVarsTask::~LoadVarsTask()
{
}

}}  // namespace Scaleform::GFx
}   // namespace f4m_1422728f0

// @f4 0x142272d00
namespace f4m_142272d00 {
// src: PC_PDB_2019 0x142272d00 (function name, class names)
// src: PDB 1.10.155 (member, local and helper names, layouts, base classes, virtual slots, enum values, template arguments)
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

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    };

    // src: PDB 1.10.155 (members, HeapType, constructors, GetData, ToCStr)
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

        String();
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }
        const char* ToCStr() const { return GetData()->Data; }

        unsigned __int64 HeapTypeBits;
    };

    // src: PDB 1.10.155 (member, constructor)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Free)
    template <int Stat>
    class AllocatorBaseGH
    {
    public:
        static void Free(void* memory)
        {
            // an empty array has nothing to free
            if (memory)
            {
                Memory::Free(memory);
            }
        }
    };

    // src: PDB 1.10.155 (DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void DestructArray(T* data, unsigned __int64 count)
        {
            data += count - 1;
            for (unsigned __int64 i = 0; i < count; ++i, --data)
            {
                data->~T();
            }
        }
    };

    template <class T, int Stat>
    class AllocatorGH : public AllocatorBaseGH<Stat>, public ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, constructor, destructor)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}
        ~ArrayDataBase()
        {
            Allocation::DestructArray(Data, Size);
            Allocation::Free(Data);
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage>
    class ArrayBase
    {
    public:
        Storage Data;
    };

    template <class T, int Stat, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Stat>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (layout)
    template <class T, int Stat, class Sizing>
    class ArrayPOD
    {
        uint8_t unknown000[0x18];
    };

    // src: PDB 1.10.155 (Release)
    class RefCountImpl
    {
    public:
        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    class File : public RefCountImpl
    {
    };

    template <class T> class Ptr;

    // src: PDB 1.10.155 (member, constructor, destructor, operator=, conversion)
    template <>
    class Ptr<File>
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        // takes over the reference the caller hands in
        Ptr& operator=(File& object)
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
            pObject = &object;
            return *this;
        }

        operator File*() const { return pObject; }

        File* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (FileUse value, LocationInfo, IsProtocol)
        class URLBuilder
        {
        public:
            enum FileUse
            {
                File_LoadVars = 4
            };

            struct LocationInfo
            {
                LocationInfo(FileUse use, const String& fileName, const String& parentPath)
                    : Use(use), FileName(fileName), ParentPath(parentPath)
                {
                }

                FileUse Use;
                String FileName;
                String ParentPath;
            };

            static bool IsProtocol(const String& path);
        };

        // src: PDB 1.10.155 (BuildURL, OpenFile)
        class LoadStates
        {
        public:
            void BuildURL(String* pdest, const URLBuilder::LocationInfo& loc) const;
            File* OpenFile(const char* purl, unsigned int loadConstants = 0);
        };

        // src: PDB 1.10.155 (ReadBinaryData)
        class MovieImpl
        {
        public:
            static bool ReadBinaryData(ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>* data, File* file, int* fileLength);
        };
    }

    // src: PDB 1.10.155 (member, operator->)
    template <>
    class Ptr<GFx::LoadStates>
    {
    public:
        GFx::LoadStates* operator->() const { return pObject; }

        GFx::LoadStates* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (slots, layout)
        class Task
        {
        public:
            virtual ~Task();
            virtual void Execute() = 0;

            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (base, members, Execute)
        class LoadBinaryTask : public Task
        {
        public:
            virtual void Execute();

            Ptr<LoadStates> pLoadStates;
            String Level0Path;
            String Url;
            ArrayPOD<unsigned char, 2, ArrayDefaultPolicy> Data;
            int FileLen;
            volatile unsigned int Done;
            bool Succeeded;
        };

        void LoadBinaryTask::Execute()
        {
            URLBuilder::LocationInfo loc(URLBuilder::File_LoadVars, Url, Level0Path);
            String fileName;
            pLoadStates->BuildURL(&fileName, loc);

            Ptr<File> pfile;
            Array<unsigned char, 2, ArrayDefaultPolicy> bytes;
            // only plain files are read: loading over a protocol is not built in
            if (!URLBuilder::IsProtocol(fileName))
            {
                pfile = *pLoadStates->OpenFile(fileName.ToCStr());
            }

            if (pfile)
            {
                Succeeded = MovieImpl::ReadBinaryData(&Data, pfile, &FileLen);
            }
            else
            {
                Succeeded = false;
            }

            Done = 1;
        }
    }
}
}   // namespace f4m_142272d00

// @f4 0x142272e20
namespace f4m_142272e20 {
// src: PC_PDB_2019 0x142272e20 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0 destructor, slot 12 Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void unknownVirtual050();
        virtual void unknownVirtual058();
        virtual void Free(void* block) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members and Release; constructors, destructor, GetData, ToCStr)
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    DAT_146577eb0->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        String(const String& other);
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull);
        }
        const char* ToCStr() const { return GetData()->Data; }

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (class)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    // src: PDB 1.10.155 (base)
    class File : public RefCountImpl
    {
    };

    // src: PDB 1.10.155 (member, constructor, destructor, accessors, operator= taking an owned object)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->FUN_14210ec90();
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        // the object's reference passes to the pointer
        Ptr& operator=(T& object)
        {
            if (pObject)
                pObject->FUN_14210ec90();
            pObject = &object;
            return *this;
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members, constructor, destructor)
    template <class T, int Id, class Growth>
    class Array
    {
    public:
        Array() : Data(0), Size(0) { Policy.Capacity = 0; }
        ~Array()
        {
            if (Data)
                DAT_146577eb0->Free(Data);
        }

        T* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (FileUse, LocationInfo, IsProtocol)
        class URLBuilder
        {
        public:
            enum FileUse
            {
                File_LoadVars = 4
            };

            // src: PDB 1.10.155 (members, constructor)
            struct LocationInfo
            {
                LocationInfo(FileUse kind, const String& name, const String& base)
                    : Use(kind), FileName(name), ParentPath(base)
                {
                }

                FileUse Use;
                String FileName;
                String ParentPath;
            };

            static bool IsProtocol(const String& path);
        };

        // src: PDB 1.10.155 (BuildURL, OpenFile)
        class LoadStates
        {
        public:
            void BuildURL(String* out, const URLBuilder::LocationInfo& where) const;
            File* OpenFile(const char* path, unsigned int options = 0);
        };

        // src: PDB 1.10.155 (ReadTextData)
        class MovieImpl
        {
        public:
            static bool ReadTextData(String* out, File* in, int* outLength, bool encoded);
        };

        // src: PDB 1.10.155 (virtual slots 0-1; the members as a gap)
        class Task
        {
        public:
            virtual ~Task();
            virtual void Execute() = 0;

            uint8_t unknown008[0x10];   // the reference count base's count, the task id and state
        };

        // src: PDB 1.10.155 (members, Execute)
        class LoadVarsTask : public Task
        {
        public:
            virtual void Execute();

            Ptr<LoadStates> pLoadStates;
            String Level0Path;
            String Url;
            String Data;
            int FileLen;
            volatile unsigned int Done;
            bool Succeeded;
        };

        // the variables file is opened through the load states (a network address gets no file: this build has
        // no HTTP loading) and read as text; the task then marks itself done
        void LoadVarsTask::Execute()
        {
            URLBuilder::LocationInfo loc(URLBuilder::File_LoadVars, Url, Level0Path);
            String fileName;
            pLoadStates->BuildURL(&fileName, loc);

            Ptr<File> source;
            Array<unsigned char, 2, ArrayDefaultPolicy> bytes;
            if (!URLBuilder::IsProtocol(fileName))
            {
                source = *pLoadStates->OpenFile(fileName.ToCStr());
            }

            if (source)
            {
                Succeeded = MovieImpl::ReadTextData(&Data, source, &FileLen, false);
            }
            else
            {
                Succeeded = false;
            }

            Done = 1;
        }
    }
}
}   // namespace f4m_142272e20

// @f4 0x142272f40
namespace f4m_142272f40 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerTasks.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142272f40
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
    inline static void  Store_Release(C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free((this));
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(const char* data);
    String(const String& src);
    ~String()
    {
        GetData()->Release();
    }
    UPInt       GetLength() const;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
public:
    void        Release();
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular,
        File_Import,
        File_ImageImport,
        File_LoadMovie,
        File_LoadVars,
        File_LoadXML,
        File_LoadCSS,
        File_Sound
    };
    struct LocationInfo
    {
        FileUse         Use;
        String         FileName;
        String         ParentPath;
        LocationInfo(FileUse use, const String& filename = "", const String& parentPath = "")
            : Use(use), FileName(filename), ParentPath(parentPath) { }
    };
    friend class LoadStates;
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
public:
    struct LoadStackItem
    {
    };
public:
    static MovieDefImpl*  CreateMovie_LoadState(LoadStates* pls,
        const URLBuilder::LocationInfo& loc,
        unsigned loadConstants, LoadStackItem* ploadStack = 0, UPInt memoryArena = 0);
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl : public MovieDef
{
};
}}
namespace Scaleform { namespace GFx {
class MoviePreloadTask : public Task
{
public:
    virtual void    Execute();
private:
    Ptr<LoadStates>     pLoadStates;
    unsigned            LoadFlags;
    String              Level0Path;
    String              Url;
    String              UrlStrGfx;
    Ptr<MovieDefImpl>   pDefImpl;
    unsigned   Done;
};
}}
namespace Scaleform { namespace GFx {
void MoviePreloadTask::Execute()
{
    if (UrlStrGfx.GetLength() > 0)
    {
        URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, UrlStrGfx, Level0Path);
        pDefImpl = *LoaderImpl::CreateMovie_LoadState(pLoadStates, loc, LoadFlags);
    }
    if (!pDefImpl)
    {
        URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, Url, Level0Path);
        pDefImpl = *LoaderImpl::CreateMovie_LoadState(pLoadStates, loc, LoadFlags);
    }
    AtomicOps<unsigned>::Store_Release(&Done, 1);
}
}}
}   // namespace f4m_142272f40
