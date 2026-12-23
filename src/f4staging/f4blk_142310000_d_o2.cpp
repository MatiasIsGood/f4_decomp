// src/f4staging/f4blk_142310000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14231d210
namespace f4m_14231d210 {
namespace Scaleform {
namespace Render {

enum ShapePathType {
    Shape_EndShape = 0,
    Shape_NewPath = 1,
    Shape_NewLayer = 2,
    Shape_NewLayerQuad = 3
};

struct ShapePosInfo {
    unsigned int Pos;           // 0x00
    int StartX;                 // 0x04
    int StartY;                 // 0x08
    int LastX;                  // 0x0c
    int LastY;                  // 0x10
    unsigned int FillBase;      // 0x14
    unsigned int StrokeBase;    // 0x18
    unsigned int NumFillBits;   // 0x1c
    unsigned int NumStrokeBits; // 0x20
    unsigned int Fill0;         // 0x24
    unsigned int Fill1;         // 0x28
    unsigned int Stroke;        // 0x2c
    float Sfactor;              // 0x30
    bool Initialized;           // 0x34
};

} // namespace Render

namespace GFx {

class SwfShapeDecoder {
public:
    Render::ShapePathType ReadNonEdgeRec(Render::ShapePathType retVal);

    const unsigned char* pData;       // 0x00
    unsigned __int64 DataSize;        // 0x08
    unsigned __int64 CurByteIndex;    // 0x10
    unsigned int CurBitIndex;         // 0x18
    unsigned int pad;                 // 0x1c
    Render::ShapePosInfo* Pos;        // 0x20
};

} // namespace GFx
} // namespace Scaleform

extern "C" {
extern const float DAT_142c54428;
extern const float DAT_142c48d60;
void* FUN_142319380(void* decoder, Scaleform::Render::ShapePosInfo* pos,
                    const unsigned char* paths, float sfactor);
}

namespace Scaleform {
namespace GFx {

class ShapeDataBase {
public:
    virtual Render::ShapePathType ReadPathInfo(Render::ShapePosInfo* pos,
                                               float* coord, unsigned int* styles) const;
private:
    char pad0[8];
    const unsigned char* Paths;
    unsigned char Flags;
    char pad1[7];
};

// src: PC_PDB_2019 0x14231d210
Render::ShapePathType ShapeDataBase::ReadPathInfo(Render::ShapePosInfo* pos,
                                                  float* coord, unsigned int* styles) const
{
    float sfactor = (Flags & 2) ? DAT_142c54428 : DAT_142c48d60;
    SwfShapeDecoder decoder;
    FUN_142319380(&decoder, pos, Paths, sfactor);

    Render::ShapePathType retVal = Render::Shape_NewPath;
    while (retVal != Render::Shape_EndShape &&
           !(decoder.pData[decoder.CurByteIndex] & (1 << (7 - decoder.CurBitIndex))))
    {
        retVal = decoder.ReadNonEdgeRec(retVal);
    }
    if (retVal != Render::Shape_EndShape)
    {
        styles[0] = pos->Fill0;
        styles[1] = pos->Fill1;
        styles[2] = pos->Stroke;
        coord[0] = float(pos->LastX * pos->Sfactor);
        coord[1] = float(pos->LastY * pos->Sfactor);
    }
    decoder.Pos->Pos = (unsigned(decoder.CurByteIndex) << 11) |
                       ((decoder.Pos->NumFillBits & 0xF) << 7) |
                       ((decoder.Pos->NumStrokeBits & 0xF) << 3) |
                       (decoder.CurBitIndex & 7);
    return retVal;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14231d210

// @f4 0x14231d320
namespace f4m_14231d320 {
namespace Scaleform
{
    namespace GFx
    {
        class LoadProcess;

        class Stream
        {
        public:
            char pad00[0x29];
            uint8_t UnusedBits;             // 0x29
            char pad2a[0x4c - 0x2a];
            unsigned Pos;                       // 0x4c
            int DataSize;                  // 0x50
            char pad54[0x60 - 0x54];
            uint8_t* pBuffer;               // 0x60
            char pad68[0x3c8 - 0x68];

            int16_t ReadS16()
            {
                UnusedBits = 0;
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                uint16_t value = (uint16_t)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return (int16_t)value;
            }

        private:
            bool PopulateBuffer(int needBytes);
        };

        class LoadProcess
        {
        public:
            char pad00[0x50];
            Stream ProcessInfo;             // 0x50
            Stream* pAltStream;             // 0x418

            short ReadS16();
        };

        // src: PC_PDB_2019 0x14231d320
        short LoadProcess::ReadS16()
        {
            Stream* s = pAltStream ? pAltStream : &ProcessInfo;
            return s->ReadS16();
        }
    }
}
}   // namespace f4m_14231d320

// @f4 0x14231d380
namespace f4m_14231d380 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ShapeSwf.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14231d380
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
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
struct AllocInfo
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C *pobj);
    inline ~Ptr();
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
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
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    inline UInt32          ToColor32       () const                 ;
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
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i=0; i< count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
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
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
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
template<class C>
class FixedSizeHash
{
};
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
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
};
template<class C, class HashF>
class HashsetNodeEntry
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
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
namespace Scaleform { namespace GFx {
class ResourceId
{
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
namespace Scaleform {
enum LogMessageType
{
    LogMessage_Text    = 0x00000,
    LogMessage_Warning = 0x20000,
    LogMessage_Error   = 0x30000,
    LogMessage_Assert  = 0x40000,
    LogMessage_Report  = 0x50000,
    LogMessage_Mask    = 0xF0000
};
enum LogChannel
{
    LogChannel_General  = 0x1000,
    LogChannel_Debug    = 0x2000,
    LogChannel_Render   = 0x3000,
    LogChannel_Script   = 0x4000,
    LogChannel_Parse    = 0x5000,
    LogChannel_Action   = 0x6000,
    LogChannel_Memory   = 0x7000,
    LogChannel_Performance  = 0x8000,
    LogChannel_Mask     = 0xF000,
};
class LogMessageId
{
};
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
    class File;
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
struct ImageFillMode
{
};
}}
namespace Scaleform { namespace Render {
class GradientRecord
{
public:
    Color   ColorV;
};
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
public:
    UInt16          GetRecordCount() const      ;
    GradientRecord& At(unsigned index);
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
    Matrix2F            ImageMatrix;
    ImageFillMode       FillMode;
    unsigned            BindIndex;
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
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
typedef Array<FillStyleType, StatMD_ShapeData_Mem> FillStyleArrayTemp;
typedef Array<StrokeStyleType, StatMD_ShapeData_Mem> StrokeStyleArrayTemp;
enum
{
    Default_MiterSize = 3
};
class ShapeDataBase : public ShapeDataInterface
{
    friend class ShapeSwfReader;
public:
    enum
    {
        Flags_TexturedFill       = 1,
        Flags_Sfactor20          = 2,
        Flags_NeedsResolving     = 4,
        Flags_NonZeroFill        = 8,
        Flags_ValidBounds        = 0x10,
        Flags_StylesSupport      = 0x40,
        Flags_S9GSupport         = 0x80
    };
private:
    const UByte*    Paths;
    UByte           Flags;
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
public:
    inline void LogParse(const char* pfmt, ...) const ;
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
    inline UByte   ReadU8();
    inline UInt16  ReadU16();
    inline int   Tell();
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
    inline bool  EnsureBufferSize1();
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
    bool            PopulateBuffer1();
};
bool    Stream::EnsureBufferSize1()
{
    Align();
    if (((int)DataSize-(int)Pos) < 1)
        return PopulateBuffer1();
    return true;
}
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UByte       Stream::ReadU8()
{
    EnsureBufferSize1();
    return pBuffer[Pos++];
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
}
int         Stream::Tell()
{
    return FilePos - DataSize + Pos;
}
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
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
class MovieDef : public Resource, public StateBag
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
namespace Scaleform {
namespace GFx {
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
    protected:
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
    };
};
}}
namespace Scaleform {
namespace GFx {
struct TempBindData : public NewOverrideBase<Stat_Default_Mem>
{
};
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
    inline UInt8    ReadU8()                { return GetStream()->ReadU8(); }
    inline UInt16   ReadU16()               { return GetStream()->ReadU16(); }
    inline void     AlignStream()           { return GetStream()->Align(); }
    inline int      Tell()                  { return GetStream()->Tell();  }
    void            ReadRgbaTag(Color *pc, TagType tagType);
};
}}
namespace Scaleform { namespace GFx {
class FillStyleSwfReader
{
public:
    FillStyleSwfReader(FillStyleType& fillStyle) ;
    void    Read(LoadProcess* p, TagType tagType);
};
class StrokeStyleSwfReader
{
    enum Style
    {
        LineFlag_StrokeHinting  = 0x0001,
        LineScaling_Normal      = 0x0000,
        LineScaling_Horizontal  = 0x0002,
        LineScaling_Vertical    = 0x0004,
        LineScaling_None        = 0x0006,
        LineScaling_Mask        = 0x0006,
        LineFlag_ComplexFill    = 0x0008,
        LineJoin_Round          = 0x0000,
        LineJoin_Bevel          = 0x0010,
        LineJoin_Miter          = 0x0020,
        LineJoin_Mask           = 0x0030,
        LineCap_Round           = 0x0000,
        LineCap_None            = 0x0040,
        LineCap_Square          = 0x0080,
        LineCap_Mask            = 0x00C0,
        LineEndCap_Round        = 0x0000,
        LineEndCap_None         = 0x0100,
        LineEndCap_Square       = 0x0200,
        LineEndCap_Mask         = 0x0300,
        LineEndCap_ShiftToCap   = 2
    };
    StrokeStyleType& StrokeStyle;
public:
    StrokeStyleSwfReader(StrokeStyleType& strokeStyle) : StrokeStyle(strokeStyle) {}
    bool HasTextureFill() const { return StrokeStyle.pFill && (StrokeStyle.pFill->pImage || StrokeStyle.pFill->BindIndex != ~0u); }
    bool NeedsResolving() const { return StrokeStyle.pFill && StrokeStyle.pFill->BindIndex != ~0u; }
    static unsigned ConvertSwfLineStyles(unsigned swfLineStyle);
    void    Read(LoadProcess* p, TagType tagType)
    {
        unsigned width = p->ReadU16();
        float miterSize = Default_MiterSize;
        UInt16 styleFlags = 0;
        if (tagType == Tag_DefineShape4)
        {
            styleFlags = p->ReadU16();
            if (styleFlags & LineJoin_Miter)
            {
                miterSize = (float)(p->ReadU16()) / 256.0f;
            }
        }
        unsigned flags = ConvertSwfLineStyles(styleFlags);
        if (flags & StrokeFlag_ComplexFill)
        {
            FillStyleType      fs;
            FillStyleSwfReader fsr(fs);
            fsr.Read(p, tagType);
            StrokeStyle.Color = fs.Color;
            StrokeStyle.Miter = miterSize;
            StrokeStyle.Width = (float)width;
            StrokeStyle.pFill = fs.pFill;
            if (!fs.pFill)
                StrokeStyle.Color = fs.Color;
            else if (fs.pFill->pGradient)
            {
                GradientData *pgdata = fs.pFill->pGradient;
                if (pgdata && pgdata->GetRecordCount() > 0)
                    StrokeStyle.Color = pgdata->At(0).ColorV.ToColor32();
            }
        }
        else
        {
            Color color;
            p->ReadRgbaTag(&color, tagType);
            StrokeStyle.Color = color.ToColor32();
            StrokeStyle.Miter = miterSize;
            StrokeStyle.pFill = 0;
            StrokeStyle.Width = (float)width;
        }
        StrokeStyle.Units = 0.05f;
        StrokeStyle.Flags = flags;
    }
};
class ShapeSwfReader
{
    ShapeDataBase&       Shape;
    PathAllocator*       pAllocator;
    FillStyleArrayTemp   FillStyles;
    StrokeStyleArrayTemp StrokeStyles;
private:
    int ReadStrokeStyles(LoadProcess* p, TagType tagType);
};
int    ShapeSwfReader::ReadStrokeStyles(LoadProcess* p, TagType tagType)
{
    unsigned lineStyleCount = p->ReadU8();
    p->LogParse("  GFx_ReadStrokeStyles: count = %d\n", lineStyleCount);
    if (lineStyleCount == 0xFF)
    {
        lineStyleCount = p->ReadU16();
        p->LogParse("  GFx_ReadStrokeStyles: count2 = %d\n", lineStyleCount);
    }
    int off = p->Tell();
    unsigned baseIndex = (unsigned)StrokeStyles.GetSize();
    StrokeStyles.Resize(baseIndex + lineStyleCount);
    for (unsigned i = 0; i < lineStyleCount; i++)
    {
        p->AlignStream();
        StrokeStyleSwfReader sr(StrokeStyles[baseIndex + i]);
        sr.Read(p, tagType);
        if (sr.HasTextureFill())
            Shape.Flags |= ShapeDataBase::Flags_TexturedFill;
        if (sr.NeedsResolving())
            Shape.Flags |= ShapeDataBase::Flags_NeedsResolving;
    }
    return off;
}
}}
}   // namespace f4m_14231d380

// @f4 0x14231d8b0
namespace f4m_14231d8b0 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct FillStyleType { char data[16]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14231d8b0
	template <>
	void ArrayDataBase<Render::FillStyleType, AllocatorGH<Render::FillStyleType, 259>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::FillStyleType, 259>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::FillStyleType*)AllocatorGH<Render::FillStyleType, 259>::Realloc(Data, sizeof(Render::FillStyleType) * newCapacity);
			else
				Data = (Render::FillStyleType*)AllocatorGH<Render::FillStyleType, 259>::Alloc(pheapAddr, sizeof(Render::FillStyleType) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_14231d8b0

// @f4 0x14231d950
namespace f4m_14231d950 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { struct StrokeStyleType { char data[40]; }; }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14231d950
	template <>
	void ArrayDataBase<Render::StrokeStyleType, AllocatorGH<Render::StrokeStyleType, 259>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::StrokeStyleType, 259>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::StrokeStyleType*)AllocatorGH<Render::StrokeStyleType, 259>::Realloc(Data, sizeof(Render::StrokeStyleType) * newCapacity);
			else
				Data = (Render::StrokeStyleType*)AllocatorGH<Render::StrokeStyleType, 259>::Alloc(pheapAddr, sizeof(Render::StrokeStyleType) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_14231d950

// @f4 0x14231d9f0
namespace f4m_14231d9f0 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    Element* elements;
    uint64_t count;
};

extern "C" void FUN_14231dbb0(Object* object, Object* other, uint64_t count);

void FUN_14231d9f0(Object* object, uint64_t count)
{
    uint64_t oldCount = object->count;
    FUN_14231dbb0(object, object, count);
    if (count > oldCount)
    {
        Element* element = object->elements + oldCount;
        uint64_t remaining = count - oldCount;
        while (remaining != 0)
        {
            if (element)
                element->unknown008 = 0;
            ++element;
            --remaining;
        }
    }
}
}   // namespace f4m_14231d9f0

// @f4 0x14231da60
namespace f4m_14231da60 {
struct Element
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
};

struct ElementArray
{
    Element* elements;
    uint64_t count;
};

void FUN_14231dc70(ElementArray* array, ElementArray* other, uint64_t count);

void FUN_14231da60(ElementArray* array, uint64_t count)
{
    uint64_t oldCount = array->count;
    FUN_14231dc70(array, array, count);
    if (count <= oldCount)
        return;
    Element* element = array->elements + oldCount;
    uint64_t remaining = count - oldCount;
    while (remaining != 0)
    {
        if (element)
        {
            element->unknown018 = 0;
            element->unknown020 = 0;
        }
        ++element;
        --remaining;
    }
}
}   // namespace f4m_14231da60

