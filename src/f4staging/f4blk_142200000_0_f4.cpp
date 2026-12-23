// src/f4staging/f4blk_142200000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422002b0
namespace f4m_1422002b0 {
// Scaleform::GFx::Resource vftable
extern const void* const DAT_142eafc20[];
// Scaleform::GFx::ImageResource vftable
extern const void* const DAT_142eb02b0[];
// Scaleform::GFx::ImageResource::ImageDelegate vftable
extern const void* const DAT_142eb01e0[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
        AtomicInt& operator=(T v)
        {
            this->Value = v;
            return *this;
        }
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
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

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };
    }

    namespace GFx
    {
        class ResourceLib;

        class ResourceKey
        {
        public:
            ResourceKey();
            ResourceKey& operator=(const ResourceKey& src);

            void* pKeyInterface;
            void* hKeyData;
        };

        // Stand-in without virtuals: the game's Resource vftable (DAT_142eafc20) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            enum ResourceUse
            {
                Use_None = 0
            };

            Resource() : vfptr(DAT_142eafc20)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class ImageResource : public Resource
        {
        public:
            // The game's ImageDelegate vftable (DAT_142eb01e0) has no symbol-map name,
            // so its ctor stores it by hand.
            class __declspec(novtable) ImageDelegate : public Render::Image
            {
            public:
                ImageDelegate() { *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0; }

                Ptr<Render::Image> pImage;
            };

            ImageResource(Render::Image* pimage, const ResourceKey& key, ResourceUse use);

            Render::ImageBase* pImage;
            ImageDelegate Delegate;
            ResourceKey Key;
            ResourceUse UseType;
        };

        // src: PC_PDB_2019 0x1422002b0
        ImageResource::ImageResource(Render::Image* pimage, const ResourceKey& key, ResourceUse use) : pImage((vfptr = DAT_142eb02b0, (Render::ImageBase*)0))
        {
            if (pImage && pImage != &Delegate)
                pImage->Release();
            Delegate.pImage = pimage;
            pImage = &Delegate;
            Key = key;
            UseType = use;
        }
    }
}
}   // namespace f4m_1422002b0

