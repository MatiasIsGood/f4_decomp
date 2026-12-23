// src/f4staging/f4blk_142260000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x142266080
namespace f4m_142266080 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x142266080
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->FUN_14210ec90();
        pObject = &src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
};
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
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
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
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    ArrayDataDH(MemoryHeap* heap)
        : BaseType(), pHeap(heap) { }
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    ArrayBase()
        : Data() {}
    ArrayBase(MemoryHeap* heap)
        : Data(heap) {}
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >     BaseType;
    ArrayDH(MemoryHeap* heap) : BaseType(heap) {}
};
}
namespace Scaleform {
class String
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
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetReadOnlyDataBase() const;
};
class EntryData
{
public:
    virtual void        Destroy()                            = 0;
protected:
    UInt16      Type;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
    MemoryHeap* GetHeap() const { return pHeap; }
private:
    MemoryHeap*       pHeap;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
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
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
    };
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    struct ArrayData
    {
        int    RefCount;
        UPInt           Size;
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void        Remove(UPInt index, UPInt count);
    UPInt       GetSize() const
    {
        return GetReadOnlyData()->Children.GetSize();
    }
};
}}
namespace Scaleform { namespace Render {
struct PathDataPackerTypes
{
};
template<class ContainerType> class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data);
private:
    const ContainerType*    Data;
};
template<class ContainerType>
PathDataDecoder<ContainerType>::PathDataDecoder(const ContainerType& data) :
    Data(&data)
{
}
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ImageCreator;
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPackedDecoder
{
public:
    ShapeDataPackedDecoder(const ContainerType* c, float multiplier) :
        Decoder(*c), OneOverMultiplier(1.0f / multiplier) {}
private:
    PathDataDecoder<ContainerType> Decoder;
    float OneOverMultiplier;
};
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
public:
    ShapeDataPacked(ContainerType* c, unsigned startingPos, float multiplier) :
        pContainer(c), Decoder(c, multiplier), StartingPos(startingPos), Multiplier(multiplier)
    {}
private:
    ContainerType*                          pContainer;
    ShapeDataPackedDecoder<ContainerType>   Decoder;
    unsigned                                StartingPos;
    float                                   Multiplier;
    ArrayLH<FillStyleType>                  FillStyles;
    ArrayLH<StrokeStyleType>                StrokeStyles;
};
}}
namespace Scaleform { namespace GFx {
class DrawingContext : public RefCountBaseNTS<DrawingContext, StatMV_MovieClip_Mem>, public ListNode<DrawingContext>
{
public:
    typedef Render::FillStyleType       FillStyle;
    typedef Render::StrokeStyleType     LineStyle;
    typedef ArrayDH<UByte>              ContainerType;
    typedef Render::ShapeDataPacked<ContainerType> BaseShapeType;
protected:
    class PackedShape : public BaseShapeType
    {
    public:
        PackedShape(MemoryHeap* pHeap)
            : BaseShapeType(getContainerPtr(), 0, 1.0f), Container(pHeap) {}
    private:
        ContainerType* getContainerPtr() { return &Container; }
        ContainerType   Container;
    };
public:
    void    Clear();
protected:
    MemoryHeap*                     GetHeap() const { return RenContext.GetHeap(); }
protected:
    Ptr<TreeContainer>          pTreeContainer;
    Render::Context&            RenContext;
    Ptr<ImageCreator>           ImgCreator;
    Ptr<PackedShape>            Shapes;
    FillStyle                   mFillStyle;
    LineStyle                   mLineStyle;
    unsigned                    StrokeStyle;
    unsigned                    FillStyle0, FillStyle1;
    ShapePosInfo                PosInfo;
    float                       Ex, Ey;
    float                       StX, StY;
    enum
    {
        State_NewShapeFlag   = 0x01,
        State_FreshLineStyle = 0x02,
        State_FreshFillStyle = 0x04,
        State_NeedEndPath    = 0x08,
        State_NeedClosePath  = 0x10,
        State_Dirty          = 0x80
    };
    UByte                       States;
};
}}
namespace Scaleform { namespace GFx {
void DrawingContext::Clear()
{
    Shapes = *new(GetHeap()) PackedShape(GetHeap());
    States = 0;
    States |= State_NewShapeFlag;
    Ex = Ey = 0;
    StX = StY = float(1.175494351e-38F);
    FillStyle0 = FillStyle1 = StrokeStyle = 0;
    pTreeContainer->Remove(0, pTreeContainer->GetSize());
    States |= State_Dirty;
}
}}
}   // namespace f4m_142266080

