// src/f4staging/f4blk_142130000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142130390
namespace f4m_142130390 {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

class Resource;

void FUN_142128e20(Resource* resource);

} // namespace Scaleform

namespace Scaleform { namespace Render {
class Font : public RefCountVImpl {};
}} // namespace Scaleform::Render

namespace Scaleform { namespace GFx {

template <class T>
class LogBase {
public:
    virtual ~LogBase();
    void LogParse(const char* pfmt, ...) const;
};

class LoadStates;

class LoaderTask {
public:
    virtual ~LoaderTask();
    char taskState[8];
    void* pLoadStates;
    LoadStates* pStates;
};

typedef unsigned short UInt16;

enum TagType : unsigned {
    Tag_DefineFont = 10,
    Tag_DefineFont2 = 48,
    Tag_DefineFont3 = 75,
    Tag_DefineCompactedFont = 1005
};

class Stream {
public:
    virtual ~Stream();
    unsigned char streamState[0x20];
    unsigned char CurrentByte;
    unsigned char UnusedBits;
    unsigned char bufferState[0x22];
    unsigned int Pos;
    int DataSize;
    int TagOffset;
    int bufferOffset;
    unsigned char* pBuffer;

private:
    bool PopulateBuffer(int bytesNeeded);

public:
    UInt16 ReadU16()
    {
        UnusedBits = 0;
        if (DataSize - (int)Pos < 2)
            PopulateBuffer(2);
        UInt16 value = static_cast<UInt16>((static_cast<UInt16>(pBuffer[Pos + 1]) << 8) | pBuffer[Pos]);
        Pos += 2;
        return value;
    }
};

struct TagInfo {
    TagType TagType;
    int TagOffset;
    int TagLength;
    int TagDataOffset;
};

class ExporterInfo {
public:
    enum ExportFlagConstants {
        EXF_GlyphsStripped = 0x10
    };
};

class FontHeap
{
public:
    virtual ~FontHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void CreateHeap();
    virtual void GetName();
    virtual void GetId();
    virtual void GetFlags();
    virtual void GetParentHeap();
    virtual void* Alloc(size_t size, unsigned flags);
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        unsigned char taskState[0x38];
        FontHeap* heap;
        unsigned char movieHeader[0x40];
        int exporterFormat;
        unsigned char exporterInfo[0x18];
        unsigned exporterFlags;
    };
};

class FontCompactorParams;

class FontState
{
public:
    unsigned char auxiliarySettings[0x40];
    FontCompactorParams* compactor;
};

class LoadStates
{
public:
    unsigned char loaderData[0x10];
    FontState* fontState;
};

class SWFProcessInfo {
public:
    Stream Stream;
};

class LoadProcess;

using Render::Font;

class ResourceId {
public:
    ResourceId(unsigned int id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    unsigned int Id;
};

class ResourceHandle {
public:
    unsigned int Type;
    Scaleform::Resource* pResource;

    ~ResourceHandle()
    {
        if (Type == 0 && pResource)
            Scaleform::FUN_142128e20(pResource);
    }
};

class FontData : public Font {};

class FontDataCompactedSwf : public Font {};

class FontDataCompactedGfx : public Font {};

FontDataCompactedGfx* FUN_142306990(void* memory);
FontDataCompactedSwf* FUN_142306a10(void* memory);
FontData* FUN_1423067d0(void* memory);
void FUN_14230d7e0(FontDataCompactedGfx* font, LoadProcess* process, const TagInfo& tagInfo);
void FUN_14230d9b0(FontDataCompactedSwf* font, LoadProcess* process, const TagInfo& tagInfo);
void FUN_14230c670(FontData* font, LoadProcess* process, const TagInfo& tagInfo);

class LoadProcess : public LoaderTask, public LogBase<LoadProcess> {
public:
    unsigned ParseFlags;
    void* pBindProcess;
    MovieDataDef::LoadTaskData* pLoadData;
    MovieDataDef* pDataDef_Unsafe;
    void* parser;
    SWFProcessInfo ProcessInfo;
    char otherProcessState[0x360];
    Stream* pAltStream;