// @f4 0x1422003e0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422003e0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoadProcess vftables (LoaderTask part, LogBase part; no symbol-map names)
extern const void* const DAT_142ecaa78[];
extern const void* const DAT_142ecaa90[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned short UInt16;

    class MemoryHeap;
    class File;
    class Log;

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
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T, int SID, class P>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    template <int A, int B, int C>
    struct ArrayConstPolicy
    {
    };

    namespace Render
    {
        namespace JPEG
        {
            class TablesHeader : public RefCountBase<TablesHeader, 2>
            {
            };
        }
    }

    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            unsigned SType;
        };

        class ParseControl : public State
        {
        public:
            unsigned GetParseFlags() const { return ParseFlags; }

            unsigned ParseFlags;
        };

        class LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            void* pBindStates;
            void* pLog;
            Ptr<ParseControl> pParseControl;
        };

        class Task : public RefCountBase<Task, 2>
        {
        public:
            enum TaskId
            {
                Id_MovieDataLoad = 0x20001
            };

            TaskId ThreadingType;
        };

        class SF_NOVTABLE LoaderTask : public Task
        {
        public:
            LoaderTask(LoadStates* pls, TaskId id);

            Ptr<LoadStates> pLoadStates;
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class ParseControl;

        class Stream
        {
        public:
            Stream(File* pinput, MemoryHeap* pheap, Log* plog, ParseControl* pparseControl);

            char Data[0x280];
        };

        class MovieHeaderData
        {
        public:
            MovieHeaderData();

            char Data[128];
        };

        struct __declspec(align(16)) SWFProcessInfo
        {
            SWFProcessInfo(MemoryHeap* pheap) : Stream(0, pheap, 0, 0), FileAttributes(0) {}

            GFx::Stream Stream;
            MovieHeaderData Header;
            UInt16 FileAttributes;
            char Pad[14];
        };

        class MovieBindProcess : public RefCountBase<MovieBindProcess, 2>
        {
        };
        class TempBindData;
        class ImportData;
        class ResourceDataNode;
        class FontDataUseNode;
        class TimelineIODef;
        class ExecuteTag;

        class MovieDataDef
        {
        public:
            class LoadTaskData : public RefCountBase<LoadTaskData, 2>
            {
            public:
                char Pad[0x28];
                MemoryHeap* pHeap;
            };

            char Pad[0x40];
            Ptr<LoadTaskData> pData;
        };

        class SF_NOVTABLE LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot,
                LS_LoadingSprite,
                LS_LoadFinished,
                LS_LoadCanceled,
                LS_LoadError
            };

            LoadProcess(MovieDataDef* pdataDef, LoadStates* pstates, unsigned loadFlags);

            unsigned ParseFlags;
            Ptr<MovieBindProcess> pBindProcess;
            Ptr<MovieDataDef::LoadTaskData> pLoadData;
            MovieDataDef* pDataDef_Unsafe;
            SWFProcessInfo ProcessInfo;
            Ptr<Render::JPEG::TablesHeader> pJpegTables;
            unsigned LoadFlags;
            unsigned ImportIndex;
            TempBindData* pTempBindData;
            unsigned ImportDataCount;
            unsigned ResourceDataCount;
            unsigned FontDataCount;
            ImportData* pImportDataLast;
            ImportData* pImportData;
            ResourceDataNode* pResourceData;
            ResourceDataNode* pResourceDataLast;
            FontDataUseNode* pFontData;
            FontDataUseNode* pFontDataLast;
            LoadStateType LoadState;
            TimelineIODef* pTimelineDef;
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> > FrameTags[2];
            Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> > InitActionTags;
            unsigned ASInitActionTagsNum;
            Stream* pAltStream;
        };

        // src: PC_PDB_2019 0x1422003e0
        LoadProcess::LoadProcess(MovieDataDef* pdataDef, LoadStates* pstates, unsigned loadFlags)
            : LoaderTask(pstates, Id_MovieDataLoad),
              pBindProcess((*reinterpret_cast<const void* const**>(static_cast<LoaderTask*>(this)) = DAT_142ecaa78, *reinterpret_cast<const void* const**>(static_cast<LogBase<LoadProcess>*>(this)) = DAT_142ecaa90, Ptr<MovieBindProcess>())),
              ProcessInfo(pdataDef->pData->pHeap)
        {
            ParseFlags = pstates->pParseControl ? pstates->pParseControl->GetParseFlags() : 0;
            pLoadData = pdataDef->pData;
            pDataDef_Unsafe = pdataDef;
            pTimelineDef = 0;
            LoadFlags = loadFlags;
            LoadState = LS_LoadingRoot;
            ImportIndex = 0;
            ImportDataCount = 0;
            ResourceDataCount = 0;
            FontDataCount = 0;
            pImportData = pImportDataLast = 0;
            pResourceData = pResourceDataLast = 0;
            pFontData = pFontDataLast = 0;
            pAltStream = 0;
            pTempBindData = 0;
            ASInitActionTagsNum = 0;
        }
    }
}
}   // namespace f4m_1422003e0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142200570
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142200570 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoadStates vftable (no symbol-map name)
extern const void* const DAT_142ecaa60[];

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
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }
        Ptr& operator=(C* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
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

        C* pObject;
    };

    class String
    {
    public:
        String();
        ~String();

        void* pData;
    };

    template <class T, int SID = 2>
    class Array
    {
    public:
        Array() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageFileHandlerRegistry = 15,
                State_ParseControl = 16,
                State_ProgressHandler = 17,
                State_TaskManager = 24,
                State_ZlibSupport = 29,
                State_AS3Support = 39
            };
        };

        class LogState : public State {};
        class ParseControl : public State {};
        class ProgressHandler : public State {};
        class TaskManager : public State {};
        class ImageFileHandlerRegistry : public State {};
        class ZlibSupportBase : public State {};
        class ASSupport : public State {};
        class ResourceWeakLib : public RefCountBase<ResourceWeakLib, 2> {};
        class MovieDefImpl;

        class SF_NOVTABLE StateBag
        {
        public:
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<LogState> GetLogState() const;
            Ptr<ParseControl> GetParseControl() const { return *(ParseControl*)GetStateAddRef(State::State_ParseControl); }
            Ptr<ProgressHandler> GetProgressHandler() const { return *(ProgressHandler*)GetStateAddRef(State::State_ProgressHandler); }
            Ptr<TaskManager> GetTaskManager() const { return *(TaskManager*)GetStateAddRef(State::State_TaskManager); }
            Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const { return *(ImageFileHandlerRegistry*)GetStateAddRef(State::State_ImageFileHandlerRegistry); }
            Ptr<ZlibSupportBase> GetZlibSupport() const { return *(ZlibSupportBase*)GetStateAddRef(State::State_ZlibSupport); }
            Ptr<ASSupport> GetAS3Support() const { return *(ASSupport*)GetStateAddRef(State::State_AS3Support); }
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            ResourceWeakLib* GetWeakResourceLib() const { return pWeakResourceLib.pObject; }

            void* pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
        };

        class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
        {
        public:
            MovieDefBindStates(MovieDefBindStates* pother);
            MovieDefBindStates(StateBag* pstates);

            char Data[64];
        };

        class SF_NOVTABLE LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            LoadStates(LoaderImpl* pimpl, StateBag* pstates, MovieDefBindStates* pbindStates);

            Ptr<MovieDefBindStates> pBindStates;
            Ptr<LogState> pLog;
            Ptr<ParseControl> pParseControl;
            Ptr<ProgressHandler> pProgressHandler;
            Ptr<TaskManager> pTaskManager;
            Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
            Ptr<ZlibSupportBase> pZlibSupport;
            Ptr<ASSupport> pAS2Support;
            Ptr<ASSupport> pAS3Support;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            Ptr<LoaderImpl> pLoaderImpl;
            String RelativePath;
            bool ThreadedLoading;
            Array<Ptr<MovieDefImpl> > SubstituteFontMovieDefs;
        };

        // src: PC_PDB_2019 0x142200570
        LoadStates::LoadStates(LoaderImpl* pimpl, StateBag* pstates, MovieDefBindStates* pbindStates)
            : RefCountBase<LoadStates, 2>(DAT_142ecaa60), ThreadedLoading(false)
        {
            pLoaderImpl = pimpl;
            pWeakResourceLib = pimpl->GetWeakResourceLib();
            if (!pstates)
                pstates = pimpl;
            pBindStates = *(pbindStates ? new MovieDefBindStates(pbindStates) : new MovieDefBindStates(pstates));
            pLog = pstates->GetLogState();
            pParseControl = pstates->GetParseControl();
            pProgressHandler = pstates->GetProgressHandler();
            pTaskManager = pstates->GetTaskManager();
            pImageFileHandlerRegistry = pstates->GetImageFileHandlerRegistry();
            pZlibSupport = pstates->GetZlibSupport();
            pAS3Support = pstates->GetAS3Support();
        }
    }
}
}   // namespace f4m_142200570
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142200870
namespace f4m_142200870 {
// src: PC_PDB_2019 0x142200870 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::LoadStates::LoadStates(void) (symbols file)

extern uint8_t DAT_142d274a0[];     // Scaleform::RefCountImplCore::`vftable'
extern uint8_t DAT_142ecaa60[];     // Scaleform::GFx::LoadStates::`vftable'

namespace Scaleform {

class String
{
public:
    String();
    ~String();