// @f4 0x142266710
namespace f4m_142266710 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x44];
    unsigned char m84; // +0x84
    uint8_t pad85[0x37];
    float mbc; // +0xbc
    float mc0; // +0xc0
    uint8_t padc4[0x8];
    unsigned char mcc; // +0xcc
};

void FUN_142267000(Object*, float, float);
void FUN_1422671f0(void*, void*, float, float, float, float);

void FUN_142266710(Object* apArg1, float apArg2, float apArg3, float apArg4, float apArg5)
{
    if ((apArg1->mcc & 8) == 0)
    {
        FUN_142267000(apArg1, apArg1->mbc, apArg1->mc0);
    }
    FUN_1422671f0(apArg1->m38, &apArg1->m84, apArg2, apArg3, apArg4, apArg5);
    apArg1->mcc &= -3;
    apArg1->mbc = apArg4;
    apArg1->mc0 = apArg5;
    apArg1->mcc |= -0x80;
}
}   // namespace f4m_142266710

// @f4 0x142266990
namespace f4m_142266990 {
// Minimal stand-in for the DrawingContext layout (pack.json pdb.types).
namespace Scaleform {
namespace Render {
struct TreeContainer {};
struct ContextImpl {
    struct Context {};
};
struct ImageCreator {};
struct FillStyleType { unsigned char reserved[16]; };
struct StrokeStyleType { unsigned char reserved[40]; };
struct ShapePosInfo { unsigned char reserved[56]; };
} // namespace Render

namespace GFx {

class DrawingContext {
    unsigned char base_[32];                       // RefCountBaseNTS + ListNode bases
    Scaleform::Render::TreeContainer* pTreeContainer_;   // +0x20
    Scaleform::Render::ContextImpl::Context& RenContext_; // +0x28
    Scaleform::Render::ImageCreator* ImgCreator_;   // +0x30
    void* Shapes_;                                 // +0x38
    Scaleform::Render::FillStyleType mFillStyle_;   // +0x40
    Scaleform::Render::StrokeStyleType mLineStyle_; // +0x50
    unsigned int StrokeStyle_;                     // +0x78
    unsigned int FillStyle0_;                      // +0x7c
    unsigned int FillStyle1_;                      // +0x80
    Scaleform::Render::ShapePosInfo PosInfo_;      // +0x84

public:
    float Ex;                                      // +0xbc
    float Ey;                                      // +0xc0
    float StX;                                     // +0xc4
    float StY;                                     // +0xc8
    unsigned char States;                          // +0xcc

