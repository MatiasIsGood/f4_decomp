// src/f4staging/f4blk_142130000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142130290
namespace f4m_142130290 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142130290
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
namespace Scaleform { namespace GFx {
class LoadProcess;
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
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
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
      void* operator new(UPInt sz, Scaleform::MemoryHeap* heap, int blocktype) { (blocktype); void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*, int) ;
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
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
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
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
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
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
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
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
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    void        Release();
    virtual ~Resource();
};
class ResourceReport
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
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
    ResourceId        Id;
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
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
namespace Scaleform { namespace Render {
class ImageFileHandler
{
};
}}
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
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
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    UByte           UnusedBits;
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
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
};
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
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
class MovieBindProcess;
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
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
    public:
        MemoryHeap*         GetHeap() const             { return pHeap; }
        void                AddResource(ResourceId rid, Resource* pres);
    };
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
class ShapeBaseCharacterDef : public GFx::CharacterDef
{
protected:
    Ptr<Render::ShapeMeshProvider>  pShapeMeshProvider;
};
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
};
class ConstShapeWithStyles : public ShapeDataBase
{
};
}}
namespace Scaleform { namespace GFx {
class MorphCharacterDef : public ShapeBaseCharacterDef
{
public:
    MorphCharacterDef();
    void            Read(LoadProcess* p, const TagInfo& tagInfo, bool withStyle);
private:
    Ptr<ConstShapeWithStyles>   pShape1;
    Ptr<ConstShapeWithStyles>   pShape2;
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
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    inline void         AddResource(ResourceId rid, Resource* pres)
    {
        if (LoadState == LS_LoadingRoot)
            pLoadData->AddResource(rid, pres);
    }
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineShapeMorphLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16 characterId = p->ReadU16();
    p->LogParse("  ShapeMorphLoader: id = %d\n", characterId);
    Ptr<MorphCharacterDef> morph =
        *new(p->GetLoadHeap(),StatMD_CharDefs_Mem) MorphCharacterDef;
    morph->Read(p, tagInfo, true);
    p->AddResource(ResourceId(characterId), morph);
}
}}
}   // namespace f4m_142130290

// @f4 0x1421307d0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1421307d0 {
#define SF_NOVTABLE __declspec(novtable)

// GFx::PlaceObject2Tag / PlaceObject2Taga vftables (unnamed in the symbol map)
extern const void* const DAT_142eba410[];
extern const void* const DAT_142eba470[];
// "  PlaceObject2Tag\n"
extern const char DAT_142ebaa70[];
// "GFx_PlaceObject2Loader - AS2 support is not installed. Tag is skipped."
extern const char DAT_142ebaa90[];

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

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            T M[2][4];
        };
    }

    namespace GFx
    {
        class ResourceLib;
        class LoadProcess;
        class MovieBindProcess;

        enum TagType
        {
            Tag_End
        };

        struct TagInfo
        {
            TagType TagType;
            int TagOffset;
            int TagLength;
            int TagDataOffset;
        };

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* pfmt, ...) const;
            void LogError(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }
            int Tell() const { return (int)(FilePos - DataSize + Pos); }
            unsigned short ReadU16()
            {
                Align();
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

            int ReadToBuffer(unsigned char* pdestBuf, unsigned sz);

        private:
            bool PopulateBuffer(int size);

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            unsigned char CurrentByte;
            unsigned char UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            unsigned char* pBuffer;
            unsigned BufferSize;
            unsigned char BuiltinBuffer[512];
        };

        class ExecuteTag
        {
        public:
            virtual ~ExecuteTag();
        };

        class SF_NOVTABLE PlaceObject2Tag : public ExecuteTag
        {
        public:
            PlaceObject2Tag() { *reinterpret_cast<const void* const**>(this) = DAT_142eba410; }

            static bool HasEventHandlers(Stream* pin);
            static void RestructureForEventHandlers(unsigned char* pdata);

            unsigned char pData[1];
        };

        class SF_NOVTABLE PlaceObject2Taga : public PlaceObject2Tag
        {
        public:
            PlaceObject2Taga() { *reinterpret_cast<const void* const**>(this) = DAT_142eba470; }
        };

        class ASSupport
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual PlaceObject2Tag* AllocPlaceObject2Tag(LoadProcess* p, UPInt dataSz, unsigned char swfVer);
        };

        class LoadStates
        {
        public:
            ASSupport* GetAS2Support() const { return pAS2Support; }

            char Pad[0x48];
            ASSupport* pAS2Support;
        };

        class DataAllocator
        {
        public:
            void* Alloc(UPInt bytes)
            {
                bytes = (bytes + 7) & ~UPInt(7);
                if (bytes <= BytesLeft)
                {
                    void* pmem = pCurrent;
                    pCurrent += bytes;
                    BytesLeft -= bytes;
                    return pmem;
                }
                return OverflowAlloc(bytes);
            }

        private:
            void* OverflowAlloc(UPInt bytes);

        public:
            unsigned char* pCurrent;
            UPInt BytesLeft;
            void* pAllocations;
            MemoryHeap* pHeap;
        };

        struct MovieHeaderData
        {
            unsigned FileLength;
            unsigned Version;
        };

        class MovieDataDef
        {
        public:
            enum FileAttrFlags
            {
                FileAttr_UseActionScript3 = 0x0008
            };

            class LoadTaskData
            {
            public:
                void* AllocTagMemory(UPInt bytes) { return TagMemAllocator.Alloc(bytes); }

                void* vfptr;
                int RefCount;
                DataAllocator TagMemAllocator;
                char Pad30[0x20];
                MovieHeaderData Header;
                char Pad58[0x78];
                unsigned FileAttributes;
            };
        };

        struct SWFProcessInfo
        {
            Stream Stream;
        };

        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            int RefCount;
            int ThisTaskId;
            int CurrentState;
            LoadStates* pLoadStates;
        };

        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
            unsigned GetVersion() const { return pLoadData->Header.Version; }
            unsigned GetFileAttributes() const { return pLoadData->FileAttributes; }
            LoadStates* GetLoadStates() const { return pLoadStates; }

            template <class T>
            T* AllocTag(UPInt dataSz)
            {
                return new (pLoadData->AllocTagMemory(sizeof(T) - 1 + dataSz)) T;
            }

            void AddExecuteTag(ExecuteTag* ptag);

            unsigned ParseFlags;
            void* pBindProcess;
            MovieDataDef::LoadTaskData* pLoadData;
            void* pDataDef_Unsafe;
            void* unk48;
            SWFProcessInfo ProcessInfo;
            char Pad[0x418 - 0x50 - sizeof(SWFProcessInfo)];
            Stream* pAltStream;
        };
    }
}

