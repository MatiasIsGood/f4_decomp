// src/f4staging/f4blk_142460000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <type_traits>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142469040
namespace f4m_142469040 {
namespace Scaleform {
namespace Render {
// Private stand-in (Q5 debt): the listing passes each vertex by value in one integer register (8 bytes, x then y).
struct CornerVertex {
    float x, y;
};
namespace Math2D {
bool Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float *x, float *y,
                  float epsilon);
// point distance, inlined in the game
inline float Distance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
template <class T> inline float Distance(const T &p1, const T &p2) { return Distance(p1.x, p1.y, p2.x, p2.y); }
} // namespace Math2D
} // namespace Render
} // namespace Scaleform
using namespace Scaleform::Render;

// src: PC_PDB_2019 0x142469040 Scaleform::Render::calcMiter<Scaleform::Render::CornerVertex> (static template; written
// as a free function of that address)
void FUN_142469040(CornerVertex v0, CornerVertex v1, CornerVertex v2, float width, float *x, float *y) {
    float len1 = Math2D::Distance(v0, v1);
    float len2 = Math2D::Distance(v1, v2);
    float dx1 = width * (v1.y - v0.y) / len1;
    float dy1 = width * (v0.x - v1.x) / len1;
    float dx2 = width * (v2.y - v1.y) / len2;
    float dy2 = width * (v1.x - v2.x) / len2;
    *x = v1.x;
    *y = v1.y;
    // epsilon 0.001f is a literal-pool constant (DAT_142c4b194): bound as an extern the load is ordered after the
    // stores through x and y, the game loads it before them
    Math2D::Intersection(v0.x + dx1, v0.y + dy1, v1.x + dx1, v1.y + dy1, v1.x + dx2, v1.y + dy2, v2.x + dx2, v2.y + dy2,
                         x, y, 0.001f);
}
}   // namespace f4m_142469040

// @f4 0x1424695c0
namespace f4m_1424695c0 {
extern char DAT_143873020[];
void FUN_14210ebf0(void* p);

namespace Scaleform {
namespace Render {

struct TextMeshLayer {
    int Type;
    unsigned int Start;
    unsigned int Count;
    void* pMesh;
    void* pMeshKey;
    void* pShape;
    void* M;
    void* pFill;
    float SizeScale;

    TextMeshLayer(TextMeshLayer const& __that);
};

// src: PC_PDB_2019 0x1424695c0
TextMeshLayer::TextMeshLayer(TextMeshLayer const& __that)
{
    Type = __that.Type;
    Start = __that.Start;
    Count = __that.Count;

    if (__that.pMesh != 0)
        FUN_14210ebf0(__that.pMesh);
    pMesh = __that.pMesh;

    if (__that.pMeshKey != 0)
        ++*(int*)((uint8_t*)__that.pMeshKey + 0x24);
    pMeshKey = __that.pMeshKey;

    if (__that.pShape != 0) {
        void* shape = __that.pShape;
        void* base = (uint8_t*)shape + 0x10;
        void** vtable = *(void***)base;
        typedef void (*AddRefFn)(void*);
        ((AddRefFn)vtable[1])(base);
    }
    pShape = __that.pShape;

    M = __that.M;
    if (M != DAT_143873020) {
        void* ref = *(void**)M;
        ++*(int*)((uint8_t*)ref + 8);
    }

    void* fill = __that.pFill;
    if (fill != 0)
        ++*(int*)((uint8_t*)fill + 8);
    pFill = __that.pFill;

    SizeScale = __that.SizeScale;
}

}
}
}   // namespace f4m_1424695c0

// @f4 0x1424696a0
namespace f4m_1424696a0 {
extern void* DAT_14302b420[];
extern uint8_t DAT_143873020;

namespace Scaleform {

class MemoryHeap;

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};

template <class T, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    SizePolicy Policy;

    ArrayDataBase()
        : Data(0)
        , Size(0)
        , Policy()
    {
    }
};

template <class T, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, SizePolicy>
{
    const MemoryHeap* pHeap;

    ArrayDataDH(const MemoryHeap* pheap)
        : ArrayDataBase<T, SizePolicy>()
        , pHeap(pheap)
    {
    }
};

template <class ArrayData>
struct ArrayBase
{
    ArrayData Data;