    void LineTo(float x, float y);                 // 0x142266e00
    void EndFill();
};

// src: PC_PDB_2019 0x142266990
void DrawingContext::EndFill()
{
    if (States & 0x10u)
    {
        States &= (unsigned char)~0x10u;
        if (Ex != StX || Ey != StY)
            LineTo(StX, StY);
    }
    StY = FLT_MIN;
    StX = FLT_MIN;
    FillStyle0_ = 0;
    FillStyle1_ = 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142266990

// @f4 0x142266a10
namespace f4m_142266a10 {
namespace Scaleform {

struct ArrayDefaultPolicy {
};

template <class T, int N, class P>
class ArrayDH {
    char mData[8];
};

namespace Render {

struct ShapeDataInterface {
    char mPad[16];
};

template <class C>
struct PathDataEncoder {
    C* pContainer;
    float Multiplier;

    unsigned int WriteEndPath();
};

template <class C>
class ShapeDataPacked : public ShapeDataInterface {
public:
    C* pContainer;
    char Decoder[16];
    unsigned int StartingPos;
    float Multiplier;

    void EndPath();
};

// src: PC_PDB_2019 0x142266a10
template <class C>
void ShapeDataPacked<C>::EndPath()
{
    PathDataEncoder<C> encoder;
    encoder.pContainer = this->pContainer;
    encoder.Multiplier = this->Multiplier;
    encoder.WriteEndPath();
}

template class ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142266a10

// @f4 0x142266a50
namespace f4m_142266a50 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template<class T, int N> struct AllocatorDH {};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void Reserve(void const* heap, unsigned __int64 capacity);

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* Heap;
};

template<class T, int N, class P>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, N>, P>
{
};

namespace Render {

template<class ArrayType>
class ShapeDataPacked
{
public:
    void* pad0;
    void* pad8;
    ArrayType* pContainer;
    void EndShape();
};

} // namespace Render
} // namespace Scaleform

template<class ArrayType>
void Scaleform::Render::ShapeDataPacked<ArrayType>::EndShape()
{
    typedef Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy> DataT;
    DataT* data = this->pContainer;
    unsigned __int64 oldSize = data->Size;
    void* heap = data->Heap;
    unsigned __int64 newSize = oldSize + 1;
    if (newSize < oldSize)
    {
        if (newSize < (data->Capacity >> 1))
            data->Reserve(heap, newSize);
    }
    else
    {
        if (newSize > data->Capacity)
            data->Reserve(heap, newSize + (newSize >> 2));
    }
    data->Size = newSize;
    unsigned char* end = data->Data + newSize - 1;
    if (end)
        *end = 0;
}

// src: PC_PDB_2019 0x142266a50
template class Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;
}   // namespace f4m_142266a50

// @f4 0x142266ac0
namespace f4m_142266ac0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template<class T, int N> struct AllocatorDH {};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void Reserve(void const* heap, unsigned __int64 capacity);

    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* Heap;
};

template<class T, int N, class P> class ArrayDH {};

namespace Render {

struct PathDataEncoder {
    ArrayDataBase<unsigned char, AllocatorDH<unsigned char, 2>, ArrayDefaultPolicy>* Data;
};

template<class ArrayType>
class ShapeDataPackedEncoder
{
public:
    PathDataEncoder Encoder;
    float Multiplier;
    void EndShape();
};

} // namespace Render
} // namespace Scaleform

template<class ArrayType>
void Scaleform::Render::ShapeDataPackedEncoder<ArrayType>::EndShape()
{
    typedef Scaleform::ArrayDataBase<unsigned char, Scaleform::AllocatorDH<unsigned char, 2>, Scaleform::ArrayDefaultPolicy> DataT;
    unsigned __int64 size = this->Encoder.Data->Size;
    DataT* data = this->Encoder.Data;
    void* heap = data->Heap;
    size = size + 1;
    if (size < data->Size)
    {
        if (size < (data->Capacity >> 1))
            data->Reserve(heap, size);
    }
    else
    {
        if (size > data->Capacity)
            data->Reserve(heap, size + (size >> 2));
    }
    data->Size = size;
    unsigned char* end = data->Data + size - 1;
    if (end)
        *end = 0;
}

// src: PC_PDB_2019 0x142266ac0
template class Scaleform::Render::ShapeDataPackedEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >;
}   // namespace f4m_142266ac0

// @f4 0x142266b30
namespace f4m_142266b30 {
struct Object_142266b30 {
    uint8_t unk00[0xbc];
    float x0;        
    float y0;        
    float x1;        
    float y1;        
    uint8_t unkcc;   
};

void FUN_142266e00(Object_142266b30* object, float x1, float y1);

void FUN_142266b30(Object_142266b30* object)
{
    if ((object->unkcc & 0x10) != 0)
    {
        float x0 = object->x0;
        float x1 = object->x1;
        object->unkcc &= 0xef;
        if (x0 != x1 || object->y0 != object->y1)
        {
            FUN_142266e00(object, object->x1, object->y1);
        }
    }
}
}   // namespace f4m_142266b30

// @f4 0x142266b80
namespace f4m_142266b80 {
// FUN_142266b80: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142266b80(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142266b80

// @f4 0x142266b90
namespace f4m_142266b90 {
// src: PC_PDB_2019 0x142266b90
extern "C" void FUN_14210ebf0(void* p);
extern "C" void FUN_14210ec90(void* p);

struct FillStyleType {
    unsigned int type;
    unsigned char pad[4];
    void* ptr;
};

struct ShapeDataPacked {
    unsigned char pad[0x30];
    FillStyleType* fillStyles;
};

void FUN_142266b90(const ShapeDataPacked* self, unsigned int idx, FillStyleType* out)
{
    FillStyleType* src = self->fillStyles + (idx - 1);
    out->type = src->type;
    if (src->ptr != nullptr) {
        FUN_14210ebf0(src->ptr);
    }
    if (out->ptr != nullptr) {
        FUN_14210ec90(out->ptr);
    }
    out->ptr = src->ptr;
}
}   // namespace f4m_142266b90

// @f4 0x142266be0
namespace f4m_142266be0 {
struct Record_142266be0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    int value;
};
int FUN_142266be0(const Record_142266be0* record)
{
    return record->value;
}
}   // namespace f4m_142266be0

// @f4 0x142266bf0
namespace f4m_142266bf0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_142266bf0(Object* apArg1)
{
    return apArg1->m28->m0;
}
}   // namespace f4m_142266bf0