// shares its body with PlaceObject3Tag::ComputeDataSize (identical code); no bound name
Scaleform::UPInt FUN_1423157b0(Scaleform::GFx::Stream* pin, unsigned swfVersion);

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1421307d0
        void GFx_PlaceObject2Loader(LoadProcess* p, const TagInfo& tagInfo)
        {
            p->LogParse(DAT_142ebaa70);

            Stream* pin = p->GetStream();
            UPInt dataSz = FUN_1423157b0(pin, p->GetVersion());
            bool hasEventHandlers = PlaceObject2Tag::HasEventHandlers(pin);
            PlaceObject2Tag* ptag;
            if (hasEventHandlers)
                dataSz += sizeof(void*);
            if (hasEventHandlers && !(p->GetFileAttributes() & MovieDataDef::FileAttr_UseActionScript3))
            {
                ASSupport* pas2 = p->GetLoadStates()->GetAS2Support();
                if (!pas2)
                {
                    p->LogError(DAT_142ebaa90);
                    return;
                }
                ptag = pas2->AllocPlaceObject2Tag(p, dataSz, (unsigned char)p->GetVersion());
            }
            else if (p->GetVersion() >= 6)
                ptag = p->AllocTag<PlaceObject2Tag>(dataSz);
            else
                ptag = p->AllocTag<PlaceObject2Taga>(dataSz);

            if (!ptag)
                return;
            if (hasEventHandlers)
            {
                pin->ReadToBuffer(ptag->pData + sizeof(void*), (unsigned)(dataSz - sizeof(void*)));
                PlaceObject2Tag::RestructureForEventHandlers(ptag->pData);
            }
            else
                pin->ReadToBuffer(ptag->pData, (unsigned)dataSz);
            p->AddExecuteTag(ptag);
        }
    }
}
}   // namespace f4m_1421307d0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142130a90
namespace f4m_142130a90 {
// Loading a DefineBitsLossless / DefineBitsLossless2 tag: the character id, bitmap format and size are read, and a
// zlib-compressed image source for the tag's remaining data is registered as the character's image resource.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned long UInt32;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;

class File;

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
    Ptr& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

template <class T>
class Size
{
public:
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;
    T Height;
};

typedef Size<UInt32> ImageSize;

enum ImageFormat
{
    Image_None = 0,
    Image_R8G8B8A8 = 1,
    Image_B8G8R8A8 = 2,
    Image_R8G8B8 = 3
};

class ImageSource
{
public:
    virtual ~ImageSource();
    virtual void AddRef();
    virtual void Release();
};

}

