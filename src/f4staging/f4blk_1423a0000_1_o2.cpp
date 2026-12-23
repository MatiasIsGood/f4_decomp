// src/f4staging/f4blk_1423a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1423a1280
namespace f4m_1423a1280 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423a1280
extern "C" float floorf(float x);
extern "C" float ceilf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
class Stat
{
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
template<class T>
class ConstructorCPP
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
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
class RefCountImplCore
{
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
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
    float y1, x2, y2;
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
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
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class   ImageCreator;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FontPackParams : public State
{
public:
    struct TextureConfig
    {
        int     NominalSize;
        int     TextureWidth, TextureHeight;
    };
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
public:
    static void DestructArrayPaged (T**, UPInt, UPInt, UPInt, UPInt) {}
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
public:
    enum PageConsts
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void Clear()
    {
        Allocator::DestructArrayPaged(Pages, 0, Size, PageShift, PageMask);
        Size = 0;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
namespace GFx {
class FontResource : public Resource
{
};
}}
namespace Scaleform { namespace Render {
class RectPacker
{
    enum { SID = Stat_Default_Mem };
public:
    struct RectType
    {
        unsigned x, y, Id;
    };
    struct PackType
    {
        unsigned StartRect;
        unsigned NumRects;
    };
    void Clear()
    {
        SrcRects.Clear();
        PackedRects.Clear();
        Packs.Clear();
        PackTree.Clear();
        Failed.Clear();
    }
    void AddRect(unsigned w, unsigned h, unsigned id);
    void Pack();
    UPInt           GetNumPacks()          const { return Packs.GetSize(); }
    const PackType& GetPack(UPInt packIdx) const { return Packs[packIdx]; }
    const RectType& GetRect(const PackType& pack, unsigned rectIdx) const
    {
        return PackedRects[pack.StartRect + rectIdx];
    }
private:
    struct NodeType
    {
    };
    unsigned                                Width;
    unsigned                                Height;
    unsigned                                NumPacked;
    unsigned                                MinWidth;
    unsigned                                MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, SID>  Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, SID>  PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, SID>  Failed;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class FontGlyphPacker : public RefCountBaseNTS<FontGlyphPacker, Stat_Default_Mem>
{
    struct GlyphInfo
    {
        FontResource*   pFont;
        unsigned        GlyphIndex;
        unsigned        GlyphReuse;
        unsigned        TextureIdx;
        RectF           Bounds;
        Render::PointF  Origin;
    };
private:
    unsigned packGlyphRects(Array<GlyphInfo>* glyphs,
                        unsigned start, unsigned end, unsigned texIdx);
    FontPackParams*                 pFontPackParams;
    FontPackParams::TextureConfig   PackTextureConfig;
    ResourceId*                     pTextureIdGen;
    Ptr<ImageCreator>               pImageCreator;
    Ptr<Log>                        pLog;
    MemoryHeap*                     pFontHeap;
    Render::RectPacker              Packer;
};
}}
namespace Scaleform { namespace GFx {
unsigned FontGlyphPacker::packGlyphRects(Array<GlyphInfo>* glyphs,
                                         unsigned start, unsigned end, unsigned texIdx)
{
    Packer.Clear();
    unsigned i, j, w, h;
    for (i = start; i < end; i++)
    {
        const GlyphInfo& gi = (*glyphs)[i];
        if(gi.GlyphReuse == ~0U)
        {
            w = int(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = int(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            Packer.AddRect(w, h, i);
        }
    }
    Packer.Pack();
    for (i = 0; i < Packer.GetNumPacks(); i++)
    {
        const Render::RectPacker::PackType& pack = Packer.GetPack(i);
        for(j = 0; j < pack.NumRects; j++)
        {
            const Render::RectPacker::RectType& rect = Packer.GetRect(pack, j);
            GlyphInfo& gi = (*glyphs)[rect.Id];
            w = unsigned(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = unsigned(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            gi.Origin.x   = float(rect.x) - gi.Bounds.x1;
            gi.Origin.y   = float(rect.y) - gi.Bounds.y1;
            gi.Bounds.x1  = float(rect.x);
            gi.Bounds.y1  = float(rect.y);
            gi.Bounds.x2  = float(rect.x + w);
            gi.Bounds.y2  = float(rect.y + h);
            gi.TextureIdx = texIdx + i;
        }
    }
    return (unsigned)(texIdx + Packer.GetNumPacks());
}
}}
}   // namespace f4m_1423a1280

// @f4 0x1423a18c0
namespace f4m_1423a18c0 {
// src: PC_PDB_2019 0x1423a18c0

extern "C" void FUN_14210ec90(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        DAT_146577eb0->Free(ptr);
    }
};

template <class T, int SID>
struct AllocatorGH {
    __forceinline static void* Alloc(void*, size_t size) {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        if (ptr) {
            DAT_146577eb0->Free(ptr);
        }
    }
};

template <class T, int SID>
struct AllocatorDH {
    __forceinline static void* Alloc(void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return static_cast<MemoryHeap*>(pheapAddr)->Alloc(size, &info);
    }
    __forceinline static void Free(void* ptr) {
        DAT_146577eb0->Free(ptr);
    }
};

template <class C>
class Ptr {
public:
    C* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            FUN_14210ec90(pObject);
        }
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline size_t operator()(const T& data) const {
        size_t size = sizeof(T);
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        size_t hash = 5381;
        while (size > 0) {
            --size;
            hash = hash * 65599 + p[size];
        }
        return hash;
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline size_t operator()(const T& data) const {
        return (size_t)data;
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

namespace Scaleform { namespace GFx {
struct FontGlyphPacker {
    struct GlyphGeometryKey {
        uint64_t pFont;
        uint64_t glyphIndex;
        uint32_t hintHash;
        __forceinline size_t operator()(const GlyphGeometryKey& k) const {
            return (size_t(k.hintHash) ^ (k.pFont >> 6)) ^ k.pFont;
        }
    };
};
}}

typedef Scaleform::GFx::FontGlyphPacker::GlyphGeometryKey GGKey;
typedef Scaleform::HashNode<GGKey, uint32_t, GGKey> NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorLH<GGKey, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                size_t hv = HashFT()(e->Value);
                newHash.add<NodeT>(pheapAddr, e->Value, hv);
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace f4m_1423a18c0

// @f4 0x1423a1a40
namespace f4m_1423a1a40 {
struct ImageFileInfo
{
    uint8_t reserved0[0x8];
    int refCount;
};

struct ImageFileInfoKeyData
{
    void* volatile vtable;
    volatile int refCount;
    void* pFileOpener;
    void* pImageCreator;
    void* pImageHeap;
    ImageFileInfo* pFileInfo;
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142f00d48[];
void* FUN_14210ecb0(void*);
void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);

ImageFileInfoKeyData* FUN_1423a1a40(ImageFileInfoKeyData* thisObj, ImageFileInfo* pfileInfo, void* pfileOpener, void* pimageCreator, void* pimageHeap)
{
    thisObj->vtable = DAT_142d274a0;
    (&thisObj->refCount)[0] = 1;
    thisObj->vtable = DAT_142f00d48;
    thisObj->pFileOpener = 0;
    thisObj->pImageCreator = 0;
    (&thisObj->pFileInfo)[0] = 0;
    if (pfileInfo != 0)
    {
        ++pfileInfo->refCount;
    }
    ImageFileInfo* oldFileInfo = thisObj->pFileInfo;
    if (oldFileInfo != 0)
    {
        FUN_14210ecb0(oldFileInfo);
    }
    thisObj->pFileInfo = pfileInfo;
    if (pfileOpener != 0)
    {
        FUN_14210ebf0(pfileOpener);
    }
    void* oldFileOpener = thisObj->pFileOpener;
    if (oldFileOpener != 0)
    {
        FUN_14210ec90(oldFileOpener);
    }
    thisObj->pFileOpener = pfileOpener;
    if (pimageCreator != 0)
    {
        FUN_14210ebf0(pimageCreator);
    }
    void* oldImageCreator = thisObj->pImageCreator;
    if (oldImageCreator != 0)
    {
        FUN_14210ec90(oldImageCreator);
    }
    (&thisObj->pImageCreator)[0] = pimageCreator;
    thisObj->pImageHeap = pimageHeap;
    return thisObj;
}
}   // namespace f4m_1423a1a40

// @f4 0x1423a1b40
namespace f4m_1423a1b40 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
};

void FUN_14210ecb0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

void FUN_1423a1b40(Object* apThis)
{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_14210ecb0(v0);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	FUN_14210ead0(apThis);
}
}   // namespace f4m_1423a1b40

// @f4 0x1423a1b90
namespace f4m_1423a1b90 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_1423a1b90(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_1423a1b90

// @f4 0x1423a1c40
namespace f4m_1423a1c40 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_1423a1c40(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423a1c40

// @f4 0x1423a1c80
namespace f4m_1423a1c80 {
struct Object;
class Type_146577eb0;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* DAT_146577eb0;
void FUN_14210ecb0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

Object* FUN_1423a1c80(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_14210ecb0(v0);
	}
	unsigned __int64 v1 = apThis->u18;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	FUN_14210ec90(v2);
	}
	FUN_14210ead0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423a1c80

// @f4 0x1423a1cf0
namespace f4m_1423a1cf0 {
void FUN_140003110(void *object);

extern void *DAT_142eca020;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1423a1cf0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eca020;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1423a1cf0

// @f4 0x1423a1d20
namespace f4m_1423a1d20 {
extern void FUN_14210ebf0(void* value);

void FUN_1423a1d20(void*, void* value)
{
    FUN_14210ebf0(value);
}
}   // namespace f4m_1423a1d20

// @f4 0x1423a1d30
namespace f4m_1423a1d30 {
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void* Alloc(uint64_t size, uint64_t flags);
};

extern MemoryHeap* DAT_146577eb0;
extern const uint8_t DAT_1438a0710[];

struct MovieDef;
struct LoadContext;
struct LoadOptions;

struct MovieImpl {
    MovieImpl* FUN_1423a1a40(MovieDef* def, LoadContext* context, LoadOptions* options, MemoryHeap* heap);
    void FUN_14210ec90();
};

struct MoviePtr {
    MoviePtr(const MoviePtr& other);
    MoviePtr* FUN_1421270d0(const void* type, MovieImpl* movie);

    __forceinline MoviePtr() {}

    void* object;
};

// Creates a movie instance on the given heap (or the global one).
MoviePtr FUN_1423a1d30(MovieDef* def, LoadContext* context, LoadOptions* options, MemoryHeap* heap) {
    MemoryHeap* target = heap ? heap : DAT_146577eb0;
    void* memory = target->Alloc(0x30, 0);
    MovieImpl* movie = memory ? static_cast<MovieImpl*>(memory)->FUN_1423a1a40(def, context, options, heap) : 0;
    MoviePtr result;
    result.FUN_1421270d0(DAT_1438a0710, movie);
    if (movie) {
        movie->FUN_14210ec90();
    }
    return result;
}
}   // namespace f4m_1423a1d30

// @f4 0x1423a1de0
namespace f4m_1423a1de0 {
struct Arg1;
struct Type1_28;

struct Arg1
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x20];
	unsigned __int64 u20;
};



unsigned __int64 FUN_1423a1de0(void*, Arg1* apArg1)
{

	return (apArg1->p28->u20 & 0xfffffffffffffffc) + 0xc;
}
}   // namespace f4m_1423a1de0

// @f4 0x1423a1e00
namespace f4m_1423a1e00 {
uint64_t FUN_142128870(void* value); // hashes the value

// src: reasoned
struct Key_1423a1e00
{
    uint64_t FUN_1423a1e00() const;

    uint8_t  unk00[0x10];
    uint64_t a;     // 0x10
    uint64_t b;     // 0x18
    uint64_t c;     // 0x20
    void*    value; // 0x28
};

// The key's hash: the value's hash mixed with the three words.
uint64_t Key_1423a1e00::FUN_1423a1e00() const
{
    uint64_t x = a;
    uint64_t y = b;
    uint64_t z = c;
    uint64_t h = FUN_142128870(value);
    return h ^ ((z ^ y ^ x) >> 7) ^ z ^ y ^ x;
}
}   // namespace f4m_1423a1e00

// @f4 0x1423a1e50
namespace f4m_1423a1e50 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};

unsigned __int64 FUN_142128870(unsigned __int64);

unsigned __int64 FUN_1423a1e50(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u10;
	unsigned __int64 v1 = apArg1->u18;
	unsigned __int64 v2 = apArg1->u20;
	unsigned __int64 r0 = FUN_142128870(apArg1->u28);
	return (((r0 ^ (((v2 ^ v1) ^ v0) >> 7)) ^ v2) ^ v1) ^ v0;
}
}   // namespace f4m_1423a1e50

// @f4 0x1423a1ea0
namespace f4m_1423a1ea0 {
// Returns the fixed type code 2.
int FUN_1423a1ea0()
{
    return 2;
}
}   // namespace f4m_1423a1ea0

// @f4 0x1423a1eb0
namespace f4m_1423a1eb0 {
struct Object_1423a1eb0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1423a1eb0(const Object_1423a1eb0* object)
{
    return object->value;
}
}   // namespace f4m_1423a1eb0

// @f4 0x1423a1ec0
namespace f4m_1423a1ec0 {
// src: PC_PDB_2019 0x1423a1ec0

namespace Scaleform {

class MemoryHeap;

class String {
public:
    struct DataDesc {
        uintptr_t Size;
        int32_t RefCount;
        char Data[1];
    };

    union {
        DataDesc* pData;
        uintptr_t HeapTypeBits;
    };

    inline DataDesc* GetData() const {
        return (DataDesc*)(HeapTypeBits & ~(uintptr_t)3);
    }

    inline bool operator==(const String& str) const {
        return strcmp(GetData()->Data, str.GetData()->Data) == 0;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;

    inline bool operator==(const Ptr<T>& other) const {
        return pObject == other.pObject;
    }

    inline T* operator->() const {
        return pObject;
    }
};

namespace GFx {

class ResourceKey;
class FileOpener;
class ImageCreator;

class ResourceFileInfo {
public:
    virtual ~ResourceFileInfo();
    uint32_t RefCount;
    char pad10[0x14];
    String FileName; // offset 0x20
};

class ImageFileInfo : public ResourceFileInfo {
};

class ImageFileInfoKeyData {
public:
    virtual ~ImageFileInfoKeyData();
    uint32_t RefCount;
    uint32_t pad0c;
    Ptr<FileOpener> pFileOpener;       // 0x10
    Ptr<ImageCreator> pImageCreator;   // 0x18
    MemoryHeap* pHeap;                 // 0x20
    Ptr<ImageFileInfo> pFileInfo;      // 0x28
};

class ResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface();
    };

    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ImageFileKeyInterface : public ResourceKey::KeyInterface {
public:
    virtual bool KeyEquals(void* hdata, const ResourceKey& other);
};

bool ImageFileKeyInterface::KeyEquals(void* hdata, const ResourceKey& other) {
    if (this != other.pKeyInterface)
        return false;

    ImageFileInfoKeyData* pthis = (ImageFileInfoKeyData*)hdata;
    ImageFileInfoKeyData* pother = (ImageFileInfoKeyData*)other.hKeyData;

    return pthis->pFileOpener == pother->pFileOpener &&
           pthis->pImageCreator == pother->pImageCreator &&
           pthis->pHeap == pother->pHeap &&
           pthis->pFileInfo->FileName == pother->pFileInfo->FileName;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423a1ec0

// @f4 0x1423a1f30
namespace f4m_1423a1f30 {
extern void FUN_14210ec90(void* value);

void FUN_1423a1f30(void*, void* value)
{
    FUN_14210ec90(value);
}
}   // namespace f4m_1423a1f30
