// src/f4staging/f4blk_1421f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1421f8190
namespace f4m_1421f8190 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f8190
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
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
};
template<class T>
class AtomicValueBase
{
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
    virtual void    FUN_14210ec90() = 0;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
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
public:
     void    FUN_14210ec90();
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
        void    FUN_14210ec90()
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
    String(const char* data1, const char* pdata2, const char* pdata3 = 0);
    ~String()
    {
        GetData()->FUN_14210ec90();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceReport;
class FileTypeConstants
{
};
class ResourceKey
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    ResourceLibBase* pLib;
public:
    virtual ~Resource();
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    virtual ResourceReport* GetResourceReport()          ;
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
const char* __cdecl GetShortFilename(const char* purl);
}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  MemoryParams;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ActionControl : public State
{
};
class UserEventHandler : public State
{
public:
    virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
};
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll             = 0x00000000,
        LoadWaitCompletion  = 0x00000001,
        LoadWaitFrame1      = 0x00000002,
        LoadOrdered         = 0x00000010,
        LoadOnThread        = 0x00000040,
        LoadKeepBindData    = 0x00000080,
        LoadImageFiles      = 0x00010000,
        LoadDisableSWF      = 0x00080000,
        LoadDisableImports  = 0x00100000,
        LoadQuietOpen       = 0x00200000,
        LoadDebugHeap       = 0x10000000
    };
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderTask : public Task
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MemoryContext : public RefCountBase<MemoryContext, Stat_Default_Mem>
{
};
class MovieDef : public Resource, public StateBag
{
public:
    virtual unsigned    GetVersion() const = 0;
    virtual unsigned    GetLoadingFrame() const = 0;
    virtual float       GetWidth() const = 0;
    virtual float       GetHeight() const = 0;
    virtual unsigned    GetFrameCount() const = 0;
    virtual float       GetFrameRate() const = 0;
    virtual RectF       GetFrameRect() const = 0;
    virtual unsigned    GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void        WaitForLoadFinish(bool cancel = false) const = 0;
    virtual void        WaitForFrame(unsigned frame) const = 0;
    virtual unsigned    GetFileAttributesA() const = 0;
    virtual unsigned    GetMetadata(char *pbuff, unsigned buffSize) const = 0;
    virtual MemoryHeap* GetLoadDataHeap() const = 0;
    virtual MemoryHeap* GetBindDataHeap() const = 0;
    virtual MemoryHeap* GetImageHeap() const = 0;
    virtual Resource* GetMovieDataResource() const = 0;
    virtual const ExporterInfo*  GetExporterInfo() const  = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
    virtual Movie*   CreateInstance(const MemoryParams& memParams, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0)  = 0;
    virtual Movie*   CreateInstance(MemoryContext* memContext, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0) = 0;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
    };
    Ptr<BindTaskData>  pBindData;
    Movie*          CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* renderQueue);
    Movie*          CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* renderQueue);
    inline unsigned     GetLoadFlags() const        { return pBindData->LoadFlags; }
};
}}
namespace Scaleform { namespace GFx {
Movie* MovieDefImpl::CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue)
{
    String heapName("MovieView \"", GetShortFilename(GetFileURL()), "\"");
    MemoryContext* memContext = CreateMemoryContext(heapName.ToCStr(), memParams,
                                                (GetLoadFlags() & Loader::LoadDebugHeap) != 0);
    if (memContext)
    {
        Movie* movieView = CreateInstance(memContext, initFirstFrame, actionControl, queue);
        memContext->FUN_14210ec90();
        return movieView;
    }
    return 0;
}
}}
}   // namespace f4m_1421f8190

// @f4 0x1421f8270
namespace f4m_1421f8270 {
// src: PC_PDB_2019 0x1421f8270 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
namespace Scaleform
{
    class MemoryHeap;
    class AmpMovieObjectDesc;

    // src: PDB 1.10.155 (class, the count of the shared objects with the virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(Obj& robj) : pObject(&robj) {}
        Ptr(Obj* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Obj>& source)
        {
            if (source.pObject)
                source.pObject->AddRef();
            pObject = source.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }

