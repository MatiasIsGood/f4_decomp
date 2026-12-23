// src/f4staging/f4blk_142430000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142431120
namespace f4m_142431120 {
struct RefBase_142431120 {
    virtual void v0();
    virtual void AddRef();
    virtual void Release();
};

struct VGS_142431120 {
    uint8_t unk00[0x10];
    RefBase_142431120 refBase;
    __forceinline void AddRef() { refBase.AddRef(); }
    __forceinline void Release() { refBase.Release(); }
};

struct Ptr_142431120 {
    VGS_142431120* pObject;
    __forceinline Ptr_142431120() {}
    __forceinline Ptr_142431120(VGS_142431120* p) {
        if (p) { p->AddRef(); }
        pObject = p;
    }
    __forceinline Ptr_142431120(const Ptr_142431120& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        pObject = o.pObject;
    }
    __forceinline ~Ptr_142431120() {
        if (pObject) { pObject->Release(); }
    }
    __forceinline Ptr_142431120& operator=(const Ptr_142431120& o) {
        if (o.pObject) { o.pObject->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr_142431120& operator=(VGS_142431120* p) {
        if (p) { p->AddRef(); }
        if (pObject) { pObject->Release(); }
        pObject = p;
        return *this;
    }
};

struct Entry_142431120;
extern void FUN_142431530(Entry_142431120* dst, const Entry_142431120& src);

struct Entry_142431120 {
    intptr_t NextInChain;
    uintptr_t CachedHash;
    Ptr_142431120 Value;

    __forceinline Entry_142431120(const Entry_142431120& e) {
        FUN_142431530(this, e);
    }
    __forceinline Entry_142431120(const Ptr_142431120& v, intptr_t next) : NextInChain(next), Value(v) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetCachedHash(uintptr_t h) { CachedHash = h; }
};

struct TableType_142431120 {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase_142431120 {
    TableType_142431120* pTable;

    __forceinline Entry_142431120& E(uintptr_t index) {
        return *(((Entry_142431120*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const Ptr_142431120& key, uintptr_t hashValue);
};

extern void FUN_142433890(HashSetBase_142431120* self, void* pmemAddr);

// src: PC_PDB_2019 0x142431120
void HashSetBase_142431120::add(void* pmemAddr, const Ptr_142431120& key, uintptr_t hashValue) {
    FUN_142433890(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry_142431120* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry_142431120(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry_142431120* blankEntry = &E((uintptr_t)blankIndex);
        if (naturalEntry->CachedHash == (uintptr_t)index) {
            new (blankEntry) Entry_142431120(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)naturalEntry->CachedHash;
            for (;;) {
                Entry_142431120* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry_142431120(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_142431120

// @f4 0x142431830
namespace f4m_142431830 {
// Scaleform::Render::FontCacheHandleManager vftable
extern const void* const DAT_142f1b1f8[];

namespace Scaleform
{
    class MemoryHeap;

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

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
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

    namespace Render
    {
        class FontCacheHandle;
        class GlyphCache;

        // The game's FontCacheHandleManager vftable (DAT_142f1b1f8) has no symbol-map name,
        // so the ctor stores it by hand (before FontLock is constructed, like the real one).
        class __declspec(novtable) FontCacheHandleManager : public RefCountBase<FontCacheHandleManager, 75>
        {
        public:
            FontCacheHandleManager(MemoryHeap* renderHeap, GlyphCache* q);

            Lock FontLock;
            List<FontCacheHandle, FontCacheHandle> Fonts[2];
            MemoryHeap* pRenderHeap;
            GlyphCache* pCache;
        };

        // src: PC_PDB_2019 0x142431830
        FontCacheHandleManager::FontCacheHandleManager(MemoryHeap* renderHeap, GlyphCache* q)
            : FontLock((*reinterpret_cast<const void* const**>(this) = DAT_142f1b1f8, 0u)), pRenderHeap(renderHeap), pCache(q)
        {
        }
    }
}
}   // namespace f4m_142431830

// @f4 0x1424318a0
namespace f4m_1424318a0 {
// Q14: the virtual tables of GlyphCache, of its notifier and of its vertex paths have no names in the shared symbol
// map yet, so the constructors below are given them by address. GlyphCache's primary table is stored over
// RefCountImplCore's by RefCountBase (the derived classes are novtable, so the compiler stores no other); the
// interface bases, the notifier and the paths hold their table as a plain member.
extern const void* const DAT_142f1b1b8[];   // GlyphCache (primary)
extern const void* const DAT_142f1b1c0[];   // GlyphCache in CacheBase
extern const void* const DAT_142f1b1d0[];   // GlyphCache in GlyphCacheConfig
extern const void* const DAT_142f1b198[];   // GlyphCache::EvictNotifier
extern const void* const DAT_142eeae60[];   // VertexPath

namespace Scaleform {

class MemoryHeap;

class Log {
public:
    static Log* FUN_1421afab0();   // GetGlobalLog
    static Log* GetDefaultLog();
};

class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;   // SF_RefCount.h:70
};

template <class T, int Stat>
class __declspec(novtable) RefCountBase : public RefCountImplCore {
public:
    // Q14: stores the derived class's table where the compiler would (see the tables above).
    explicit RefCountBase(const void* apVTable) { *reinterpret_cast<const void**>(this) = apVTable; }
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
struct List {
    List()
    {
        Root.pNext = Root.pPrev = static_cast<T*>(&Root);
    }

    ListNode<T> Root;
};

}

extern const unsigned int DAT_1438a2e30[];   // FontSizeRamp: the font size where each map step starts

namespace Scaleform {
namespace Render {

class HAL;
class PrimitiveFillManager;
class TextureManager;
class RQCacheInterface;
class GlyphCache;

struct TextMeshProviderBase {
    void* link;
};

class TextMeshProvider : public TextMeshProviderBase, public ListNode<TextMeshProvider> {
};

struct VectorGlyphShapeBase {
    char data[0x28];
};

class VectorGlyphShape : public VectorGlyphShapeBase, public ListNode<VectorGlyphShape> {
};

class CacheBase {
public:
    explicit CacheBase(const void* apVTable) : pVTable(apVTable) {}   // Q14 (see the tables above)

    const void* pVTable;
};

class GlyphCacheConfig {
public:
    explicit GlyphCacheConfig(const void* apVTable) : pVTable(apVTable) {}   // Q14 (see the tables above)

    const void* pVTable;
};

struct GlyphCacheParams {
    GlyphCacheParams()
        : TextureWidth(1024), TextureHeight(1024), MaxNumTextures(1), MaxSlotHeight(48), SlotPadding(2),
          TexUpdWidth(256), TexUpdHeight(512), MaxRasterScale(1.0f), MaxVectorCacheSize(500),
          FauxItalicAngle(0.25f), FauxBoldRatio(0.045f), OutlineRatio(0.01f), ShadowQuality(1.0f),
          UseAutoFit(true), UseVectorOnFullCache(true), FenceWaitOnFullCache(true)
    {
    }

    uint32_t TextureWidth;
    uint32_t TextureHeight;
    uint32_t MaxNumTextures;
    uint32_t MaxSlotHeight;
    uint32_t SlotPadding;
    uint32_t TexUpdWidth;
    uint32_t TexUpdHeight;
    float MaxRasterScale;
    uint32_t MaxVectorCacheSize;
    float FauxItalicAngle;
    float FauxBoldRatio;
    float OutlineRatio;
    float ShadowQuality;
    bool UseAutoFit;
    bool UseVectorOnFullCache;
    bool FenceWaitOnFullCache;
};

struct ImagePlane {
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

    uint32_t Width;
    uint32_t Height;
    uint64_t Pitch;
    uint64_t DataSize;
    uint8_t* pData;
};

class Palette;

struct PalettePtr {
    PalettePtr() : pObject(0) {}

    Palette* pObject;
};

struct ImageData {
    ImageData() : Format(0), Flags(0), LevelCount(1), RawPlaneCount(0), pPlanes(&Plane0) {}

    uint8_t Format;
    uint8_t Flags;
    uint8_t LevelCount;
    uint8_t RawPlaneCount;
    ImagePlane* pPlanes;
    PalettePtr pPalette;
    ImagePlane Plane0;
};

struct GlyphTextureMapper {
    GlyphTextureMapper()
        : Method(0), TextureId(0), pTexture(0), pRawImage(0), NumGlyphs(0), pMapped(0), pFirst(0), pLast(0),
          pNext(0), Mapped(false), Pending(0)
    {
    }

    uint8_t Method;
    uint32_t TextureId;
    void* pTexture;
    void* pRawImage;
    uint32_t NumGlyphs;
    void* pMapped;
    ImageData Data;
    void* pFirst;
    void* pLast;
    void* pNext;
    bool Mapped;
    uint32_t Pending;
};

class GlyphQueue {
public:
    GlyphQueue();

    char data[0x148];
};

struct TextureUpdatePacker {
    TextureUpdatePacker() : Width(0), Height(0), LastX(0), LastY(0), LastMaxHeight(0) {}

    uint32_t Width;
    uint32_t Height;
    uint32_t LastX;
    uint32_t LastY;
    uint32_t LastMaxHeight;
};

struct PagedRectArray {
    PagedRectArray() : Size(0), NumPages(0), MaxPages(0), Pages(0) {}

    uint8_t allocator;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    void** Pages;
};

struct PodArray {
    PodArray() : Data(0), Size(0), Capacity(0) {}

    void* Data;
    uint64_t Size;
    uint64_t Capacity;
};

class FontCacheHandleManager;
class PrimitiveFill;

struct FontCacheHandleManagerPtr {
    FontCacheHandleManagerPtr() : pObject(0) {}

    FontCacheHandleManager* pObject;
};

struct PrimitiveFillPtr {
    PrimitiveFillPtr() : pObject(0) {}

    PrimitiveFill* pObject;
};

struct VectorGlyphShapeSet {
    VectorGlyphShapeSet() : pTable(0) {}

    void* pTable;
};

class EvictNotifier {
public:
    explicit EvictNotifier(const void* apVTable) : pVTable(apVTable) {}   // Q14 (see the tables above)

    const void* pVTable;
    GlyphCache* pCache;
};

class GlyphFitter {
public:
    GlyphFitter(MemoryHeap* heap, int nominalHeight);

    char data[0x120];
};

class Rasterizer {
public:
    Rasterizer(MemoryHeap* heap);

    char data[0x2D0];
};

class GlyphScanlineFilter {
public:
    GlyphScanlineFilter(float prim, float second, float tert);

    char data[0x300];
};

class LinearHeap {
public:
    LinearHeap(MemoryHeap* heap) : pHeap(heap), Granularity(0x2000), pPagePool(0), pLastPage(0), MaxPages(0) {}

    MemoryHeap* pHeap;
    uint64_t Granularity;
    void* pPagePool;
    void* pLastPage;
    uint64_t MaxPages;
};

class Stroker {
public:
    Stroker(LinearHeap* heap);

    char data[0x58];
};

struct HeapPagedArray {
    HeapPagedArray(LinearHeap* heap) : pHeap(heap), Size(0), NumPages(0), MaxPages(0), Pages(0) {}

    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    void** Pages;
};

class VertexPath {
public:
    // Q14 (see the tables above)
    VertexPath(const void* apVTable, LinearHeap* heap) : pVTable(apVTable), Vertices(heap), Paths(heap) {}

    const void* pVTable;
    HeapPagedArray Vertices;
    HeapPagedArray Paths;
    uint64_t LastVertex;
};

class __declspec(novtable) GlyphCache : public RefCountBase<GlyphCache, 2>, public CacheBase, public GlyphCacheConfig {
public:
    GlyphCache(MemoryHeap* heap);

    GlyphCacheParams Param;
    MemoryHeap* pHeap;
    HAL* pRenderer;
    PrimitiveFillManager* pFillMan;
    TextureManager* pTexMan;
    uint32_t TextureWidth;
    uint32_t TextureHeight;
    uint32_t MaxNumTextures;
    uint32_t MaxSlotHeight;
    uint32_t SlotPadding;
    float ScaleU;
    float ScaleV;
    float ShadowQuality;
    GlyphTextureMapper Textures[32];
    GlyphQueue Queue;
    uint32_t Method;
    TextureUpdatePacker UpdatePacker;
    void* UpdateBuffer;
    PagedRectArray GlyphsToUpdate;
    PodArray RectsToUpdate;
    List<TextMeshProvider> TextInUse;
    List<TextMeshProvider> TextInPin;
    EvictNotifier Notifier;
    FontCacheHandleManagerPtr pFontHandleManager;
    RQCacheInterface* pRQCaches;
    Log* pLog;
    List<VectorGlyphShape> VectorGlyphShapeList;
    VectorGlyphShapeSet VectorGlyphCache;
    PrimitiveFillPtr pSolidFill;
    PrimitiveFillPtr pMaskFill;
    uint8_t FontSizeMap[256];
    uint64_t Result;
    GlyphFitter Fitter;
    Rasterizer Ras;
    GlyphScanlineFilter ScanlineFilter;
    PodArray RasterData;
    PodArray RasterDataSrc;
    PodArray KnockOutCopy;
    uint32_t RasterPitch;
    PodArray BlurStack;
    PodArray BlurSum;
    LinearHeap LHeap1;
    LinearHeap LHeap2;
    Stroker mStroker;
    VertexPath TmpPath1;
    VertexPath TmpPath2;
    uint32_t RasterizationCount;
    bool RasterCacheWarning;
    bool RasterTooBigWarning;
};

// src: PC_PDB_2019 0x1424318a0
GlyphCache::GlyphCache(MemoryHeap* heap)
    : RefCountBase<GlyphCache, 2>(DAT_142f1b1b8), CacheBase(DAT_142f1b1c0), GlyphCacheConfig(DAT_142f1b1d0),
      pHeap(heap), pRenderer(0), pFillMan(0), pTexMan(0), TextureWidth(0), TextureHeight(0), MaxNumTextures(0),
      MaxSlotHeight(0), SlotPadding(0), ScaleU(0.0f), ScaleV(0.0f), ShadowQuality(1.0f), Method(0),
      UpdateBuffer(0), Notifier(DAT_142f1b198), pRQCaches(0),
      Fitter(heap, 1024), Ras(heap), ScanlineFilter(8.0f / 9.0f, 2.0f / 9.0f, 1.0f / 45.0f), RasterPitch(0),
      LHeap1(heap), LHeap2(heap), mStroker(&LHeap2), TmpPath1(DAT_142eeae60, &LHeap1),
      TmpPath2(DAT_142eeae60, &LHeap2), RasterizationCount(0),
      RasterCacheWarning(true), RasterTooBigWarning(true)
{
    Notifier.pCache = this;

    uint32_t ramp = 0;
    for (uint32_t i = 0; i < 256; ++i) {
        if (i > DAT_1438a2e30[ramp + 1]) {
            ++ramp;
        }
        FontSizeMap[i] = static_cast<uint8_t>(ramp);
    }

    pLog = Log::FUN_1421afab0();
    if (!pLog) {
        pLog = Log::GetDefaultLog();
    }
}

}
}
}   // namespace f4m_1424318a0