namespace GFx {

class ZlibSupportBase;

class ZlibImageSource : public Render::ImageSource
{
public:
    enum SourceBitmapDataFormat
    {
        ColorMappedRGB,
        RGB16,
        RGB24,
        ColorMappedRGBA,
        RGBA
    };

    ZlibImageSource(ZlibSupportBase* zlib, File* file, const Render::ImageSize& sz, SourceBitmapDataFormat bitmapFormat,
                    Render::ImageFormat format, UInt16 colorTableSize, UPInt dataLength);

    static void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size); }
    static void operator delete(void* p);

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class ResourceId
{
public:
    explicit ResourceId(unsigned id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

    unsigned Id;
};

class Stream
{
public:
    void Align() { UnusedBits = 0; }

    UByte ReadU8()
    {
        Align();
        if ((int)(DataSize - Pos) < 1)
            PopulateBuffer1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        Align();
        if ((int)(DataSize - Pos) < 2)
            PopulateBuffer(2);
        UInt16 val = UInt16(pBuffer[Pos]) | UInt16(pBuffer[Pos + 1] << 8);
        Pos += 2;
        return val;
    }
    int Tell() const { return FilePos + Pos - DataSize; }

private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();

public:
    unsigned char unk00[0x29];
    UByte UnusedBits;
    unsigned char unk2A[0x22];
    unsigned Pos;
    unsigned DataSize;
    int FilePos;
    unsigned char unk58[0x8];
    UByte* pBuffer;
};

struct TagInfo
{
    int TagType;
    int unk04;
    int TagDataOffset;
    int TagLength;
};

template <class D>
class LogBase
{
public:
    void LogParse(const char* fmt, ...) const;
    void LogError(const char* fmt, ...) const;
};

struct LoadStates
{
    unsigned char unk00[0x40];
    ZlibSupportBase* pZlibSupport;
};

extern const char DAT_142eba930[];
extern const char DAT_142eba980[];

class LoadProcessBase
{
public:
    virtual ~LoadProcessBase();

    void* unk08;
    void* unk10;
    LoadStates* pLoadStates;
};

class LoadProcess : public LoadProcessBase, public LogBase<LoadProcess>
{
public:
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfoStream; }
    UByte ReadU8() { return GetStream()->ReadU8(); }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    int Tell() { return GetStream()->Tell(); }
    File* GetUnderlyingFile();
    void AddImageResource(ResourceId rid, Render::ImageSource* pimgSrc);
    ZlibSupportBase* GetZlibSupport() const { return pLoadStates->pZlibSupport; }

    unsigned char unk020[0x30];
    Stream ProcessInfoStream;
    unsigned char unk0B8[0x360];
    Stream* pAltStream;
};

// src: PC_PDB_2019 0x142130a90
void GFx_DefineBitsLossless2Loader(LoadProcess* p, const TagInfo& tagInfo)
{
    UInt16 characterId = p->ReadU16();
    UByte bitmapFormat = p->ReadU8();
    UInt16 width = p->ReadU16();
    UInt16 height = p->ReadU16();

    p->LogParse(DAT_142eba930, tagInfo.TagType, characterId, bitmapFormat, width, height);

    Ptr<Render::ImageSource> imgSrc;
    ZlibSupportBase* zlib = p->GetZlibSupport();
    if (!zlib)
    {
        p->LogError(DAT_142eba980);
    }
    else if (tagInfo.TagType == 20)
    {
        if (bitmapFormat == 3)
        {
            UInt16 colorTableSize = UInt16(p->ReadU8()) + 1;
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::ColorMappedRGB, Render::Image_R8G8B8, colorTableSize, dataSize);
        }
        else if (bitmapFormat == 4)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB16, Render::Image_R8G8B8, 0, dataSize);
        }
        else if (bitmapFormat == 5)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB24, Render::Image_R8G8B8, 0, dataSize);
        }
    }
    else
    {
        if (bitmapFormat == 3)
        {
            UInt16 colorTableSize = UInt16(p->ReadU8()) + 1;
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::ColorMappedRGBA, Render::Image_R8G8B8A8, colorTableSize, dataSize);
        }
        else if (bitmapFormat == 4)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGB16, Render::Image_R8G8B8A8, 0, dataSize);
        }
        else if (bitmapFormat == 5)
        {
            int dataSize = tagInfo.TagDataOffset + tagInfo.TagLength - p->Tell();
            imgSrc = *new ZlibImageSource(zlib, p->GetUnderlyingFile(), Render::ImageSize(width, height),
                                          ZlibImageSource::RGBA, Render::Image_R8G8B8A8, 0, dataSize);
        }
    }
    p->AddImageResource(ResourceId(characterId), imgSrc.GetPtr());
}

}
}
}   // namespace f4m_142130a90