    ArrayBase(const MemoryHeap* pheap)
        : Data(pheap)
    {
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayBase<ArrayDataDH<T, SizePolicy> >
{
    ArrayDH(const MemoryHeap* pheap)
        : ArrayBase<ArrayDataDH<T, SizePolicy> >(pheap)
    {
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH_POD : ArrayDH<T, SID, SizePolicy>
{
    ArrayDH_POD(const MemoryHeap* pheap)
        : ArrayDH<T, SID, SizePolicy>(pheap)
    {
    }
};

namespace Render {

class GlyphCache
{
public:
    void* vftable;
    uint64_t RefCount;
    void* pCacheBaseVftable;
    void* pConfigVftable;
    uint64_t Param0;
    uint64_t Param1;
    uint64_t Param2;
    uint64_t Param3;
    uint64_t Param4;
    uint64_t Param5;
    uint64_t Param6;
    MemoryHeap* pHeap;
};

class TextNotifier;
struct TextMeshEntry;
struct TextMeshLayer;
class TextPrimitiveBundle;
class BundleEntry;
class Renderer2DImpl;

template <class T>
struct Rect
{
    T x1;
    T y1;
    T x2;
    T y2;

    Rect()
        : x1(0)
        , y1(0)
        , x2(0)
        , y2(0)
    {
    }
};

namespace MatrixPoolImpl {
struct HMatrix
{
    void* pHandle;

    HMatrix()
        : pHandle(&DAT_143873020)
    {
    }
};
}

class MeshProvider
{
public:
    void* vftable;

    MeshProvider()
        : vftable(DAT_14302b420)
    {
    }
};

class TextMeshProvider : public MeshProvider, public ListNode<TextMeshProvider>
{
public:
    TextMeshProvider(GlyphCache* cache);

    GlyphCache* pCache;
    unsigned int Flags;
    ArrayDH_POD<TextNotifier*, 2, ArrayDefaultPolicy> Notifiers;
    ArrayDH<TextMeshEntry, 2, ArrayDefaultPolicy> Entries;
    ArrayDH<TextMeshLayer, 2, ArrayDefaultPolicy> Layers;
    uint64_t PinCount;
    TextPrimitiveBundle* pBundle;
    BundleEntry* pBundleEntry;
    float HeightRatio;
    float PadA4;
    uint64_t PadA8;
    Rect<float> ClipBox;
    Rect<float> ClearBox;
    Rect<float> Bounds;
    Renderer2DImpl* pRenderer;
    MatrixPoolImpl::HMatrix ClearBounds;
};

}
}

// src: PC_PDB_2019 0x1424696a0
Scaleform::Render::TextMeshProvider::TextMeshProvider(Scaleform::Render::GlyphCache* cache)
    : MeshProvider()
    , pCache(cache)
    , Flags(0)
    , Notifiers(cache->pHeap)
    , Entries(cache->pHeap)
    , Layers(cache->pHeap)
    , PinCount(0)
    , pBundle(0)
    , pBundleEntry(0)
    , HeightRatio(0.0f)
    , ClipBox()
    , ClearBox()
    , Bounds()
    , pRenderer(0)
    , ClearBounds()
{
}
}   // namespace f4m_1424696a0

// @f4 0x142469760
namespace f4m_142469760 {
class MemoryHeap;
struct BlockPool;

// One of the two lists of the pool; it knows the pool it belongs to.
struct BlockList {
    BlockList(BlockPool* pool) : unk08(0), unk10(0), unk18(0), unk20(0) { owner = pool; }

    BlockPool* owner;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

// A pool that takes memory from a heap in blocks of 8192 bytes and keeps two lists of them.
struct BlockPool {
    enum { BlockSize = 0x2000 };

    BlockPool(MemoryHeap* heap);

    MemoryHeap* heap;
    size_t blockSize;
    void* unk10;
    void* unk18;
    void* unk20;
    BlockList first;
    BlockList second;
};

// Starts out empty on the given heap.
BlockPool::BlockPool(MemoryHeap* heap)
    : heap(heap), blockSize(BlockSize), unk10(0), unk18(0), unk20(0), first(this), second(this)
{
}
}   // namespace f4m_142469760

// @f4 0x1424697b0
namespace f4m_1424697b0 {
// A pair of 32-bit values at +0x0 and +0x4.
struct ValuePair_1424697b0
{
	int m_first;   // 00
	int m_second;  // 04

	ValuePair_1424697b0* FUN_1424697b0();
};

// Clears both values and returns the pair.
ValuePair_1424697b0* ValuePair_1424697b0::FUN_1424697b0()
{
	m_first = 0;
	m_second = 0;
	return this;
}
}   // namespace f4m_1424697b0

// @f4 0x1424697c0
namespace f4m_1424697c0 {
struct RefCountManager {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void Unknown38();
  virtual void Unknown40();
  virtual void Unknown48();
  virtual void Unknown50();
  virtual void Unknown58();
  virtual void Release(uint32_t *count);
};

extern RefCountManager *DAT_146577eb0;

void FUN_1424697c0(void *object) {
  DAT_146577eb0->Release(*reinterpret_cast<uint32_t **>(object));
}
}   // namespace f4m_1424697c0

// @f4 0x1424697e0
namespace f4m_1424697e0 {
void FUN_1424698a0();

void FUN_1424697e0(void)
{
    FUN_1424698a0();
    return;
}
}   // namespace f4m_1424697e0

// @f4 0x1424697f0
namespace f4m_1424697f0 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14246b670(void* apA, void* apB);

void FUN_1424697f0(void** apThis)
{
	FUN_14246b670(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_1424697f0

// @f4 0x142469830
namespace f4m_142469830 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14246b670(void* apA, void* apB);

void FUN_142469830(void** apThis)
{
	FUN_14246b670(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142469830

// @f4 0x1424698a0
namespace f4m_1424698a0 {
// src: PC_PDB_2019 0x1424698a0

// The engine heap the array's block is released through. The release entry is the thirteenth
// virtual function of the heap interface; the entries before it are named by position only.
class ScaleformHeap
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Free(void* pData);
};

extern ScaleformHeap* DAT_146577eb0;

namespace Scaleform
{
    // A reference-counted implementation object; Release drops one reference.
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    // A pointer that releases the object it owns.
    template <class T>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (m_pObject)
                m_pObject->Release();
        }

        T* m_pObject;
    };

    // The array's growth and shrink policy.
    struct ArrayDefaultPolicy
    {
        int GrowSize;
        int ShrinkSize;
    };

    // The heap allocator of the array's block.
    template <class T, int Align>
    struct AllocatorDH
    {
        static void Free(void* pData)
        {
            DAT_146577eb0->Free(pData);
        }
    };

    template <class T, class Allocator, class Policy>
    struct ArrayDataBase
    {
        ~ArrayDataBase();

        T* Data;
        size_t Size;
        Policy PolicyField;
    };

    namespace Render
    {
        // One cached text mesh: a mesh reference and the data that describes it.
        struct TextMeshEntry
        {
            uint8_t m_head[8];
            Ptr<RefCountNTSImpl> m_mesh;
            uint8_t m_body[0x18];
        };
    }

    // src: PC_PDB_2019 0x1424698a0
    template <class T, class Allocator, class Policy>
    ArrayDataBase<T, Allocator, Policy>::~ArrayDataBase()
    {
        size_t i = Size;
        T* pItem = Data + i - 1;
        while (i > 0)
        {
            pItem->~T();
            --pItem;
            --i;
        }

        Allocator::Free(Data);
    }

    template struct ArrayDataBase<Render::TextMeshEntry, AllocatorDH<Render::TextMeshEntry, 2>, ArrayDefaultPolicy>;
}
}   // namespace f4m_1424698a0

// @f4 0x142469910
namespace f4m_142469910 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14246b670(void* apA, void* apB);

void FUN_142469910(void** apThis)
{
	FUN_14246b670(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142469910

// @f4 0x142469970
namespace f4m_142469970 {
struct Virtual13
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual void F10();
	virtual void F11();
	virtual void F12(void* apArg);
};

extern Virtual13* DAT_146577eb0;
void FUN_14246b670(void* apA, void* apB);

void FUN_142469970(void** apThis)
{
	FUN_14246b670(apThis[0], apThis[1]);
	DAT_146577eb0->F12(apThis[0]);
}
}   // namespace f4m_142469970

// @f4 0x1424699a0
namespace f4m_1424699a0 {
// Releases an object's buffer back into its own inline storage: the data pointer at +0x58
// normally addresses the storage at +0x18, and when it does not, the block is handed to the
// process-wide allocator before the pointer is reset and the count at +0x08 cleared.
// No name evidence was available for this function: it loads no string and holds no vtable or
// RTTI reference, the pack gives no owner, and its only cross-reference is a .pdata unwind
// entry (begin/end/unwind-info triple at 0x1469ea314), not a table of pointers.

// The allocator behind the global pointer, as far as this function uses it: the entry at
// +0x60 of that object's table, called with the block being released. Named for that use;
// nothing in this function names it.
struct PoolAllocator
{
    virtual void entry_00();
    virtual void entry_08();
    virtual void entry_10();
    virtual void entry_18();
    virtual void entry_20();
    virtual void entry_28();
    virtual void entry_30();
    virtual void entry_38();
    virtual void entry_40();
    virtual void entry_48();
    virtual void entry_50();
    virtual void entry_58();
    virtual void Release(void* block);    // +0x60
};

extern "C" {

// The allocator every buffer in this family is released through.
extern PoolAllocator* DAT_146577eb0;
}

// Only the fields this function reaches: the count at +0x08, the inline storage at +0x18 and
// the data pointer at +0x58 that defaults to it.
struct InlineBufferedObject
{
    void*         field_00;
    uint64_t      count;
    uint64_t      field_10;
    unsigned char storage[0x40];
    void*         data;
};

void FUN_1424699a0(InlineBufferedObject* self)
{
    if (self->data != self->storage)
    {
        DAT_146577eb0->Release(self->data);
    }
    self->data = self->storage;
    self->count = 0;
}
}   // namespace f4m_1424699a0

// @f4 0x142469a10
namespace f4m_142469a10 {
extern void* DAT_143873020;

void FUN_14210ecb0(void* ptr);
void FUN_14233f900(void* value);
void FUN_14236e970(void* ptr);
void FUN_14210ec90(void* ptr);

struct Interface_142469a10
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct OuterObject_142469a10
{
    void* unk00;                  
    void* unk08;                  
    Interface_142469a10 iface;    
};

struct ResourceHolder_142469a10
{
    void* unk00;                            
    void* unk08;                            
    void* lastResource;                     
    void* secondResource;                   
    OuterObject_142469a10* virtualResource; 
    void** defaultCheckedPointer;           
    void* firstResource;                    
};

void FUN_142469a10(ResourceHolder_142469a10* self)
{
    if (self->firstResource != 0)
        FUN_14210ecb0(self->firstResource);

    if (self->defaultCheckedPointer != &DAT_143873020)
        FUN_14233f900(*self->defaultCheckedPointer);

    if (self->virtualResource != 0)
        self->virtualResource->iface.unk10();

    if (self->secondResource != 0)
        FUN_14236e970(self->secondResource);

    if (self->lastResource != 0)
        return FUN_14210ec90(self->lastResource);
}
}   // namespace f4m_142469a10

// @f4 0x142469a80
namespace f4m_142469a80 {
struct SharedData;

struct SharedDataHandle
{
    SharedData* data;
};

struct LoaderRecords;
struct ResourceEntries
{
    void* entries;
    size_t size;
    size_t capacity;
};

struct ScaleformHeap;
struct HeapDispatch
{
    void (*allocationMethods[12])();
    void (*free)(ScaleformHeap*, void*);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

struct LoaderState
{
    const void* dispatch;
    std::aligned_storage<0x20, 8>::type baseState;
    void* buffer;
    std::aligned_storage<0x18, 8>::type bufferState;
    ResourceEntries resources;
    void* recordAllocator;
    LoaderRecords* records;
    size_t recordCount;
    std::aligned_storage<0x70, 8>::type loaderState;
    SharedDataHandle* sharedData;
};

extern const void* const DAT_14302b420[];
extern const void* const DAT_142ec95f0[];
extern const SharedDataHandle DAT_143873020;
extern ScaleformHeap* DAT_146577eb0;

void FUN_14246a460(LoaderState*);
void FUN_14233f900(SharedData*);
void FUN_14246b670(LoaderRecords*, size_t count);
void FUN_1424698a0(ResourceEntries*);

void FUN_142469a80(LoaderState* loader)
{
    loader->dispatch = DAT_14302b420;
    FUN_14246a460(loader);

    const SharedDataHandle* sharedData = loader->sharedData;
    if (sharedData != &DAT_143873020)
        FUN_14233f900(sharedData->data);

    FUN_14246b670(loader->records, loader->recordCount);
    DAT_146577eb0->dispatch->free(DAT_146577eb0, loader->records);
    FUN_1424698a0(&loader->resources);
    DAT_146577eb0->dispatch->free(DAT_146577eb0, loader->buffer);
    loader->dispatch = DAT_142ec95f0;
}
}   // namespace f4m_142469a80

// @f4 0x142469b10
namespace f4m_142469b10 {
uint64_t FUN_1423271e0(uint64_t);

uint64_t FUN_142469b10(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value101 == 0)) {
        *reinterpret_cast<uint16_t*>(value101 + 0x8) = (*reinterpret_cast<const uint16_t*>(value101 + 0x8) + 1);
    }
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value281 == 0)) {
        FUN_1423271e0(value281);
    }
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value411;
    return arg1;
}
}   // namespace f4m_142469b10

// @f4 0x142469b50
namespace f4m_142469b50 {
extern void FUN_14210ec90(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls142469b50 {
public:
    void* f00;              // +0x00

    Cls142469b50* FUN_142469b50(void* p2);
};

Cls142469b50* Cls142469b50::FUN_142469b50(void* p2)
{
    void* old = f00;
    if (old) {
        FUN_14210ec90(old);
        f00 = p2;
    } else {
        f00 = p2;
    }
    return this;
}
}   // namespace f4m_142469b50

// @f4 0x142469b90
namespace f4m_142469b90 {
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

Holder* FUN_142469b90(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142469b90

// @f4 0x142469cc0
namespace f4m_142469cc0 {
uint64_t FUN_140003110(uint64_t);
uint64_t FUN_14210ecb0(uint64_t);

uint64_t FUN_142469cc0(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value131 == 0)) {
        FUN_14210ecb0(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_142469cc0

// @f4 0x142469d00
namespace f4m_142469d00 {
void FUN_142469a10(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142469d00(void* apArg1, int apArg2)
{
    FUN_142469a10(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142469d00

// @f4 0x142469d30
namespace f4m_142469d30 {
void FUN_142469a80(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142469d30(void* apArg1, int apArg2)
{
    FUN_142469a80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142469d30

// @f4 0x142469d60
namespace f4m_142469d60 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH_POD {
    static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    const void* pHeap;   // 18
};
namespace Render {
struct GlyphSlot;
class GlyphQueue { public: static void PinSlot(GlyphSlot* slot); };
struct TextNotifier { uint64_t a, b, c; GlyphSlot* pSlot; };
class TextMeshProvider {
public:
    void AddNotifier(TextNotifier* notifier);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ArrayDataDH<TextNotifier*, AllocatorDH_POD<TextNotifier*, 2>, ArrayDefaultPolicy> Notifiers;   // 28
};
}}

// src: PC_PDB_2019 0x142469d60
void Scaleform::Render::TextMeshProvider::AddNotifier(TextNotifier* notifier) {
    if (notifier) {
        Notifiers.PushBack(notifier);
        GlyphQueue::PinSlot(notifier->pSlot);
    }
}
}   // namespace f4m_142469d60

// @f4 0x142469e10
namespace f4m_142469e10 {
uint64_t FUN_142469e10(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    if (!((static_cast<uint8_t>(value1) & 6) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = (value1 | 2);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x1240);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2 + 0x1238;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value2 + 0x1240);
        *reinterpret_cast<uint64_t*>(value7 + 0x10) = arg1;
        *reinterpret_cast<uint64_t*>(value2 + 0x1240) = arg1;
        return value7;
    }
    return static_cast<uint64_t>(value1);
}
}   // namespace f4m_142469e10

// @f4 0x142469e50
namespace f4m_142469e50 {
struct Item_142469e50
{
    uint8_t unk00[0x40];
};

struct Object_142469e50
{
    Item_142469e50* FUN_142469e50(uint64_t index) const;

    Item_142469e50* items; // 0x00
};

// The address of the item at the index.
Item_142469e50* Object_142469e50::FUN_142469e50(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_142469e50

// @f4 0x142469e60
namespace f4m_142469e60 {
// A 64-byte element.
struct Entry40
{
	unsigned long long m_word00;
	unsigned long long m_word08;
	unsigned long long m_word10;
	unsigned long long m_word18;
	unsigned long long m_word20;
	unsigned long long m_word28;
	unsigned long long m_word30;
	unsigned long long m_word38;
};

// A plain array of 64-byte entries: data, then count.
struct EntryArray
{
	Entry40* m_data;
	unsigned long long m_size;

	Entry40* FUN_142469e60();
};

Entry40* EntryArray::FUN_142469e60()
{
	return &m_data[m_size - 1];
}
}   // namespace f4m_142469e60