    protected:
        Obj* pObject;
    };

    namespace Render
    {
        class ThreadCommandQueue;
    }

    namespace GFx
    {
        class MovieDef;
    }

    // src: PDB 1.10.155 (class, base, the slots up to SetMovieDef; the earlier ones are named by offset)
    class AmpStats : public RefCountBase<AmpStats, 2>
    {
    public:
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void SetMovieDef(GFx::MovieDef* pmovieDef) = 0;
    };

    namespace GFx
    {
        class MemoryContext;
        class MemoryParams;
        class ExporterInfo;
        class ResourceReport;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class ResourceBinding;
        class MovieDefImpl;
        class MovieImpl;

        // src: PDB 1.10.155 (class, base, the state type and the state kinds the text names)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ActionControl = 3,
                State_AS2Support = 0x26,
                State_AS3Support = 0x27
            };

            virtual ~State();

        protected:
            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, the action flags)
        class ActionControl : public State
        {
        public:
            unsigned int ActionFlags;
        };

        // src: PDB 1.10.155 (class, base, the movie creation slot)
        class ASSupport : public State
        {
        public:
            virtual MovieImpl* CreateMovie(MemoryContext* memContext) = 0;
        };

        // src: PDB 1.10.155 (class, empty base)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, base, the first four slots, the state accessors the text uses)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            inline void SetActionControl(ActionControl* pac) { SetState(State::State_ActionControl, pac); }
            inline Ptr<ASSupport> GetAS2Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS2Support)); }
            inline Ptr<ASSupport> GetAS3Support() const { return *static_cast<ASSupport*>(GetStateAddRef(State::State_AS3Support)); }
        };

        // src: PDB 1.10.155 (class, the base of the interface to the movie definition)
        class MovieDef;
        class Movie;

        // src: PDB 1.10.155 (class, base, the root of the script side; the slots before Init are named by offset)
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknown008() = 0;
            virtual void unknown010() = 0;
            virtual void unknown018() = 0;
            virtual void unknown020() = 0;
            virtual void unknown028() = 0;
            virtual void unknown030() = 0;
            virtual void unknown038() = 0;
            virtual void unknown040() = 0;
            virtual void unknown048() = 0;
            virtual void unknown050() = 0;
            virtual void unknown058() = 0;
            virtual void unknown060() = 0;
            virtual void unknown068() = 0;
            virtual void unknown070() = 0;
            virtual void unknown078() = 0;
            virtual void unknown080() = 0;
            virtual bool Init(MovieDefImpl* pmovieDef) = 0;

            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
            unsigned char AVMVersion;
        };

        // src: PDB 1.10.155 (class, bases, members; the slots before Advance are named by offset)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            virtual ~Movie();
            virtual MovieDef* GetMovieDef() const = 0;
            virtual void unknown010() = 0;
            virtual void unknown018() = 0;
            virtual void unknown020() = 0;
            virtual void unknown028() = 0;
            virtual void unknown030() = 0;
            virtual void unknown038() = 0;
            virtual void unknown040() = 0;
            virtual void unknown048() = 0;
            virtual void unknown050() = 0;
            virtual void unknown058() = 0;
            virtual void unknown060() = 0;
            virtual void unknown068() = 0;
            virtual void unknown070() = 0;
            virtual void unknown078() = 0;
            virtual void unknown080() = 0;
            virtual void unknown088() = 0;
            virtual void unknown090() = 0;
            virtual void unknown098() = 0;
            virtual void unknown0a0() = 0;
            virtual void unknown0a8() = 0;
            virtual void unknown0b0() = 0;
            virtual void unknown0b8() = 0;
            virtual float Advance(float deltaT, unsigned int frameCatchUpCount, bool capture) = 0;

            void Release();

            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, base, members AdvanceStats and pRTCommandQueue, Init, SetThreadCommandQueue); the rest are gaps
        class MovieImpl : public Movie
        {
        public:
            bool Init(MovieDefImpl* pmovieDef)
            {
                return pASMovieRoot->Init(pmovieDef);
            }

            void SetThreadCommandQueue(Render::ThreadCommandQueue* p) { pRTCommandQueue = p; }

            unsigned char unknown020[0x10];
            Ptr<AmpStats> AdvanceStats;
            unsigned char unknown038[0x30c8];
            Render::ThreadCommandQueue* pRTCommandQueue;
            unsigned char unknown3108[0x38];
        };

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: the first slots and the count)
        class Resource
        {
        public:
            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            unsigned char unknown008[0x8];
            void* pLib;
        };

        // src: PDB 1.10.155 (class MovieDataDef: the data pointer; its nested LoadTaskData holds the header and the file attributes)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
                friend class MovieDataDef;

            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

            private:
                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x13c];
            };

            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue) = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the data definition)
        class MovieDefImpl : public MovieDef
        {
        public:
            class BindTaskData : public RefCountBase<BindTaskData, 2>
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                MemoryHeap* pHeap;
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0xe0];
            };

            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }
            Ptr<ASSupport> GetASSupport() const;

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // src: PC_PDB_2019 0x1421f9400 (function name)
        // @f4-second-body 0x1421f9400
        Ptr<ASSupport> MovieDefImpl::GetASSupport() const
        {
            int avmVersion = GetDataDef()->GetASVersion();
            ASSupport* chosen = 0;
            if (avmVersion <= 2)
                chosen = GetAS2Support();
            else
                chosen = GetAS3Support();
            if (chosen == 0)
                return 0;
            return chosen;
        }

        // src: PC_PDB_2019 0x1421f8270
        Movie* MovieDefImpl::CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, Render::ThreadCommandQueue* queue)
        {
            ASSupport* scriptSupport = GetASSupport();
            if (scriptSupport == 0)
                return 0;

            MovieImpl* newMovie = scriptSupport->CreateMovie(memContext);
            if (newMovie == 0)
                return 0;

            if (actionControl != 0)
                newMovie->SetActionControl(actionControl);

            if (!newMovie->Init(this))
            {
                newMovie->Release();
                return 0;
            }

            if (newMovie->AdvanceStats)
                newMovie->AdvanceStats->SetMovieDef(newMovie->GetMovieDef());

            newMovie->SetThreadCommandQueue(queue);

            if (initFirstFrame)
                newMovie->Advance(0.0f, 0, true);

            return newMovie;
        }
    }
}
}   // namespace f4m_1421f8270