// @f4 0x142266c00
namespace f4m_142266c00 {
namespace Scaleform
{
	namespace Render
	{
		class ShapeMeshProvider;

		namespace ContextImpl
		{
			struct EntryData
			{
				uint8_t unk00[0x90];
				ShapeMeshProvider* pShape;  // 90
			};

			struct SnapshotPage
			{
				uint8_t unk00[0x28];
				EntryData* pData[1];  // 28
			};

			class Entry;

			struct EntryPage
			{
				uint8_t unk00[0x20];
				SnapshotPage* pSnapshotPage;  // 20
				uint8_t unk28[0x10];
				// Entry entries[] follow at 38
			};

			class Entry
			{
			public:
				EntryPage* getEntryPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF)); }
				unsigned getEntryIndex() const
				{
					const Entry* first = reinterpret_cast<const Entry*>(reinterpret_cast<const char*>(getEntryPage()) + 0x38);
					return static_cast<unsigned>(this - first);
				}
				EntryData* getDisplayData() const { return getEntryPage()->pSnapshotPage->pData[getEntryIndex()]; }

				uint8_t unk00[0x38];
			};
		}

		class TreeShape : public ContextImpl::Entry
		{
		public:
			ShapeMeshProvider* GetShape() const;
		};

		// src: PC_PDB_2019 0x142266c00
		ShapeMeshProvider* TreeShape::GetShape() const
		{
			return getDisplayData()->pShape;
		}
	}
}
}   // namespace f4m_142266c00

// @f4 0x142266c40
namespace f4m_142266c40 {
struct Record_142266c40
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 value;
};
unsigned __int64 FUN_142266c40(const Record_142266c40* record)
{
    return record->value;
}
}   // namespace f4m_142266c40

// @f4 0x142266c50
namespace f4m_142266c50 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_142266c50();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_142266c50()
{
    return form;
}
}   // namespace f4m_142266c50

// @f4 0x142266c60
namespace f4m_142266c60 {
struct Record_142266c60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    int value;
};
int FUN_142266c60(const Record_142266c60* record)
{
    return record->value;
}
}   // namespace f4m_142266c60

// @f4 0x142266c70
namespace f4m_142266c70 {
// src: PC_PDB_2019 0x142266c70
// Scaleform::Render::ShapeDataPacked<
//     Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle
// Copies the indexed stroke style into the caller's slot.

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <class T, int N, class Policy>
class ArrayDH
{
};

template <class T, int N, class Policy>
class ArrayLH
{
public:
	T* m_pData;        // 0x0
	int m_size;        // 0x8
	int m_capacity;    // 0xc
	int m_allocFlags;  // 0x10
};

namespace Render
{

class FillStyleType
{
};

struct StrokeStyleType
{
public:
	StrokeStyleType& operator=(StrokeStyleType const& other);