// @f4 0x14231dad0
namespace f4m_14231dad0 {
// Sixteen-byte array element; construction clears its second field.
struct PairEntry
{
    uint64_t key;
    void* value;  // 0x08

    PairEntry() : value(0) {}
};

struct PairArrayData;

void FUN_14231dbb0(PairArrayData* array, const void* heapAddress, size_t newSize);

// Constructs count default entries at items.
inline void ConstructEntries(PairEntry* items, size_t count)
{
    for (size_t i = 0; i < count; ++i)
        new (&items[i]) PairEntry;
}

// Scaleform-style array storage: data, size, policy.
struct PairArrayData
{
    PairEntry* data;  // 0x00
    size_t size;      // 0x08

    void FUN_14231dad0(size_t newSize);
};

// Resizes the storage and default-constructs any entries added at the end.
void PairArrayData::FUN_14231dad0(size_t newSize)
{
    size_t oldSize = size;
    FUN_14231dbb0(this, this, newSize);
    if (newSize > oldSize)
        ConstructEntries(data + oldSize, newSize - oldSize);
}
}   // namespace f4m_14231dad0

// @f4 0x14231db40
namespace f4m_14231db40 {
struct EntryResource;

struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t flags;
    EntryResource* name;
    EntryResource* payload;

    Entry() : name(0), payload(0) {}
};