// @f4 0x1421f83a0
namespace f4m_1421f83a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f83a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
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
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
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
public:
     void    FUN_14210ebf0();
     void    FUN_14210ec90();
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->FUN_14210ebf0();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->FUN_14210ec90();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    virtual ResourceKey  GetKey()                        ;
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class	ASIMEManager;
struct  MemoryParams;
class   MemoryContext;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class ASSupport : public State
{
public:
    virtual MovieImpl* CreateMovie(MemoryContext*) =0;
	virtual Ptr<GFx::ASIMEManager> CreateASIMEManager() = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    virtual ~StateBag () ;
    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    inline Ptr<ASSupport>       GetAS2Support() const         { return *(ASSupport*) GetStateAddRef(State::State_AS2Support); }
    inline Ptr<ASSupport>       GetAS3Support() const         { return *(ASSupport*) GetStateAddRef(State::State_AS3Support); }
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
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
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
public:
    enum FileAttrFlags
    {
        FileAttr_UseNetwork         = 0x0001,
        FileAttr_UseActionScript3   = 0x0008,
        FileAttr_HasMetadata        = 0x0010
    };
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
};
}}
namespace Scaleform {
namespace GFx {
class DataAllocator
{
    struct Block
    {
    };
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDataDef;
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
    };
    Ptr<LoadTaskData>  pData;
    int                 GetASVersion() const
    {
        return (GetFileAttributesA() & MovieDef::FileAttr_UseActionScript3) ? 3 : 2;
    }
    unsigned            GetFileAttributesA() const   { return pData->FileAttributes; }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MemoryContext*  CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap);
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    Ptr<ASSupport>          GetASSupport() const;
};
}}
namespace Scaleform { namespace GFx {
MemoryContext* MovieDefImpl::CreateMemoryContext(const char* heapName,
                                                 const MemoryParams& memParams,
                                                 bool debugHeap)
{
    ASSupport* pASSupport = GetASSupport();
    if (pASSupport == 0)
    {
        return 0;
    }
    return pASSupport->CreateMemoryContext(heapName, memParams, debugHeap);
}
Ptr<ASSupport> MovieDefImpl::GetASSupport() const
{
    int asver = GetDataDef()->GetASVersion();
    ASSupport* pASSupport = 0;
    if (asver <= 2)
    {
        pASSupport = GetAS2Support();
    }
    else
    {
        pASSupport = GetAS3Support();
    }
    if (pASSupport == 0)
    {
        return 0;
    }
    return pASSupport;
}
}}
}   // namespace f4m_1421f83a0

