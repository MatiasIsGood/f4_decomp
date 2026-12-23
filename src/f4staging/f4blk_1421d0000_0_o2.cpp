// src/f4staging/f4blk_1421d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421d0010
namespace f4m_1421d0010 {
namespace Scaleform {
namespace Render {

class PointF {
public:
    float x;
    float y;
};

template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;

    void Expand(T dx, T dy)
    {
        x1 -= dx;
        x2 += dx;
        y1 -= dy;
        y2 += dy;
    }
    void HExpand(T l, T r)
    {
        x1 -= l;
        x2 += r;
    }
    void VExpand(T t, T b)
    {
        y1 -= t;
        y2 += b;
    }
};

class Filter {
    char base[0x10];
public:
    unsigned int Type;  // +0x10
};

class BlurFilter {
    char base[0x1c];
public:
    unsigned int Passes; // +0x1c
    float BlurX;         // +0x20
    float BlurY;         // +0x24
    PointF Offset;       // +0x28
};

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline float PixelsToTwips(float x) { return x * 20.0f; }

extern "C" {
void FUN_1423622b0(Rect<float>& rect, float scale);
}

namespace TreeNode {

class NodeData {
public:
    static void expandByFilterBounds(Filter const* filter, Rect<float>* bounds);
};

} // namespace TreeNode

// src: PC_PDB_2019 0x1421d0010
void TreeNode::NodeData::expandByFilterBounds(Filter const* filter, Rect<float>* bounds)
{
    if (!filter)
        return;

    switch (filter->Type)
    {
    case 0:
    case 1:
    case 2:
    case 3:
        {
            const BlurFilter* blurFilter = (const BlurFilter*)filter;
            const BlurFilter& params = *blurFilter;

            float count = (filter->Type == 3) ? 2.0f : 1.0f;
            bounds->Expand(count * (PixelsToTwips(TwipsToPixels(params.BlurX) + 1) * params.Passes),
                           count * (PixelsToTwips(TwipsToPixels(params.BlurY) + 1) * params.Passes));

            if (filter->Type == 1 || filter->Type == 3)
            {
                float offsetX = params.Offset.x;
                float offsetY = params.Offset.y;
                if (offsetX > 0)
                    bounds->HExpand(0, ceilf(count * fabsf(offsetX)));
                else
                    bounds->HExpand(ceilf(count * fabsf(offsetX)), 0);
                if (offsetY > 0)
                    bounds->VExpand(0, ceilf(count * fabsf(offsetY)));
                else
                    bounds->VExpand(ceilf(count * fabsf(offsetY)), 0);
            }
            FUN_1423622b0(*bounds, 0.5f);
            break;
        }
    default:
        break;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421d0010

// @f4 0x1421d0230
namespace f4m_1421d0230 {
struct AllocContext1421d0230_1421d0230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t allocator;
};

struct TableEntry1421d0230_1421d0230
{
    uint64_t unk00;
    uint64_t table;
};

struct Table1421d0230_1421d0230
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t countSlot;
};

uint64_t* FUN_1421cb880(uint64_t* context, uint32_t type);
uint16_t* FUN_142141880(uint64_t table, uint32_t size);
void FUN_1421cb9e0(uint64_t* flags, uint32_t mode);

bool FUN_1421d0230(AllocContext1421d0230_1421d0230* self)
{
    TableEntry1421d0230_1421d0230* entry = (TableEntry1421d0230_1421d0230*)FUN_1421cb880(&self->allocator, 4);
    bool result = false;

    if (entry != 0)
    {
        uint16_t* flags = (uint16_t*)FUN_142141880(entry->table, 0x80);

        ((Table1421d0230_1421d0230*)entry->table)->countSlot = 0;
        flags[5] &= 0xffdf;
        FUN_1421cb9e0((uint64_t*)((char*)flags + 0x40), 9);
        result = true;
    }

    return result;
}
}   // namespace f4m_1421d0230

// @f4 0x1421d02c0
namespace f4m_1421d02c0 {
extern uint8_t DAT_146591b00[];
extern uint64_t FUN_142141880(uint64_t, uint64_t);
extern void FUN_1421cbb90(uint64_t, uint64_t, uint64_t);

uint8_t FUN_1421d02c0(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  int64_t value1;

  value1 = FUN_142141880((uint64_t)(argument3), (uint64_t)(0x80));
  *(uint64_t *)(argument3 + 0x20) = argument1;
  *(uint16_t *)(value1 + 10) = *(uint16_t *)(value1 + 10) | 0x20;
  FUN_1421cbb90((uint64_t)(value1 + 0x40), (uint64_t)(DAT_146591b00), (uint64_t)(argument1));
  *(uint16_t *)(argument2 + 10) = *(uint16_t *)(argument2 + 10) | 0x10;
  return 1;
}
}   // namespace f4m_1421d02c0

// @f4 0x1421d0320
namespace f4m_1421d0320 {
namespace Scaleform {

template <class T>
class ListNode {
public:
    T* pPrev;
    T* pNext;
};

template <class T>
class List {
public:
    ListNode<T> Root;
    List()
    {
        T* node = static_cast<T*>(&Root);
        Root.pPrev = node;
        Root.pNext = node;
    }
};

namespace Render {

class Renderer2DImpl;
class TreeCacheRoot;
class TreeCacheNode;

struct HeapAllocInfo {
    unsigned int Flags;
    unsigned short Extra;
};

class MemoryHeap {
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
    virtual void v60();
    virtual void v68();
    virtual void* AllocAutoHeap(const void* addr, unsigned int size, const HeapAllocInfo* info);
};

class TreeNode {
public:
    class NodeData {
    public:
        uint16_t pad08;
        uint16_t Flags;
        virtual ~NodeData();
    };
    uint64_t pad00[3];
    TreeCacheNode* pRenderData;
    uint64_t pad20[4];
    Renderer2DImpl* pRenderer2D;
};

extern const char DAT_142ec9570[];   // TreeCacheContainer's virtual table

struct TreeCacheVirtualTable {
    const void* pVTable;
};

class TreeCacheNode : public TreeCacheVirtualTable, public ListNode<TreeCacheNode> {
public:
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer2D;
    TreeCacheNode* pParent;
    uint64_t Effects;
    TreeCacheNode* pMask;
    unsigned short Depth;
    unsigned short Flags;
    unsigned int UpdateFlags;
    TreeCacheNode* pNextUpdate;
    uint64_t pad58;
    float SortParentBounds[4];