	char m_data[40];
};

// Shared state of a shape data object.
class ShapeDataInterface
{
public:
	virtual ~ShapeDataInterface();

	int m_refCount;   // 0x8
	int m_flags;      // 0xc
};

template <class T>
class ShapeDataPackedDecoder
{
public:
	char m_state[16];
};

template <class T>
class ShapeDataPacked : public ShapeDataInterface
{
public:
	virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const;

	Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>* pContainer;   // 0x10
	ShapeDataPackedDecoder<T> Decoder;                                                 // 0x18
	unsigned int StartingPos;                                                          // 0x28
	float Multiplier;                                                                  // 0x2c
	Scaleform::ArrayLH<FillStyleType, 2, Scaleform::ArrayDefaultPolicy> FillStyles;    // 0x30
	Scaleform::ArrayLH<StrokeStyleType, 2, Scaleform::ArrayDefaultPolicy> StrokeStyles;  // 0x48
};

template <class T>
void ShapeDataPacked<T>::GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const
{
	*p = StrokeStyles.m_pData[idx - 1];
}

}   // namespace Render
}   // namespace Scaleform

template void Scaleform::Render::ShapeDataPacked<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy>>::GetStrokeStyle(unsigned int idx, Scaleform::Render::StrokeStyleType* p) const;
}   // namespace f4m_142266c70

// @f4 0x142266c90
namespace f4m_142266c90 {
struct Record_142266c90
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    int value;
};
int FUN_142266c90(const Record_142266c90* record)
{
    return record->value;
}
}   // namespace f4m_142266c90

// @f4 0x142266ca0
namespace f4m_142266ca0 {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};

	template <class T, int SID, class SizePolicy>
	class ArrayDH
	{
	public:
		size_t GetSize() const { return Size; }
		T* Data;
		size_t Size;
		size_t Policy;
		void* pHeap;
	};

	namespace Render
	{
		template <class Container>
		class ShapeDataPacked
		{
		public:
			virtual bool IsEmpty() const;

			uint64_t unk08;          // 08
			Container* pContainer;   // 10
			uint64_t unk18;          // 18
			uint64_t unk20;          // 20
			unsigned StartPos;       // 28
		};

		// src: PC_PDB_2019 0x142266ca0
		template <>
		bool ShapeDataPacked<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::IsEmpty() const
		{
			return pContainer == 0 || pContainer->GetSize() <= StartPos;
		}
	}
}
}   // namespace f4m_142266ca0

// @f4 0x142266cc0
namespace f4m_142266cc0 {
struct Interface
{
    virtual void unknown000() = 0;
    virtual bool unknown008() = 0;
};

struct Context
{
    uint8_t unknown000[0x38];
    Interface* unknown038;
};

bool FUN_142266cc0(const Context* object)
{
    Interface* iface = object->unknown038;
    if (iface != NULL)
    {
        if (!iface->unknown008())
            return false;
    }
    return true;
}
}   // namespace f4m_142266cc0

// @f4 0x142266d10
namespace f4m_142266d10 {
// src: PC_PDB_2019 0x142266d10
// ShapeDataPacked::LineTo: encode a line relative to the last shape position.

extern "C" unsigned int FUN_142268790(void* encoder, unsigned int dx);
extern "C" unsigned int FUN_14226aac0(void* encoder, unsigned int dy);
extern "C" unsigned int FUN_1422689e0(void* encoder, unsigned int dx, unsigned int dy);

struct Encoder
{
    void* container;
    float multiplier;
};

struct Pos
{
    char before[0xc];
    int x;
    int y;
};

struct Shape
{
    char before[0x10];
    void* container;
    char between[0x14];
    float multiplier;
};

void FUN_142266d10(Shape* self, Pos* pos, float x, float y)
{
    Shape* shape = self;
    Encoder encoder;
    encoder.container = shape->container;
    encoder.multiplier = shape->multiplier;
    int dx = (int)(encoder.multiplier * x) - pos->x;
    int dy = (int)(encoder.multiplier * y) - pos->y;
    if (dy == 0)
        FUN_142268790(&encoder, (unsigned int)dx);
    else if (dx == 0)
        FUN_14226aac0(&encoder, (unsigned int)dy);
    else
        FUN_1422689e0(&encoder, (unsigned int)dx, (unsigned int)dy);
    pos->x += dx;
    pos->y += dy;
}
}   // namespace f4m_142266d10