    Stream* GetStream() { Stream* stream = pAltStream; return stream ? stream : &ProcessInfo.Stream; }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    ResourceHandle AddFontDataResource(ResourceId rid, Font* pfontData);
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;

namespace Scaleform { namespace GFx {
void GFx_DefineFontLoader(LoadProcess* p, TagInfo const& tagInfo);
}}

// src: PC_PDB_2019 0x142130390
void Scaleform::GFx::GFx_DefineFontLoader(Scaleform::GFx::LoadProcess* p, Scaleform::GFx::TagInfo const& tagInfo)
{
    UInt16 fontId = p->ReadU16();
    p->LogParse("  Font: id = %d\n", fontId);

    MovieDataDef::LoadTaskData* loadData = p->pLoadData;
    bool stripped = false;
    if (loadData->exporterFormat && (loadData->exporterFlags & ExporterInfo::EXF_GlyphsStripped))
        stripped = true;

    Font* font;
    if (tagInfo.TagType == Tag_DefineCompactedFont)
    {
        void* memory = loadData->heap->Alloc(0xa8, 0);
        FontDataCompactedGfx* data = memory ? FUN_142306990(memory) : 0;
        FUN_14230d7e0(data, p, tagInfo);
        font = data;
    }
    else if ((tagInfo.TagType == Tag_DefineFont2 || tagInfo.TagType == Tag_DefineFont3)
        && !stripped && p->pStates->fontState->compactor)
    {
        void* memory = loadData->heap->Alloc(0xc0, 0);
        FontDataCompactedSwf* data = memory ? FUN_142306a10(memory) : 0;
        FUN_14230d9b0(data, p, tagInfo);
        font = data;
    }
    else
    {
        void* memory = loadData->heap->Alloc(0x88, 0);
        FontData* data = memory ? FUN_1423067d0(memory) : 0;
        FUN_14230c670(data, p, tagInfo);
        font = data;
    }

    p->AddFontDataResource(ResourceId(fontId), font);
    if (font)
        font->Scaleform::RefCountVImpl::Release();
}
}   // namespace f4m_142130390

// @f4 0x142130630
namespace f4m_142130630 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142130630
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
struct AtomicOpsRawBase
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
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
template<class T, class Allocator> class ArrayUnsafeBase
{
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
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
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
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph;
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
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
    inline void LogError(const char* pfmt, ...) const ;
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
    GFx::TagType TagType;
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
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace GFx {
template<class ContainerType>
class CompactedFont : public RefCountBaseNTS<CompactedFont<ContainerType>, StatMD_Fonts_Mem >
{
};
class FontCompactor : public RefCountBaseNTS<FontCompactor, StatMD_Fonts_Mem>
{
public:
    enum { SID = StatMD_Fonts_Mem };
};
}}
namespace Scaleform {
namespace GFx {
using Render::Font;
using Render::ShapeDataInterface;
class FontData : public Font
{
public:
    void            ReadFontInfo(Stream* in, TagType tagType);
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
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    };
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        Font*               GetFontData(ResourceId rid);
    };
};
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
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
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    inline Font*        GetFontData(ResourceId rid) { return pLoadData->GetFontData(rid); }
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineFontInfoLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    UInt16  fontId = p->ReadU16();
    FontData* pfd = (FontData*)p->GetFontData(ResourceId(fontId));
    if (pfd)
    {
        pfd->ReadFontInfo(p->GetStream(), tagInfo.TagType);
    }
    else
    {
        p->LogError("GFx_DefineFontInfoLoader - can't find FontResource w/ id %d", fontId);
    }
}
}}
}   // namespace f4m_142130630

// @f4 0x142130950
namespace f4m_142130950 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8(__int64, __int64);
};

extern unsigned char DAT_142eba4d0[];
extern unsigned char DAT_142ebaad8[];
extern unsigned char DAT_142ebaaf0[];
__int64 FUN_1421355b0(__int64, __int64);
__int64 FUN_142136380(__int64, __int64);
void FUN_1421363f0(__int64, __int64);
__int64 FUN_1421fc420(__int64, __int64, __int64);
void FUN_1422fba80(__int64, __int64, int);
__int64 FUN_1423157d0(__int64);
unsigned char FUN_1423168c0(__int64);
void FUN_142317500(__int64);