    TreeCacheNode(TreeNode* node, Renderer2DImpl* renderer, unsigned int flags) throw();
    void UpdateInsertIntoParent(TreeCacheNode* parent, TreeCacheNode* insert, const TreeNode::NodeData* data, unsigned short depth) throw();
};

// Stands in for the point where the compiler stores TreeCacheContainer's virtual table: after the base
// constructor and before the members are constructed.
class TreeCacheContainerVirtuals : public TreeCacheNode {
public:
    __forceinline TreeCacheContainerVirtuals(TreeNode* node, Renderer2DImpl* renderer, unsigned int flags)
        : TreeCacheNode(node, renderer, flags)
    {
        pVTable = DAT_142ec9570;
    }
};

class TreeCacheContainer : public TreeCacheContainerVirtuals {
public:
    List<TreeCacheNode> Children;
    void* pFirstChild;
    void* pLastChild;
    unsigned int Flags2;

    __forceinline TreeCacheContainer(TreeNode* node, Renderer2DImpl* renderer, unsigned int flags)
        : TreeCacheContainerVirtuals(node, renderer, flags), pFirstChild(0), pLastChild(0), Flags2(0x80000000)
    {
    }
    void* operator new(size_t, void* where) throw() { return where; }
    void operator delete(void*, void*) {}
};

extern MemoryHeap* DAT_146577eb0;

namespace TreeContainer {
class NodeData : public TreeNode::NodeData {
public:
    virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeNode* pnode, unsigned short depth) const throw();
};

// src: PC_PDB_2019 0x1421d0320
TreeCacheNode* TreeContainer::NodeData::updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert, TreeNode* pnode, unsigned short depth) const throw()
{
    TreeCacheNode* cache = pnode->pRenderData;
    if (!cache)
    {
        unsigned int parentBits;
        if (pparent)
            parentBits = pparent->Flags & 0xc;
        else
            parentBits = 4;
        unsigned int mask;
        if (parentBits == 0xc)
            mask = parentBits;
        else
        {
            mask = Flags & 0xc;
            if (!mask)
                mask = parentBits;
        }
        unsigned int flags = (Flags & 1) | mask;
        if ((uint8_t)(Flags >> 5) & 1)
            flags |= 0x60;
        if ((uint8_t)(Flags >> 9) & 1)
            flags |= 0x200;

        HeapAllocInfo info;
        info.Flags = 0x47;
        void* mem = DAT_146577eb0->AllocAutoHeap(pparent, 0xa0, &info);
        if (mem)
            cache = new (mem) TreeCacheContainer(pnode, pparent->pRenderer2D, flags);
        else
            cache = 0;
        pnode->pRenderData = cache;
        if (!cache)
            return 0;
    }
    cache->UpdateInsertIntoParent(pparent, pinsert, this, depth);
    return cache;
}

}
}
}
}   // namespace f4m_1421d0320