    uint64_t HeapTypeBits;
};

namespace GFx {

// RefCountImplCore: the reference count starts at 1.
struct RefCountImplCore142200870
{
    const void* vt;
    volatile int RefCount;

    RefCountImplCore142200870() : vt(DAT_142d274a0), RefCount(1) {}
    ~RefCountImplCore142200870();
};

// RefCountBase<LoadStates, StatMD_Other_Mem>
struct RefCountBase142200870 : RefCountImplCore142200870
{
    RefCountBase142200870() { vt = DAT_142ecaa60; }
};

template<class T>
struct Ptr142200870
{
    T* pObject;
    Ptr142200870() : pObject(0) {}
};

// ArrayDefaultPolicy
struct ArrayPolicy142200870
{
    uint64_t Capacity;
    ArrayPolicy142200870() : Capacity(0) {}
};

// ArrayLH<T>: ArrayData<T, AllocatorLH<T>, ArrayDefaultPolicy>
template<class T>
struct ArrayLH142200870
{
    T* Data;
    uint64_t Size;
    ArrayPolicy142200870 Policy;
    ArrayLH142200870() : Data(0), Size(0) {}
};

class LoadStates : public RefCountBase142200870
{
public:
    LoadStates();

    Ptr142200870<void> pLoaderImpl;             // 0x10
    Ptr142200870<void> pBindStates;             // 0x18
    Ptr142200870<void> pWeakResourceLib;        // 0x20
    Ptr142200870<void> pLog;                    // 0x28
    Ptr142200870<void> pParseControl;           // 0x30
    Ptr142200870<void> pProgressHandler;        // 0x38
    Ptr142200870<void> pTaskManager;            // 0x40
    Ptr142200870<void> pFileOpener;             // 0x48
    Ptr142200870<void> pImageCreator;           // 0x50
    Ptr142200870<void> pFontCompactorParams;    // 0x58
    Ptr142200870<void> pFontPackParams;         // 0x60
    String RelativePath;                        // 0x68
    bool ThreadedLoading;                       // 0x70
    ArrayLH142200870<void*> SubstituteFontMovieDefs;    // 0x78
};

LoadStates::LoadStates() : ThreadedLoading(false)
{
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142200870

// @f4 0x142200a60
namespace f4m_142200a60 {
// GFx::MovieDefBindStates vftable
extern const void* const DAT_142ecaa30[];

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
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    namespace GFx
    {
        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_None
            };
        };

        class FileOpener : public State {};
        class URLBuilder : public State {};
        class ImageCreator : public State {};
        class ImageFileHandlerRegistry : public State {};
        class ImportVisitor : public State {};
        class FontPackParams : public State {};
        class FontCompactorParams : public State {};
        class ImagePackParamsBase : public State {};

        class StateBag
        {
        public:
            virtual ~StateBag();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void GetStatesAddRef(State** pstates, const State::StateType* pstateTypes, unsigned count) const;
        };
    }
}

// the static list of the seven state types MovieDefBindStates pulls from the shared bag
extern const Scaleform::GFx::State::StateType DAT_142ecaa38[];

namespace Scaleform
{
    namespace GFx
    {
        // The game's MovieDefBindStates vftable (DAT_142ecaa30) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
        {
        public:
            MovieDefBindStates(StateBag* psharedState);

            Ptr<FileOpener> pFileOpener;
            Ptr<URLBuilder> pURLBulider;
            Ptr<ImageCreator> pImageCreator;
            Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
            Ptr<ImportVisitor> pImportVisitor;
            Ptr<FontPackParams> pFontPackParams;
            Ptr<FontCompactorParams> pFontCompactorParams;
            Ptr<ImagePackParamsBase> pImagePackParams;
        };

