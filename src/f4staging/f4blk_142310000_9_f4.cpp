// src/f4staging/f4blk_142310000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x142319a10
namespace f4m_142319a10 {
extern "C" void* DAT_142eafc20[]; // src: PDB 1.10.155 Resource vftable
extern "C" void* DAT_142eea570[]; // src: PDB 1.10.155 ShapeBaseCharacterDef vftable

extern "C" void FUN_14210ec90(void* object); // src: PDB 1.10.155 Scaleform::RefCountImpl::Release

class MeshProvider_142319a10
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(); // src: PDB 1.10.155 MeshProvider slot 2
};

struct ShapeMeshProvider_142319a10
{
    void* unk00; // 0x00
    void* unk08; // 0x08
    MeshProvider_142319a10 meshProvider; // 0x10
};

struct ShapeMeshProviderPtr_142319a10
{
    ShapeMeshProvider_142319a10* pObject;

    ~ShapeMeshProviderPtr_142319a10()
    {
        if (pObject)
            pObject->meshProvider.Release();
    }
};

struct ShapeDataBase;

struct ShapeDataBasePtr_142319a10
{
    ShapeDataBase* pObject;

    ~ShapeDataBasePtr_142319a10()
    {
        if (pObject)
            FUN_14210ec90(pObject);
    }
};

struct Resource_142319a10
{
    void** vftable; // 0x00
    uint64_t refCount; // 0x08
    void* pLib; // 0x10
    uint64_t id; // 0x18

    ~Resource_142319a10()
    {
        vftable = DAT_142eafc20;
    }
};

struct ShapeBaseCharacterDef_142319a10 : Resource_142319a10
{
    ShapeMeshProviderPtr_142319a10 pShapeMeshProvider; // 0x20

    ~ShapeBaseCharacterDef_142319a10()
    {
        vftable = DAT_142eea570;
    }
};

struct SwfShapeCharacterDef_142319a10 : ShapeBaseCharacterDef_142319a10
{
    ShapeDataBasePtr_142319a10 pShape; // 0x28

    ~SwfShapeCharacterDef_142319a10()
    {
    }
};

void FUN_142319a10(SwfShapeCharacterDef_142319a10* object)
{
    object->~SwfShapeCharacterDef_142319a10();
}
}   // namespace f4m_142319a10

// @f4 0x142319c20
namespace f4m_142319c20 {
// src: reasoned name unknown; kept as the placeholder.

extern const void* DAT_142eea570[];
extern const void* DAT_142eafc20[];

// The engine-wide memory heap interface.
class MemoryHeap142319c20 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11();
    virtual void Free(void* apMemory);
};

extern MemoryHeap142319c20* DAT_146577eb0;

// The reference-counted part of the shape data.
class RefCounted142319c20 {
public:
    virtual void V00();
    virtual void AddRef();
    virtual void Release();
};

// Shape data: its reference count lives in a base at +0x10.
struct ShapeData142319c20 {
    uint8_t unk00[0x10];
    RefCounted142319c20 refCount;
};

void FUN_14210ec90(void* apMesh);

// Holds a reference to the shape data.
struct ShapePtr142319c20 {
    ShapeData142319c20* pObject;
    ~ShapePtr142319c20()
    {
        if (pObject)
            pObject->refCount.Release();
    }
};

// The resource base: restores its vtable when destroyed.
struct Resource142319c20 {
    const void* vtbl;
    ~Resource142319c20() { vtbl = DAT_142eafc20; }
};

// The shape character base: owns the shape data.
struct ShapeBase142319c20 : Resource142319c20 {
    uint8_t unk08[0x20 - 0x08];
    ShapePtr142319c20 pShape;
    ~ShapeBase142319c20() { vtbl = DAT_142eea570; }
};

// A shape character with a cached mesh provider.
struct Shape142319c20 : ShapeBase142319c20 {
    void* pMesh;
    ~Shape142319c20()
    {
        if (pMesh)
            FUN_14210ec90(pMesh);
    }

    void* FUN_142319c20(unsigned int auiFlags);
};