// @f4 0x142130fe0
namespace f4m_142130fe0 {
namespace Scaleform
{
	typedef unsigned __int64 UPInt;
	typedef unsigned char UByte;
	typedef unsigned short UInt16;

	class MemoryHeap
	{
	public:
		virtual void Pad00();
		virtual void Pad01();
		virtual void Pad02();
		virtual void Pad03();
		virtual void Pad04();
		virtual void Pad05();
		virtual void Pad06();
		virtual void Pad07();
		virtual void Pad08();
		virtual void Pad09();
		virtual void* Alloc(UPInt size, const void* pinfo = 0);
	};

	namespace GFx
	{
		class ResourceId
		{
		public:
			ResourceId(unsigned int aId) : Id(aId) {}
			ResourceId(const ResourceId& arId) : Id(arId.Id) {}

			unsigned int Id;
		};

		class Resource
		{
		public:
			static void* operator new(UPInt size, MemoryHeap* pheap) { return pheap->Alloc(size, 0); }
			static void operator delete(void*, MemoryHeap*) {}
			static void operator delete(void* p);

			void SetId(ResourceId aId) { Id = aId.Id; }
			void Release();

			unsigned char pad00[0x18];
			unsigned int Id;
			unsigned char pad1c[0x60 - 0x1c];
		};

		class Stream
		{
		public:
			void Align() { UnusedBits = 0; }

			UInt16 ReadU16()
			{
				Align();
				if (int(DataSize - Pos) < 2)
				{
					PopulateBuffer(2);
				}
				UInt16 val = static_cast<UInt16>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
				Pos += 2;
				return val;
			}

		private:
			bool PopulateBuffer(int size);

		public:
			unsigned char pad00[0x29];
			UByte UnusedBits;
			unsigned char pad2a[0x4c - 0x2a];
			unsigned int Pos;
			unsigned int DataSize;
			unsigned char pad54[0x60 - 0x54];
			UByte* pBuffer;
		};

		class MovieDataDef
		{
		public:
			class LoadTaskData
			{
			public:
				void AddResource(ResourceId rid, Resource* pres);

				unsigned char pad00[0x38];
				MemoryHeap* pHeap;
			};
		};

		class LoadProcess;

		template <class T>
		class LogBase
		{
		public:
			void LogParse(const char* pfmt, ...) const;

			void* pLogVtbl;
		};

		struct SWFProcessInfo
		{
			Stream ProcessStream;
		};

		class LoaderTask
		{
		public:
			virtual ~LoaderTask();

			unsigned char pad08[0x20 - 8];
		};

		class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
		{
		public:
			Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.ProcessStream; }
			UInt16 ReadU16() { return GetStream()->ReadU16(); }
			MemoryHeap* GetLoadHeap() const { return pLoadData->pHeap; }
			MovieDataDef* GetDataDef() const { return pDataDef_Unsafe; }
			void AddResource(ResourceId rid, Resource* pres)
			{
				MovieDataDef::LoadTaskData* pdata = pLoadData;
				pres->SetId(rid);
				pdata->AddResource(rid, pres);
			}

			unsigned int ParseFlags;
			void* pBindProcess;
			MovieDataDef::LoadTaskData* pLoadData;
			MovieDataDef* pDataDef_Unsafe;
			unsigned char pad48[0x50 - 0x48];
			SWFProcessInfo ProcessInfo;
			unsigned char padSWF[0x418 - 0x50 - sizeof(SWFProcessInfo)];
			Stream* pAltStream;
		};

		class SpriteDef : public Resource
		{
		public:
			SpriteDef(MovieDataDef* pmd);

			void Read(LoadProcess* p, ResourceId charId);
		};

		enum TagType
		{
		};

		struct TagInfo
		{
			TagType TagType;
			int TagOffset;
			int TagLength;
			int TagDataOffset;
		};

		void GFx_SpriteLoader(LoadProcess* p, const TagInfo& tagInfo);
	}
}

// src: PC_PDB_2019 0x142130fe0
void Scaleform::GFx::GFx_SpriteLoader(LoadProcess* p, const TagInfo& tagInfo)
{
	UInt16 characterId = p->ReadU16();
	p->LogParse("  sprite\n  char id = %d\n", characterId);

	SpriteDef* ch = new (p->GetLoadHeap()) SpriteDef(p->GetDataDef());
	ResourceId rid(characterId);
	ch->Read(p, rid);
	p->AddResource(rid, ch);
	ch->Release();
}
}   // namespace f4m_142130fe0