// @f4 0x1421f8670
namespace f4m_1421f8670 {
// src: PC_PDB_2019 0x1421f8670
// Scaleform ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray: destroys count scene records (their frame
// labels, the label block and the scene name), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }

        unsigned __int64 Size;
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    ~ArrayData()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

namespace GFx
{
class MovieDataDef
{
public:
    struct FrameLabelInfo
    {
        String Name;
        unsigned int Number;
        unsigned __int64 Pad;
    };

    struct SceneInfo
    {
        String Name;
        unsigned int Offset;
        unsigned int NumFrames;
        unsigned __int64 Pad10;
        ArrayData<FrameLabelInfo, AllocatorLH<FrameLabelInfo, 2>, ArrayDefaultPolicy> Labels;
        unsigned __int64 Pad30;
    };
};
}

template <>
void ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray(GFx::MovieDataDef::SceneInfo* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~SceneInfo();
}
}
}   // namespace f4m_1421f8670

// @f4 0x1421f8f00
namespace f4m_1421f8f00 {
extern "C" {
extern void (__stdcall * DAT_142c17538)(void*);
extern void (__stdcall * DAT_142c17530)(void*);
extern void* DAT_142eca820[];
extern void* DAT_142eca150[];
}

namespace Scaleform
{
namespace GFx
{

class Resource
{
public:
    virtual ~Resource();
    bool AddRef_NotZero();
    void Release();
};

class ImagePacker
{
public:
    virtual void Reset();
    virtual void AddImage();
    virtual void AddSubImage();
    virtual void SetParams();
    virtual void Pack();
    virtual void Finish();
};

class TempBindData;

// Stack-allocated visitor passed to MovieDefImpl::VisitResources during binding.
struct ResourceVisitor
{
    void** pVtable;
    ImagePacker* pImagePacker;
    TempBindData* pTempBindData;

    ~ResourceVisitor()
    {
        pVtable = DAT_142eca150;
    }
};

class MovieDefImpl : public Resource
{
public:
    virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25();
    virtual void VisitResources(ResourceVisitor* pVisitor, unsigned int visitMask);
};

// Shared cross-thread state for a background MovieBindProcess loader task.
class BindTaskData
{
public:
    uint8_t headerData[0x20];
    MovieDefImpl* pMovieDef;
    uint8_t stateData[0x48];
    volatile bool BindingComplete;
    uint8_t trailingData[0x27];
    uint8_t lockStorage[0x28];
};

// RAII critical-section guard for BindTaskData's lock.
struct CriticalSectionLocker
{
    void* pLock;

    explicit CriticalSectionLocker(void* pCriticalSection)
        : pLock(pCriticalSection)
    {
        DAT_142c17538(pLock);
    }

    ~CriticalSectionLocker()
    {
        DAT_142c17530(pLock);
    }
};

// src: PC_PDB_2019 Scaleform::GFx::MovieBindProcess
class MovieBindProcess
{
public:
    uint8_t baseFields[0x30];
    ImagePacker* pImagePacker;
    BindTaskData* pBindData;
    uint8_t loaderFields[0x18];
    TempBindData* pTempBindData;