        // src: PC_PDB_2019 0x142200a60
        MovieDefBindStates::MovieDefBindStates(StateBag* psharedState)
            : pFileOpener((*reinterpret_cast<const void* const**>(this) = DAT_142ecaa30, (FileOpener*)0))
        {
            State* pstates[7] = { 0, 0, 0, 0, 0, 0, 0 };
            psharedState->GetStatesAddRef(pstates, DAT_142ecaa38, 7);
            pFileOpener = *(FileOpener*)pstates[0];
            pURLBulider = *(URLBuilder*)pstates[1];
            pImageCreator = *(ImageCreator*)pstates[2];
            pImportVisitor = *(ImportVisitor*)pstates[3];
            pFontPackParams = *(FontPackParams*)pstates[4];
            pFontCompactorParams = *(FontCompactorParams*)pstates[5];
            pImagePackParams = *(ImagePackParamsBase*)pstates[6];
        }
    }
}
}   // namespace f4m_142200a60

// @f4 0x142200d00
namespace f4m_142200d00 {
// src: PC_PDB_2019 0x142200d00 (Scaleform::Render::WrapperImageSource::WrapperImageSource, Scaleform/GFx/GFx_LoadProcess.cpp)
// An image source that just hands out an existing image: keeps a counted reference to the delegate.

extern const void* const DAT_142eca970[];   // Scaleform::Render::WrapperImageSource vtable

namespace Scaleform
{
    // src: Scaleform (RefCountImplCore: vtable + reference count starting at 1)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;          // 08
    };

namespace Render
{
    // src: PC_PDB_2019 (Scaleform::Render::Image, reduced; RefCountVImpl puts AddRef in slot 1)
    class Image
    {
    public:
        virtual ~Image();
        virtual void AddRef();
        virtual void Release();
    };

    // src: PC_PDB_2019 (Scaleform::Render::ImageSource, reduced)
    class __declspec(novtable) ImageSource : public RefCountImplCore
    {
    };

    // src: PC_PDB_2019 (Scaleform::Render::WrapperImageSource)
    class __declspec(novtable) WrapperImageSource : public ImageSource
    {
    public:
        WrapperImageSource(Image* pdelegate);

        Image* pDelegate;               // 10 Ptr<Image>
    };

    WrapperImageSource::WrapperImageSource(Image* pdelegate)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142eca970;
        if (pdelegate)
            pdelegate->AddRef();
        pDelegate = pdelegate;
    }
}
}
}   // namespace f4m_142200d00
