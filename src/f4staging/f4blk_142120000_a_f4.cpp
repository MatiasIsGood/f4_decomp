// src/f4staging/f4blk_142120000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14212a620
namespace f4m_14212a620 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x14212a620
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    Lock(unsigned spinCount = 0);
};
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
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
private:
    ListNode<B> Root;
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall Alloc(UPInt size)                                       { return DAT_146577eb0->Alloc(size); }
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
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; }
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class String
{
public:
    struct NoCaseHashFunctor
    {
    };
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    HashSetBase() : pTable(0)                       {   }
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class ResourceWeakLib : public ResourceLibBase
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    void                        SetLog(Log *plog);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    Ptr<StateBagImpl> pDelegate;
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
    typedef HashSet<StatePtr, StatePtrHashOp> StateHash;
    StateHash       States;
    mutable Lock   StateLock;
public:
    StateBagImpl(StateBagImpl *pdelegate)
    {
        pDelegate = pdelegate;
    }
    void    CopyStatesFrom(StateBagImpl *pother);
};
struct LoadProcessNode : public ListNode<LoadProcessNode>, public NewOverrideBase<Stat_Default_Mem>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
private:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<ResourceWeakLib>    pWeakResourceLib;
    List<LoadProcessNode>   LoadProcesses;
    Lock                    LoadProcessesLock;
    bool                    DebugHeap;
    class HttpFileCache : public RefCountBase<HttpFileCache, Stat_Default_Mem>
    {
    };
    StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
public:
    LoaderImpl(LoaderImpl* psource);
};
}}
namespace Scaleform { namespace GFx {
LoaderImpl::LoaderImpl(LoaderImpl* psource)
: pWeakResourceLib(psource->pWeakResourceLib), DebugHeap(psource->DebugHeap)
{
    if ((pStateBag = *new StateBagImpl(0)))
    {
        if (psource->pStateBag)
            pStateBag->CopyStatesFrom(psource->pStateBag);
        else
        {
            pStateBag->SetLog(Ptr<Log>(*new Log));
        }
    }
}
}}
}   // namespace f4m_14212a620

// @f4 0x14212a7c0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14212a7c0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::StateBag vftable
extern const void* const DAT_142eae6e8[];
// GFx::StateBagImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const DAT_142eb4840[];
extern const void* const DAT_142eb4848[];
extern const void* const DAT_142eb4870[];
// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const DAT_142eb9f48[];
extern const void* const DAT_142eb9f50[];
extern const void* const DAT_142eb9f78[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        class TextureManager;
    }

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

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    class Log : public RefCountBaseStatImpl<RefCountVImpl, 2>
    {
    public:
        virtual ~Log();
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageCreator = 14,
                State_Clipboard = 25,
                State_TextKeyMap = 26
            };
        };

        class SF_NOVTABLE StateBag
        {
        public:
            StateBag() { *reinterpret_cast<const void* const**>(this) = DAT_142eae6e8; }
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(int stateType, State* pstate);
            void SetLog(Log* plog);
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class SF_NOVTABLE StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag, public LogBase<StateBagImpl>
        {
        public:
            StateBagImpl(StateBagImpl* pdelegate)
                : pDelegate((*reinterpret_cast<const void* const**>(this) = DAT_142eb4840, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = DAT_142eb4848, *reinterpret_cast<const void* const**>(static_cast<LogBase<StateBagImpl>*>(this)) = DAT_142eb4870, Ptr<StateBagImpl>())), States(0)
            {
                pDelegate = pdelegate;
            }

            void CopyStatesFrom(StateBagImpl* pother);

            Ptr<StateBagImpl> pDelegate;
            void* States;
            Lock StateLock;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* GetWeakLib() const { return pWeakLib; }

            ResourceWeakLib* pWeakLib;
        };

        class ImageCreator : public State
        {
        public:
            ImageCreator(Render::TextureManager* textureManager = 0);

            void* pTextureManager;
            bool IsKeepingImageData;
        };

        class Clipboard : public State
        {
        public:
            Clipboard();

            char Data[48];
        };

        class TextKeyMap : public State
        {
        public:
            TextKeyMap();
            TextKeyMap* InitWindowsKeyMap();

            char Data[32];
        };

        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212a7c0
        LoaderImpl::LoaderImpl(ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(this) = DAT_142eb9f48, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = DAT_142eb9f50, *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = DAT_142eb9f78, Ptr<StateBagImpl>())), DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->GetWeakLib();
            pStateBag = *new StateBagImpl(0);
            if (pStateBag)
            {
                pStateBag->SetLog(Ptr<Log>(*new Log));
                pStateBag->SetState(State::State_ImageCreator, Ptr<ImageCreator>(*new ImageCreator()));
                pStateBag->SetState(State::State_Clipboard, Ptr<Clipboard>(*new Clipboard()));
                Ptr<TextKeyMap> keyMap = *(new TextKeyMap())->InitWindowsKeyMap();
                pStateBag->SetState(State::State_TextKeyMap, keyMap);
            }
        }
    }
}
}   // namespace f4m_14212a7c0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14212aa60
#pragma push_macro("SF_NOVTABLE")
namespace f4m_14212aa60 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const DAT_142eb9f48[];
extern const void* const DAT_142eb9f50[];
extern const void* const DAT_142eb9f78[];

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
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class SF_NOVTABLE StateBag
        {
        public:
            virtual ~StateBag();
        };

        class StateBagImpl : public RefCountVImpl, public StateBag
        {
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* pWeakLib;
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        // The game's LoaderImpl vftables (DAT_142eb9f48 / f50 / f78) have no symbol-map names,
        // so the ctor stores them by hand.
        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212aa60
        LoaderImpl::LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<LoaderImpl, 2>*>(this)) = DAT_142eb9f48,
                         *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = DAT_142eb9f50,
                         *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = DAT_142eb9f78, (StateBagImpl*)0)),
              DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->pWeakLib;
            pStateBag = static_cast<StateBagImpl*>(pstates);
        }
    }
}
}   // namespace f4m_14212aa60
#pragma pop_macro("SF_NOVTABLE")