    void FinishBinding();
};

} // namespace GFx
} // namespace Scaleform

static inline Scaleform::GFx::MovieDefImpl* AcquireBoundMovieDef(Scaleform::GFx::BindTaskData* pBindData)
{
    Scaleform::GFx::CriticalSectionLocker lock(pBindData->lockStorage);
    if (pBindData->pMovieDef && pBindData->pMovieDef->AddRef_NotZero())
    {
        return pBindData->pMovieDef;
    }
    return 0;
}

// Finishes packing bound movie resources if an image packer is active, then marks
// the shared BindTaskData as complete for waiting threads.
// src: PC_PDB_2019 0x1421f8f00
void Scaleform::GFx::MovieBindProcess::FinishBinding()
{
    if (pImagePacker)
    {
        ResourceVisitor visitor;
        visitor.pVtable = DAT_142eca820;
        visitor.pImagePacker = pImagePacker;
        visitor.pTempBindData = pTempBindData;

        MovieDefImpl* pMovieDef = AcquireBoundMovieDef(pBindData);
        pMovieDef->VisitResources(&visitor, 2);
        pImagePacker->Finish();
        if (pMovieDef)
        {
            pMovieDef->Release();
        }
    }
    pBindData->BindingComplete = true;
}
}   // namespace f4m_1421f8f00

// @f4 0x1421f8fe0
namespace f4m_1421f8fe0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Load_Acquire (Kernel/SF_Atomic.h:666), Store_Release (Kernel/SF_Atomic.h:719), Load_Acquire (Kernel/SF_Atomic.h:720).
// src: PC_PDB_2019 0x1421f8fe0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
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
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline operator T* () const        { return this->Load_Acquire(); }
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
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
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    TryAcquireCancel();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     void  DoLock();
     void  Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};
class WaitCondition
{
public:
     void    NotifyAll();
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
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringLH : public String
{
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace GFx {
class LoadStates;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class FileConstants
{
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   TaskManager;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ParseControl : public State
{
};
class StateBag : public FileTypeConstants
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
class Stream : public LogBase<Stream>
{
public:
    inline int   Tell();
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
};
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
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
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform {
namespace GFx {
struct TempBindData;
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
    unsigned            Frame;
    unsigned            BytesLoaded;
    unsigned            FontCount;
    unsigned            ImportCount;
    unsigned            ResourceCount;
    ImportData*         pImportData;
    FontDataUseNode*    pFontData;
    ResourceDataNode*   pResourceData;
    AtomicPtr<FrameBindData> pNextFrame;
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
    Mutex           mMutex;
    WaitCondition   WC;
public:
    Mutex&          GetMutex()      { return mMutex; }
    void            UpdateNotify()  { WC.NotifyAll(); }
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieBindProcess;
        MemoryHeap*         pHeap;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
    public:
        bool                FinishLoadingFrame(LoadProcess* plp, bool finished = 0);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform {
namespace GFx {
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    const SWFProcessInfo&   GetProcessInfo() const     { return ProcessInfo; }
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    FrameBindData* CreateFrameBindData();
    void            CommitFrameTags();
};
}}
namespace Scaleform { namespace GFx {
bool    MovieDataDef::LoadTaskData::FinishLoadingFrame(LoadProcess *plp, bool finished)
{
    plp->CommitFrameTags();
    bool    success = true;
    FrameBindData* pfdata = plp->CreateFrameBindData();
    if (pfdata)
    {
        pfdata->Frame       = LoadingFrame;
        pfdata->BytesLoaded = plp->GetStream()->Tell() -
                              plp->GetProcessInfo().FileStartPos;
    }
    Mutex::Locker lock(&pFrameUpdate->GetMutex());
    if (pfdata)
    {
        if (!BindData.pFrameData)
            BindData.pFrameData = pfdata;
        else
            BindData.pFrameDataLast->pNextFrame = pfdata;
        BindData.pFrameDataLast = pfdata;
        LoadingFrame++;
        if (finished)
            LoadState = LS_LoadFinished;
    }
    else
    {
        LoadState = LS_LoadError;
        success   = false;
    }
    if (finished || !success)
        pFrameUpdate->UpdateNotify();
    return success;
}
}}
}   // namespace f4m_1421f8fe0
