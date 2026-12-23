// src/f4staging/f4blk_142130000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142133190
namespace f4m_142133190 {
// src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap
namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* DAT_146577eb0;

extern const char DAT_142ebb168[];  // "  Scene and Frame Label Data, numscenes = %d\n"
extern const char DAT_142ebb198[];  // "   Scene[%d] = { %d, \"%s\" }\n"
extern const char DAT_142ebb1b8[];  // "  frameLabelCount = %d\n"
extern const char DAT_142ebb1d0[];  // "   Label[%d] = { %d, \"%s\" }\n"

namespace Scaleform
{
class MemoryHeap;
struct String;
struct StringDH;

namespace GFx
{
struct Stream;
}
}

// Callees of this loader, by their addresses.
namespace Scaleform
{
namespace GFx
{
unsigned int FUN_1422fbfa0(Stream* pStream);                  // Stream::ReadVU32
bool FUN_1422fb790(Stream* pStream, Scaleform::String* pStr);  // Stream::ReadString
void FUN_1421363f0(void* pLog, const char* pFormat, ...);      // LogBase<LoadProcess>::LogParse
void FUN_142123160(Scaleform::StringDH* pThis, Scaleform::MemoryHeap* pHeap);  // StringDH::StringDH
void FUN_1421247a0(Scaleform::StringDH* pThis, const Scaleform::String* pSrc,
                   Scaleform::MemoryHeap* pHeap);              // StringDH::CopyConstructHelper
}
}

namespace Scaleform
{

// src: PDB 1.10.155 Scaleform::MemoryHeap; Free() is vtable slot 12 (offset 0x60)
class MemoryHeap
{
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

// src: PDB 1.10.155 Scaleform::String::DataDesc
struct StringData
{
    unsigned __int64 Size;  // 0x00
    long RefCount;          // 0x08
    char Text[1];           // 0x0C
};

// src: PDB 1.10.155 Scaleform::String
struct String
{
    unsigned __int64 HeapTypeBits;  // 0x00, StringData pointer with heap flags in the low two bits

    const char* ToCStr() const
    {
        return ((const StringData*)(HeapTypeBits & ~(unsigned __int64)3))->Text;
    }
};

// src: PDB 1.10.155 Scaleform::StringDH
struct StringDH : String
{
    MemoryHeap* pHeap;  // 0x08

    explicit StringDH(MemoryHeap* heap);
    StringDH(MemoryHeap* heap, const String& src);
    StringDH(const StringDH& src);
    ~StringDH();