// Destroys the shape character and frees it when asked.
void* Shape142319c20::FUN_142319c20(unsigned int auiFlags)
{
    this->~Shape142319c20();
    if (auiFlags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_142319c20

// @f4 0x142319ce0
namespace f4m_142319ce0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ShapeSwf.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ResourceCount (GFx/GFx_ResourceHandle.h:222), pResources (GFx/GFx_ResourceHandle.h:223), Frozen (GFx/GFx_ResourceHandle.h:232).
// src: PC_PDB_2019 0x142319ce0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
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
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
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
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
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
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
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
class ResourceKey
{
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
    void        AddRef();
    void        Release();
    virtual ~Resource();
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x0080,
        RT_None             = 0,
        RT_Image,
        RT_Font,
        RT_MovieDef,
        RT_SoundSample,
        RT_MovieDataDef     = RT_CharacterDef_Bit | 0,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,
        RT_VideoDef,
        RT_TypeCode_Mask    = 0xFF00,
        RT_TypeCode_Shift   = 8
    };
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    inline ResourceType    GetResourceType() const
    {
        return (ResourceType)
            ((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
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
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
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
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
struct ImageFillMode
{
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
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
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
class ResourceBinding;
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
private:
    const UByte*    Paths;
    UByte           Flags;
};
class ConstShapeWithStyles : public ShapeDataBase
{
public:
    virtual void    BindResourcesInStyles(const GFx::ResourceBinding& resourceBinding);
private:
    UByte*                  Styles;
    unsigned                FillStylesNum;
    unsigned                StrokeStylesNum;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
};
class ResourceBinding
{
private:
    MemoryHeap*                     pHeap;
    volatile unsigned               ResourceCount;
    ResourceBindData* volatile      pResources;
    mutable Lock                    ResourceLock;
    volatile bool                   Frozen;
public:
    void            GetResourceData_Locked(ResourceBindData *pdata, unsigned index) const;
    inline void     GetResourceData(ResourceBindData *pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
};
}}
namespace Scaleform { namespace GFx {
class ImageResource : public Resource
{
protected:
    Render::ImageBase*  pImage;
public:
    inline Render::ImageBase*  GetImage()
    {
        return pImage;
    }
};
}}
namespace Scaleform { namespace GFx {
void    ConstShapeWithStyles::BindResourcesInStyles(const GFx::ResourceBinding& resourceBinding)
{
    FillStyleType* fillStyles = (FillStyleType*)Styles;
    ResourceBindData rdata;
    for (unsigned i = 0; i < FillStylesNum; ++i)
    {
        if (fillStyles[i].pFill && fillStyles[i].pFill->BindIndex != ~0u)
        {
            resourceBinding.GetResourceData(&rdata, fillStyles[i].pFill->BindIndex);
            if (rdata.pResource.GetPtr() && rdata.pResource->GetResourceType() == Resource::RT_Image)
            {
                ImageResource* imgRes       = static_cast<ImageResource*>(rdata.pResource.GetPtr());
                fillStyles[i].pFill->pImage = static_cast<Image*>(imgRes->GetImage());
                fillStyles[i].pFill->BindIndex = ~0u;
            }
            else
            {
                fillStyles[i].pFill = 0;
                fillStyles[i].Color = 0xFFA7DD39;
            }
        }
    }
    StrokeStyleType* strokeStyles = (StrokeStyleType*)(fillStyles + FillStylesNum);
    for (UPInt i = 0; i < StrokeStylesNum; ++i)
    {
        if (strokeStyles[i].pFill && strokeStyles[i].pFill->BindIndex != ~0u)
        {
            resourceBinding.GetResourceData(&rdata, strokeStyles[i].pFill->BindIndex);
            if (rdata.pResource.GetPtr() && rdata.pResource->GetResourceType() == Resource::RT_Image)
            {
                ImageResource* imgRes           = static_cast<ImageResource*>(rdata.pResource.GetPtr());
                strokeStyles[i].pFill->pImage   = static_cast<Image*>(imgRes->GetImage());
                strokeStyles[i].pFill->BindIndex = ~0u;
            }
            else
            {
                strokeStyles[i].pFill = 0;
                strokeStyles[i].Color = 0xFFA7DD39;
            }
        }
    }
}
}}
}   // namespace f4m_142319ce0