struct EntryArray
{
    Entry* entries;
    size_t count;
    size_t capacity;
};

void FUN_14231dc70(EntryArray* array, EntryArray* allocator, size_t count);

void FUN_14231db40(EntryArray* array, size_t count)
{
    const size_t oldCount = array->count;
    FUN_14231dc70(array, array, count);
    if (count > oldCount)
    {
        Entry* entry = &array->entries[oldCount];
        for (size_t remaining = count - oldCount; remaining; --remaining, ++entry)
            new (entry) Entry;
    }
}
}   // namespace f4m_14231db40

// @f4 0x14231dbb0
namespace f4m_14231dbb0 {
void FUN_14210ec90(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template<class T, int N> struct AllocatorGH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace Render {
struct FillStyleType
{
    ~FillStyleType()
    {
        if (pFill)
            FUN_14210ec90(pFill);
    }
    uint64_t Type;
    void* pFill;
};
}

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x14231dbb0
template<>
void ArrayDataBase<Render::FillStyleType, AllocatorGH<Render::FillStyleType, 259>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    uint64_t oldSize = Size;
    if (newSize < oldSize)
    {
        uint64_t count = oldSize - newSize;
        Render::FillStyleType* p = Data + newSize - 1 + count;
        while (count != 0)
        {
            p->~FillStyleType();
            --p;
            --count;
        }
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_14231dbb0

// @f4 0x14231dd50
namespace f4m_14231dd50 {
// FUN_14231dd50: calls virtual function 14 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner_14231dd50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();  // 70
};

struct Object_14231dd50 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner_14231dd50* inner;  // 28

    void FUN_14231dd50();
};

void Object_14231dd50::FUN_14231dd50()
{
    inner->Unk0E();
}
}   // namespace f4m_14231dd50

// @f4 0x14231df80
namespace f4m_14231df80 {
// src: PC_PDB_2019 0x14231df80
// Scaleform/GFx/GFx_ShapeSwf.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

// FixedSizeHash<unsigned int>::operator() was folded into FixedSizeHash<ShapeMeshProvider*>::operator() (0x1421f55a0).
Scaleform::UPInt FUN_1421f55a0(const void* pHash, const void* pData);

template <>
inline Scaleform::UPInt Scaleform::FixedSizeHash<unsigned int>::operator()(const unsigned int& data) const
{
    return FUN_1421f55a0(this, &data);
}

typedef Scaleform::HashSetBase<unsigned int, Scaleform::FixedSizeHash<unsigned int>, Scaleform::FixedSizeHash<unsigned int>, Scaleform::AllocatorLH<unsigned int, 2>,
                               Scaleform::HashsetCachedEntry<unsigned int, Scaleform::FixedSizeHash<unsigned int> > > HashSetUInt;

template <>
void HashSetUInt::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_14231df80