__int64 FUN_142130950(__int64 a0)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1022;
    __int64 v1023;
    __int64 v1028;
    __int64 v1037;
    __int64 v1038;
    unsigned char v1043;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 v1062;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1086;
    __int64 v1088;
    __int64 v1091;
    __int64 v1092;
    __int64 v1105;
    unsigned int v1106;
    __int64 v1107;
    __int64 v1121;
    __int64 v1135;
    unsigned int v1136;
    __int64 v1150;
    __int64 v1151;
    unsigned char t7;
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)((__int64)DAT_142ebaad8);
    v1008 = (__int64)((__int64)(a0) + (__int64)32);
    FUN_1421363f0((__int64)(v1008), (__int64)(v1007));
    v1022 = (__int64)(*(__int64*)((char*)(v1006) + 1048));
    if (v1022 == (__int64)0) {
        v1022 = (__int64)(v1006 + (__int64)80);
    }
    v1023 = (__int64)(v1022);
    v1028 = (__int64)FUN_1423157d0((__int64)(v1023));
    v1037 = (__int64)(v1022);
    v1038 = (__int64)(v1028);
    v1043 = (unsigned char)FUN_1423168c0((__int64)(v1037));
    v1052 = (unsigned int)(v1043);
    if (v1043 != (unsigned char)0) {
        v1053 = (__int64)(*(__int64*)((char*)(v1006) + 56));
        v1038 = (__int64)(v1038 + (__int64)8);
        t7 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1053) + 208) & (unsigned char)8);
        if (t7 == (unsigned char)0) {
            v1054 = (__int64)(*(__int64*)((char*)(v1006) + 24));
            v1055 = (__int64)(*(__int64*)((char*)(v1054) + 72));
            if (v1055 == (__int64)0) {
                v1056 = (__int64)((__int64)DAT_142ebaaf0);
                v1057 = (__int64)(v1006 + (__int64)32);
                v1062 = (__int64)FUN_142136380((__int64)(v1057), (__int64)(v1056));
                goto L142130a6b;
            }
            v1071 = (__int64)(*(__int64*)((char*)(v1055)));
            v1072 = (__int64)(v1038);
            v1073 = (__int64)(v1006);
            v1062 = (__int64)((vc0*)(v1055))->s8((__int64)(v1073), (__int64)(v1072));
            v1086 = (__int64)(v1062);
            goto L142130a2f;
        }
    }
    char* alloc = *(char**)((char*)(v1006) + 56);
    v1088 = (__int64)(v1038 + (__int64)22);
    alloc = (char*)((char*)(alloc) + (__int64)16);
    __int64 available = (__int64)(*(__int64*)((char*)(alloc) + 8));
    v1091 = (__int64)(v1088 & (__int64)(-8));
    if ((unsigned __int64)(v1091) <= (unsigned __int64)(available)) {
        char* oldPtr = *(char**)((char*)(alloc));
        v1086 = (__int64)(oldPtr);
        v1092 = (__int64)(available - v1091);
        v1062 = (__int64)(oldPtr + v1091);
        *(__int64*)((char*)(alloc) + 8) = (__int64)(v1092);
        *(char**)((char*)(alloc)) = (char*)(v1062);
    } else {
        v1062 = (__int64)FUN_1421fc420((__int64)(alloc), (__int64)(v1091), (__int64)(available));
        v1086 = (__int64)(v1062);
    }
    if (v1086 == (__int64)0) goto L142130a6b;
    v1062 = (__int64)((__int64)DAT_142eba4d0);
    *(__int64*)((char*)(v1086)) = (__int64)(v1062);
    L142130a2f:;
    if (v1086 != (__int64)0) {
        v1105 = (__int64)(v1022);
        if ((unsigned char)(v1052) != (unsigned char)0) {
            v1106 = (unsigned int)((unsigned int)(v1038) + (unsigned int)(-8));
            v1107 = (__int64)(v1086 + (__int64)16);
            FUN_1422fba80((__int64)(v1105), (__int64)(v1107), (int)((int)(v1106)));
            v1121 = (__int64)(v1086 + (__int64)8);
            FUN_142317500((__int64)(v1121));
        } else {
            v1135 = (__int64)(v1086 + (__int64)8);
            v1136 = (unsigned int)((unsigned int)(v1038));
            FUN_1422fba80((__int64)(v1105), (__int64)(v1135), (int)((int)(v1136)));
        }
        v1150 = (__int64)(v1086);
        v1151 = (__int64)(v1006);
        v1062 = (__int64)FUN_1421355b0((__int64)(v1151), (__int64)(v1150));
    }
    L142130a6b:;
    return (__int64)(v1062);
}
}   // namespace f4m_142130950