    MemoryHeap* GetHeap() const { return pHeap; }
};

}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{

// src: PDB 1.10.155 Scaleform::GFx::LogBase<Scaleform::GFx::LoadProcess>
template <class T>
struct LogBase
{
    void* __vftable;  // 0x00
};

// src: PDB 1.10.155 Scaleform::GFx::Stream (used through the stream methods only)
struct Stream
{
};

// src: PDB 1.10.155 Scaleform::GFx::SWFProcessInfo
struct SWFProcessInfo
{
    Stream Stream;          // 0x00
    char pad_0001[0x30F];   // 0x01
};

// src: PDB 1.10.155 Scaleform::GFx::MovieHeaderData
struct MovieHeaderData
{
    unsigned int FileLength;  // 0x00
    int Version;              // 0x04
    char pad_0008[0x1C];      // 0x08
    unsigned int FrameCount;  // 0x24
};

// src: PDB 1.10.155 Scaleform::AutoPtr<Scaleform::ArrayLH<Scaleform::GFx::MovieDataDef::SceneInfo,2,...> >
struct SceneArrayPtr
{
    void* pObject;  // 0x00
    bool Owner;     // 0x08
};

struct MovieDataDef
{
    // src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::FrameLabelInfo
    struct FrameLabelInfo
    {
        Scaleform::StringDH Name;  // 0x00
        unsigned int Number;       // 0x10

        FrameLabelInfo(Scaleform::MemoryHeap* heap, const Scaleform::String& name, unsigned int num)
            : Name(heap, name), Number(num) {}
    };

    // src: PDB 1.10.155 Scaleform::ArrayDataDH<Scaleform::GFx::MovieDataDef::FrameLabelInfo,2,...>
    struct LabelsArray
    {
        FrameLabelInfo* Data;           // 0x00
        unsigned __int64 Size;          // 0x08
        unsigned __int64 Capacity;      // 0x10
        Scaleform::MemoryHeap* pHeap;   // 0x18

        void PushBack(const FrameLabelInfo& val);
    };

    // src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::SceneInfo
    struct SceneInfo
    {
        Scaleform::StringDH Name;      // 0x00
        unsigned int Offset;           // 0x10
        unsigned int NumFrames;        // 0x14
        LabelsArray Labels;            // 0x18

        void AddFrameLabel(const Scaleform::String& n, unsigned int num)
        {
            Labels.PushBack(FrameLabelInfo(Name.GetHeap(), n, num));
        }
    };
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::LoadTaskData
struct LoadTaskData
{
    char pad_0000[0x38];              // 0x00
    Scaleform::MemoryHeap* pHeap;     // 0x38
    char pad_0040[0x10];              // 0x40
    MovieHeaderData Header;           // 0x50
    char pad_0078[0x188];             // 0x78
    SceneArrayPtr Scenes;             // 0x200

    Scaleform::MemoryHeap* GetLoadHeap() const { return pHeap; }
    bool HasScenes() const { return Scenes.pObject != nullptr; }
};

// src: PDB 1.10.155 Scaleform::GFx::LoadProcess
struct LoadProcess
{
    char pad_0000[0x20];             // 0x00, vftable and LoaderTask
    LogBase<LoadProcess> Log;        // 0x20
    unsigned int ParseFlags;         // 0x28
    char pad_002C[0x0C];             // 0x2C
    struct
    {
        LoadTaskData* pObject;       // 0x38
    } pLoadData;
    char pad_0040[0x10];             // 0x40
    SWFProcessInfo ProcessInfo;      // 0x50
    char pad_0360[0xB8];             // 0x360
    Stream* pAltStream;              // 0x418

    Scaleform::MemoryHeap* GetLoadHeap() const { return pLoadData.pObject->GetLoadHeap(); }
    bool HasScenes() const { return pLoadData.pObject->HasScenes(); }
    Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
    unsigned int GetTotalFrames() const { return pLoadData.pObject->Header.FrameCount; }
};

// src: PDB 1.10.155 Scaleform::GFx::TagInfo
struct TagInfo
{
    int TagType;        // 0x00
    int TagOffset;      // 0x04
    int TagLength;      // 0x08
    int TagDataOffset;  // 0x0C
};

}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
void FUN_142136e10(void* pArrayData, const void* pHeap, unsigned __int64 newSize);  // ResizeNoConstruct
void FUN_1421f65b0(LoadTaskData* pData, const Scaleform::String* pName,
                   unsigned int off);                                              // LoadTaskData::AddScene
MovieDataDef::SceneInfo* FUN_1421fb6e0(LoadTaskData* pData, unsigned __int64 index);  // LoadTaskData::GetScene
}
}

inline Scaleform::StringDH::StringDH(Scaleform::MemoryHeap* heap)
{
    Scaleform::GFx::FUN_142123160(this, heap);
}

inline Scaleform::StringDH::StringDH(Scaleform::MemoryHeap* heap, const Scaleform::String& src)
{
    Scaleform::GFx::FUN_1421247a0(this, &src, heap);
}

inline Scaleform::StringDH::StringDH(const Scaleform::StringDH& src)
{
    Scaleform::GFx::FUN_1421247a0(this, &src, src.pHeap);
}

inline Scaleform::StringDH::~StringDH()
{
    Scaleform::StringData* pData = (Scaleform::StringData*)(HeapTypeBits & ~(unsigned __int64)3);
    if (_InterlockedDecrement(&pData->RefCount) == 0)
        DAT_146577eb0->Free(pData);
}

inline void Scaleform::GFx::MovieDataDef::LabelsArray::PushBack(const FrameLabelInfo& val)
{
    FUN_142136e10(this, pHeap, Size + 1);
    FrameLabelInfo* pNew = &Data[Size - 1];
    if (pNew != nullptr)
        new (pNew) FrameLabelInfo(val);
}

namespace Scaleform
{
namespace GFx
{

// Loads the scene table and the frame labels of a SWF tag, then converts the scene
// frame offsets into frame counts.
// src: PC_PDB_2019 0x142133190
void GFx_DefineSceneAndFrameLabelData(LoadProcess* p, const TagInfo& tagInfo)
{
    if (p->HasScenes())  // not first call, ignore
        return;

    Stream* in = p->GetStream();
    unsigned int sceneCount = FUN_1422fbfa0(in);

    FUN_1421363f0((void*)&p->Log, DAT_142ebb168, sceneCount);

    for (unsigned int i = 0; i < sceneCount; ++i)
    {
        unsigned int off = FUN_1422fbfa0(in);
        StringDH name(p->GetLoadHeap());
        FUN_1422fb790(in, &name);

        FUN_1421363f0((void*)&p->Log, DAT_142ebb198, i, off, name.ToCStr());
        FUN_1421f65b0(p->pLoadData.pObject, &name, off);
    }
    unsigned int frameLabelCount = FUN_1422fbfa0(in);
    FUN_1421363f0((void*)&p->Log, DAT_142ebb1b8, frameLabelCount);

    unsigned int sceneIdx = 0;
    MovieDataDef::SceneInfo* curScene = FUN_1421fb6e0(p->pLoadData.pObject, sceneIdx);
    for (unsigned int i = 0; i < frameLabelCount; ++i)
    {
        unsigned int num = FUN_1422fbfa0(in);
        StringDH label(p->GetLoadHeap());
        FUN_1422fb790(in, &label);

        FUN_1421363f0((void*)&p->Log, DAT_142ebb1d0, i, num, label.ToCStr());

        // check if this frame within the current scene
        MovieDataDef::SceneInfo* nextScene;
        while ((nextScene = FUN_1421fb6e0(p->pLoadData.pObject, sceneIdx + 1)) != nullptr && num >= nextScene->Offset)
        {
            curScene->NumFrames = nextScene->Offset;
            curScene = nextScene;
            ++sceneIdx;
        }
        curScene->AddFrameLabel(label, num);
    }
    curScene->NumFrames = p->GetTotalFrames() - curScene->Offset;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142133190

// @f4 0x142133450
namespace f4m_142133450 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142133450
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
namespace Scaleform {
namespace GFx {
struct Scale9Grid : public NewOverrideBase<StatMD_CharDefs_Mem>
{
};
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
public:
    enum VerboseParseConstants
    {
        VerboseParseNone        = 0x00,
        VerboseParse            = 0x01,
        VerboseParseAction      = 0x02,
        VerboseParseShape       = 0x10,
        VerboseParseMorphShape  = 0x20,
        VerboseParseAllShapes   = VerboseParseShape | VerboseParseMorphShape,
        VerboseParseAll         = VerboseParse | VerboseParseAction | VerboseParseAllShapes
    };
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
    inline void LogParse(const char* pfmt, ...) const ;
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
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
class ResourceData
{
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
    void    LogTagBytes() { }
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
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace GFx {
class ButtonRecord
{
};
class ButtonActionBase : public RefCountBase<ButtonActionBase, StatMD_CharDefs_Mem>
{
};
class ButtonDef : public CharacterDef
{
protected:
    ArrayLH<ButtonRecord,StatMD_CharDefs_Mem>           ButtonRecords;
    ArrayLH<Ptr<ButtonActionBase>,StatMD_CharDefs_Mem>  ButtonActions;
    Scale9Grid*                                         pScale9Grid;
    bool                                                Menu;
public:
    ButtonDef();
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
    inline UInt32   ReadU32()               ;
    inline bool     IsVerboseParse() const              { return (ParseFlags & ParseControl::VerboseParse) != 0; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    inline void         AddResource(ResourceId rid, Resource* pres)
    {
        if (LoadState == LS_LoadingRoot)
            pLoadData->AddResource(rid, pres);
    }
};
}}
namespace Scaleform { namespace GFx {
void    __stdcall GFx_DefineBinaryData(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    p->LogError("Tag 'DefineBinaryData' (87) is not supported, potentially 'TLF text' fields are used. Switch to 'Classic Text'.");
    int characterId = p->ReadU16();
    p->LogParse("  DefineBinaryData: CharId = %d\n", characterId);
    p->ReadU32();
    if (p->IsVerboseParse())
    {
        p->GetStream()->LogTagBytes();
    }
    Ptr<ButtonDef> ch =
        *new(p->GetLoadHeap(),StatMD_CharDefs_Mem) ButtonDef;
    p->AddResource(ResourceId(characterId), ch);
}
}}
}   // namespace f4m_142133450

// @f4 0x142133770
namespace f4m_142133770 {
namespace Scaleform
{
    namespace GFx
    {
        class PlaceObjectTag
        {
        public:
            PlaceObjectTag();

            uint8_t m_pad[0x10];
        };

        class DataAllocator
        {
        public:
            void* Alloc(size_t size)
            {
                size = (size + 7) & ~static_cast<size_t>(7);
                if (size <= BytesLeft)
                {
                    void* p = pCurrent;
                    pCurrent += size;
                    BytesLeft -= size;
                    return p;
                }
                return OverflowAlloc(size);
            }

        private:
            void* OverflowAlloc(size_t bytes);

            uint8_t* pCurrent;
            size_t BytesLeft;
        };

        class LoadTaskData
        {
        public:
            uint8_t m_pad[0x10];
            DataAllocator TagDataAllocator;
        };

        class LoadProcess
        {
        public:
            template <class TagType>
            TagType* AllocTag(unsigned __int64 len);

            uint8_t m_pad[0x38];
            LoadTaskData* pLoadData;
        };
    }
}

// src: PC_PDB_2019 0x142133770
template <>
Scaleform::GFx::PlaceObjectTag* Scaleform::GFx::LoadProcess::AllocTag<Scaleform::GFx::PlaceObjectTag>(unsigned __int64 len)
{
    void* mem = pLoadData->TagDataAllocator.Alloc(sizeof(PlaceObjectTag) + len - 1);
    if (mem)
    {
        return new (mem) PlaceObjectTag();
    }
    return 0;
}
}   // namespace f4m_142133770

// @f4 0x142133900
namespace f4m_142133900 {
// src: PC_PDB_2019 0x142133900 (function name, parameter name)
// src: PDB 1.10.155 (class, member and layout of the stand-in types)
namespace Scaleform
{
    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    // src: PDB 1.10.155 (class templates, the volatile member Value; the pointer is atomic in the library)
    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        volatile T Value;
    };

    template <class T>
    class AtomicPtr : public AtomicValueBase<T*>
    {
    public:
        AtomicPtr() : AtomicValueBase<T*>() { this->Value = 0; }
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0), Policy(0) {}

        T* Data;
        size_t Size;
        size_t Policy;
    };

    namespace GFx
    {
        class ImportData
        {
        public:
            struct Symbol;

            ImportData() : Frame(0), ImportIndex(0) {}

            ArrayLH<Symbol> Imports;
            StringLH SourceUrl;
            unsigned int Frame;
            unsigned int ImportIndex;
            AtomicPtr<ImportData> pNext;
        };
    }

    template <class T>
    T* Construct(void* p);

    // The target is an explicit specialization of the placement-construct function template.
    template <>
    GFx::ImportData* Construct<GFx::ImportData>(void* p)
    {
        return p ? ::new(p) GFx::ImportData : 0;
    }
}
}   // namespace f4m_142133900