// @f4 0x142266d90
namespace f4m_142266d90 {
// src: PC_PDB_2019 0x142266d90 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    struct ArrayDefaultPolicy;

    template <class, int, class> class ArrayDH;

    namespace Render
    {
        struct ShapePosInfo
        {
            uint8_t unknown000[0x4];
            int StartX;
            int StartY;
            int LastX;
            int LastY;
        };

        enum ShapePathType
        {
        };

        struct PathDataPackerTypes
        {
        };

        template <class> class PathDataEncoder;
        template <class> class ShapeDataPackedEncoder;

        template <>
        class PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            // src: PC_PDB_2019 0x142268790
            unsigned WriteHLine(int x);
            // src: PC_PDB_2019 0x14226aac0
            unsigned WriteVLine(int y);
            // src: PC_PDB_2019 0x1422689e0
            unsigned WriteLine(int x, int y);

            ArrayDH<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        template <>
        class ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            void LineTo(ShapePosInfo* pos, float x, float y);

            PathDataEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> > Encoder;
            float Multiplier;
        };

        void ShapeDataPackedEncoder<ArrayDH<unsigned char, 2, ArrayDefaultPolicy> >::LineTo(ShapePosInfo* pos, float x,
                                                                                           float y)
        {
            int dx = int(x * Multiplier) - pos->LastX;
            int dy = int(y * Multiplier) - pos->LastY;
            if (dy == 0)
            {
                Encoder.WriteHLine(dx);
            }
            else if (dx == 0)
            {
                Encoder.WriteVLine(dy);
            }
            else
            {
                Encoder.WriteLine(dx, dy);
            }
            pos->LastX += dx;
            pos->LastY += dy;
        }
    }
}
}   // namespace f4m_142266d90

// @f4 0x142266e00
namespace f4m_142266e00 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x44];
    unsigned char m84; // +0x84
    uint8_t pad85[0x37];
    float mbc; // +0xbc
    float mc0; // +0xc0
    uint8_t padc4[0x8];
    unsigned char mcc; // +0xcc
};

void FUN_142266d10(void*, void*, float, float);
void FUN_142267000(Object*, float, float);

void FUN_142266e00(Object* apArg1, float apArg2, float apArg3)
{
    if ((apArg1->mcc & 8) == 0)
    {
        FUN_142267000(apArg1, apArg1->mbc, apArg1->mc0);
    }
    FUN_142266d10(apArg1->m38, &apArg1->m84, apArg2, apArg3);
    apArg1->mcc &= -3;
    apArg1->mbc = apArg2;
    apArg1->mc0 = apArg3;
    apArg1->mcc |= -0x80;
}
}   // namespace f4m_142266e00

// @f4 0x142266e80
namespace f4m_142266e80 {
// src: PC_PDB_2019 0x142266e80 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo()
                : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
                  Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, MoveTo, LineTo, NewPath)
        class DrawingContext
        {
        public:
            void MoveTo(float x, float y);
            void LineTo(float x, float y);

            uint8_t unknown000[0x84];
            Render::ShapePosInfo PosInfo;
            float Ex;
            float Ey;
            float StX;
            float StY;
            unsigned char States;

        protected:
            void NewPath(float x, float y);
        };

        void DrawingContext::MoveTo(float x, float y)
        {
            Render::ShapePosInfo pos;
            PosInfo = pos;

            // 4: a fill style was just begun; 0x10: the open path still needs closing
            if (!(States & 4) && (States & 0x10) != 0 && (Ex != StX || Ey != StY))
            {
                // close the path back to its start before moving
                LineTo(StX, StY);
            }
            NewPath(x, y);
            StX = x;
            StY = y;
            States &= ~4;
        }
    }
}
}   // namespace f4m_142266e80