// @f4 0x1421d0470
namespace f4m_1421d0470 {
// src: PC_PDB_2019 0x1421d0470

namespace Scaleform {

struct AllocInfo {
    unsigned StatId;
    AllocInfo(unsigned statId) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void* AllocAutoHeap(const void* thisPtr, uint64_t size, const AllocInfo* info);
};

extern const void* DAT_142d274a0[];
extern const void* DAT_142ec95e0[];

// Reference-count core; each constructor in the chain installs its own vtable pointer.
class RefCountImplCore {
protected:
    const void* const* pVtable;
    volatile int RefCount;

    void InitRefCount() {
        pVtable = DAT_142d274a0;
        RefCount = 1;
    }
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

namespace Render {

enum StateType {
    State_OrigNodeBounds = 10
};

template <class T>
struct RectData {
    T x1, y1, x2, y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
    bool operator==(const Rect& r) const {
        return this->x1 == r.x1 && this->x2 == r.x2 && this->y1 == r.y1 && this->y2 == r.y2;
    }
    bool operator!=(const Rect& r) const { return !operator==(r); }
};
typedef Rect<float> RectF;

class State;

namespace StateData {
    class Interface;
}

class StateBag {
public:
    void* pData;
    uint64_t Count;

    const State* GetState(StateType type) const;
    bool RemoveState(StateType type);
    void SetStateVoid(StateData::Interface* pi, void* data);
};

class OrigNodeBoundsState : public RefCountVImpl {
public:
    RectF Bounds;

    OrigNodeBoundsState() {
        InitRefCount();
        pVtable = DAT_142ec95e0;
    }

    void* operator new(size_t size, const void* heapAddr) {
        AllocInfo info(2);
        return GetGlobalHeap()->AllocAutoHeap(heapAddr, size, &info);
    }
    void operator delete(void*, const void*) {}

    static MemoryHeap* GetGlobalHeap();
};

}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern Scaleform::Render::StateData::Interface DAT_146591ac0;

inline Scaleform::MemoryHeap* Scaleform::Render::OrigNodeBoundsState::GetGlobalHeap() { return DAT_146577eb0; }

namespace Scaleform {
namespace Render {

class TreeNode {
public:
    class NodeData {
    public:
        uint8_t EntryData[0x10];
        float M34[12];
        StateBag States;
        float Cx[8];
        RectF AproxLocalBounds;
        RectF AproxParentBounds;

        void updateOriginalBoundState(const RectF& bounds);
    };
};

void TreeNode::NodeData::updateOriginalBoundState(const RectF& bounds)
{
    if (AproxLocalBounds != bounds) {
        OrigNodeBoundsState* pstate = new (this) OrigNodeBoundsState;
        pstate->Bounds = bounds;
        States.SetStateVoid(&DAT_146591ac0, pstate);
        pstate->Release();
    } else if (States.GetState(State_OrigNodeBounds)) {
        States.RemoveState(State_OrigNodeBounds);
    }
}

}
}
}   // namespace f4m_1421d0470

// @f4 0x1421d0580
namespace f4m_1421d0580 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1421d0580(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_1421d0580

// @f4 0x1421d0f60
namespace f4m_1421d0f60 {
namespace Scaleform { namespace Render {

enum BoundEdges { BoundEdges_Fill = 0 };

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
    Rect() : x1(1e30f), y1(1e30f), x2(-1e30f), y2(-1e30f) {}
};

template <class T>
class Matrix2x4 { public: T m[2][4]; };

struct StrokeGenerator;
struct ToleranceParams;

class ShapeDataInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned GetPathCount() const;
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Rewind() const;
};

template <class Matrix>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Matrix& trans, Rect<float>* bounds, BoundEdges edges);

template <class Matrix>
void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, Rect<float>* bounds);

// src: PC_PDB_2019 0x1421d0f60
template <class Matrix>
Rect<float> ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Matrix& trans, StrokeGenerator* gen, const ToleranceParams& tol, BoundEdges edgesToCheck)
{
    Rect<float> bounds;
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    if (shape.GetPathCount())
    {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, trans, gen, tol, &bounds);
    }
    return bounds;
}

template Rect<float> ComputeBoundsFillAndStrokes<Matrix2x4<float> >(const ShapeDataInterface&, const Matrix2x4<float>&, StrokeGenerator*, const ToleranceParams&, BoundEdges);

} }
}   // namespace f4m_1421d0f60
