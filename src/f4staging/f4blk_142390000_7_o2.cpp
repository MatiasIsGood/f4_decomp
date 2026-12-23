// src/f4staging/f4blk_142390000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1423970d0
namespace f4m_1423970d0 {
// src: PC_PDB_2019 0x1423970d0
namespace Scaleform { namespace Render { namespace Math2D {

bool CheckQuadIntersection(float x1, float y1, float x2, float y2, float x3, float y3, float x, float y);

int CheckQuadraticIntersection(int styleCount, float x1, float y1, float x2, float y2,
                               float x3, float y3, float x, float y)
{
    // Order the two end points by their y coordinate so that the intersection
    // test sees the curve from bottom to top.
    if (y1 > y3)
    {
        float t;
        t = x1; x1 = x3; x3 = t;
        t = y1; y1 = y3; y3 = t;
    }

    if (CheckQuadIntersection(x1, y1, x2, y2, x3, y3, x, y))
        styleCount ^= 1;

    return styleCount;
}

}}}
}   // namespace f4m_1423970d0

// @f4 0x142397180
namespace f4m_142397180 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* DAT_146577eb0;

void FUN_142397180(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_142397180

// @f4 0x142397250
namespace f4m_142397250 {
// src: PC_PDB_2019 0x142397250 (function name)
// src: PDB 1.10.155 (parameter and local names, layouts, base classes, template arguments, helper names)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Swap)
        template <typename T>
        inline void Swap(T& first, T& second)
        {
            T saved(first);
            first = second;
            second = saved;
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members)
        struct VertexBasic
        {
            float x;
            float y;
        };

        // src: PDB 1.10.155 (members)
        struct PathBasic
        {
            unsigned int Start;
            unsigned int Count;
        };

        // src: PDB 1.10.155 (members, GetSize, operator[]): pages of 1 << Shift elements
        template <class T, unsigned int Shift, unsigned int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, GetNumPaths, GetPath, GetVertex)
        class VertexPath : public TessBase
        {
        public:
            unsigned __int64 GetNumPaths() const { return Paths.GetSize(); }
            const PathBasic& GetPath(unsigned int index) const { return Paths[index]; }
            const VertexBasic& GetVertex(unsigned int index) const { return Vertices[index]; }

            ArrayPaged<VertexBasic, 4, 16> Vertices;
            ArrayPaged<PathBasic, 2, 4> Paths;
        };

        namespace Math2D
        {
            // src: PDB 1.10.155 (CrossProduct and its parameters): positive when (x, y) lies to one side of the line from
            // (x1, y1) to (x2, y2)
            inline float CrossProduct(float x1, float y1, float x2, float y2, float x, float y)
            {
                return (x - x2) * (y2 - y1) - (y - y2) * (x2 - x1);
            }
        }

        // The winding test of a stroke outline: counts, with their direction, the edges that cross the horizontal line
        // through (x, y) on one side of the point; the point is inside when the count is not zero.
        bool HitTestGeneralStroke(const VertexPath& path, float x, float y)
        {
            int crossings = 0;
            unsigned int pathIndex, edgeEnd;

            for (pathIndex = 0; pathIndex < path.GetNumPaths(); ++pathIndex)
            {
                const PathBasic& pathInfo = path.GetPath(pathIndex);
                for (edgeEnd = 1; edgeEnd < pathInfo.Count; ++edgeEnd)
                {
                    VertexBasic p1 = path.GetVertex(pathInfo.Start + edgeEnd - 1);
                    VertexBasic p2 = path.GetVertex(pathInfo.Start + edgeEnd);
                    if (p1.y != p2.y)
                    {
                        // edges are walked upwards; a downward edge counts against
                        int direction = 1;
                        if (p1.y > p2.y)
                        {
                            Alg::Swap(p1, p2);
                            direction = -1;
                        }
                        if (y >= p1.y && y < p2.y && Math2D::CrossProduct(p1.x, p1.y, p2.x, p2.y, x, y) > 0)
                        {
                            crossings += direction;
                        }
                    }
                }
            }
            return crossings != 0;
        }
    }
}
}   // namespace f4m_142397250

// @f4 0x142397690
namespace f4m_142397690 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HitTest.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142397690
extern "C" float sqrtf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline CoordType SqDistance(CoordType x1, CoordType y1,
                            CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return dx*dx + dy*dy;
}
inline CoordType LinePointDistance(CoordType x1, CoordType y1,
                                   CoordType x2, CoordType y2,
                                   CoordType x,  CoordType y)
{
    CoordType dx = x2-x1;
    CoordType dy = y2-y1;
    CoordType d = sqrtf(dx * dx + dy * dy);
    if(d == 0)
    {
        return Distance(x1, y1, x, y);
    }
    return ((x - x2) * dy - (y - y2) * dx) / d;
}
inline CoordType LinePointDistanceAbs(CoordType x1, CoordType y1,
                                      CoordType x2, CoordType y2,
                                      CoordType x,  CoordType y)
{
    CoordType d = LinePointDistance(x1, y1, x2, y2, x, y);
    return (d < 0) ? -d : d;
}
}}}
namespace Scaleform {
class RefCountImplCore
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
    float x,y;
};
struct PathBasic
{
    unsigned Start, Count;
};
class TessBase
{
public:
    virtual ~TessBase() ;
};
class VertexPath : public TessBase
{
public:
    typedef VertexBasic VertexType;
    UPInt             GetNumPaths()           const { return Paths.GetSize(); }
    const PathBasic&  GetPath(unsigned idx)   const { return Paths[idx]; }
    UPInt             GetNumVertices()        const { return Vertices.GetSize(); }
    const VertexType& GetVertex(unsigned idx) const { return Vertices[idx]; }
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
};
}}
namespace Scaleform { namespace Render {
bool HitTestRoundStroke(const VertexPath& path, float w, float x, float y)
{
    unsigned i, j;
    w /= 2;
    for(i = 0; i < path.GetNumPaths(); ++i)
    {
        const PathBasic& p = path.GetPath(i);
        for(j = 1; j < p.Count; ++j)
        {
            const VertexPath::VertexType& v1 = path.GetVertex(p.Start + j-1);
            const VertexPath::VertexType& v2 = path.GetVertex(p.Start + j);
            float dx = v2.x - v1.x;
            float dy = v2.y - v1.y;
            VertexPath::VertexType p1 = { v1.x - dy, v1.y + dx };
            VertexPath::VertexType p2 = { v2.x - dy, v2.y + dx };
            if(Math2D::CrossProduct(v1.x, v1.y, p1.x, p1.y, x, y) >= 0 &&
               Math2D::CrossProduct(v2.x, v2.y, p2.x, p2.y, x, y) <= 0 &&
               Math2D::LinePointDistanceAbs(v1.x, v1.y, v2.x, v2.y, x, y) <= w)
            {
                return true;
            }
        }
    }
    w *= w;
    for(i = 0; i < path.GetNumVertices(); ++i)
    {
        const VertexPath::VertexType& v1 = path.GetVertex(i);
        if (Math2D::SqDistance(v1.x, v1.y, x, y) <= w)
        {
            return true;
        }
    }
    return false;
}
}}
}   // namespace f4m_142397690

// @f4 0x142397950
namespace f4m_142397950 {
struct MemoryHeap_142397950 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142397950*, size_t, const void*))vtbl[10])(this, sz, info);
    }
    __forceinline void* Realloc(void* p, size_t sz) {
        return ((void* (*)(MemoryHeap_142397950*, void*, size_t))vtbl[11])(this, p, sz);
    }
    __forceinline void* AllocAutoHeap(const void* thisPtr, size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142397950*, const void*, size_t, const void*))vtbl[14])(this, thisPtr, sz, info);
    }
};

extern "C" extern MemoryHeap_142397950* DAT_146577eb0;

struct Elem_142397950 { uint32_t a, b, c, d; };

struct ArrayStaticBuffPOD_142397950 {
    MemoryHeap_142397950* pHeap;
    size_t Size;
    size_t Reserved;
    Elem_142397950 StaticBuff[32];
    Elem_142397950* Data;

    void PushBack(const Elem_142397950& val);
};

// src: PC_PDB_2019 0x142397950
void ArrayStaticBuffPOD_142397950::PushBack(const Elem_142397950& val) {
    if (Size < 32) {
        StaticBuff[Size++] = val;
        return;
    }
    if (Size == 32) {
        Reserved *= 2;
        Elem_142397950* newData;
        if (pHeap) {
            newData = static_cast<Elem_142397950*>(pHeap->Alloc(Reserved * sizeof(Elem_142397950), 0));
        } else {
            newData = static_cast<Elem_142397950*>(DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(Elem_142397950), 0));
        }
        Data = newData;
        memcpy(newData, StaticBuff, sizeof(StaticBuff));
    } else if (Size >= Reserved) {
        Reserved *= 2;
        Data = static_cast<Elem_142397950*>(DAT_146577eb0->Realloc(Data, Reserved * sizeof(Elem_142397950)));
    }
    Data[Size++] = val;
}
}   // namespace f4m_142397950

// @f4 0x142397ac0
namespace f4m_142397ac0 {
uint64_t FUN_142397950(float, uint64_t);

uint64_t FUN_142397ac0(uint64_t arg1, float arg2, float arg3, float arg4, float arg5)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
        float value4;
    };
    LocalHelperState1 localState1;
    localState1.value1 = arg2;
    localState1.value2 = arg3;
    localState1.value3 = arg4;
    localState1.value4 = arg5;
    const uint64_t callResult1 = FUN_142397950(arg5, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_142397ac0

// @f4 0x142397c10
namespace f4m_142397c10 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142397c10(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_142397c10(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_142397c10

// @f4 0x142397c50
namespace f4m_142397c50 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142397c50(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_142397c50(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_142397c50

// @f4 0x142397cd0
namespace f4m_142397cd0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142397cd0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_142397cd0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_142397cd0

// @f4 0x142397e20
namespace f4m_142397e20 {
namespace Scaleform {
namespace Render {

enum BlendMode {
    Blend_None,
    Blend_Normal
};

class BundleEntry;

// The vtables of the bundle classes (unnamed in the symbol map).
extern const void* const DAT_142f00910[];
extern const void* const DAT_142f009e8[];
extern const void* const DAT_142f007f8[];
extern const void* const DAT_142f00810[];

// A growable array of entry pointers.
struct EntryArray {
    struct Policy {
        Policy() : Capacity(0) {}
        uint64_t Capacity;
    };
    EntryArray() : Data(0), Size(0) {}
    void* Data;
    uint64_t Size;
    Policy Pol;
};

// The reference count every bundle starts with.
class RefCountCore {
public:
    RefCountCore() : RefCount(1) {}

    const void* const* pVTable;
    int RefCount;
};

// Installs a class's vtable once its base part is built.
template <class D, class B>
class VTableInit : public B {
public:
    VTableInit() { this->pVTable = D::GetVTable(); }
};

// A run of render entries drawn together.
class Bundle : public VTableInit<Bundle, RefCountCore> {
public:
    Bundle(BundleEntry* entry)
        : NeedsUpdate(true), ChainHeight(0)
    {
        UpdateChain(entry);
        NeedsUpdate = true;
    }

    static const void* const* GetVTable() { return DAT_142f00910; }

    void UpdateChain(BundleEntry* entry);

    EntryArray Entries;
    void* pTop;
    bool NeedsUpdate;
    int ChainHeight;
};

// Installs a derived bundle's vtable once the Bundle part is built.
template <class D>
class BundleVTable : public Bundle {
public:
    BundleVTable(BundleEntry* entry) : Bundle(entry) { pVTable = D::GetVTable(); }
};

// A primitive whose render data can be cached between frames.
class CacheablePrimitive {
public:
    CacheablePrimitive(bool maskPresent);

    const void* const* pVTable;
    char Data0[8];
    const void* const* pVTable2;
    char Data1[0x38];
};

// The primitive that pushes and pops a blend mode.
class BlendPrimitive : public CacheablePrimitive {
public:
    BlendPrimitive(BlendMode mode, bool maskPresent) : CacheablePrimitive(maskPresent), Mode(mode)
    {
        pVTable = DAT_142f007f8;
        pVTable2 = DAT_142f00810;
    }

    BlendMode Mode;
};

class BlendModeBundle : public BundleVTable<BlendModeBundle> {
public:
    BlendModeBundle(BlendMode mode, bool maskPresent);

    static const void* const* GetVTable() { return DAT_142f009e8; }

    BlendPrimitive Prim;
};

// src: PC_PDB_2019 0x142397e20
BlendModeBundle::BlendModeBundle(BlendMode mode, bool maskPresent)
    : BundleVTable<BlendModeBundle>(0), Prim(mode, maskPresent)
{
}

}
}
}   // namespace f4m_142397e20

// @f4 0x142397ec0
namespace f4m_142397ec0 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x8];
	char* p10;
	char pad18[0x38];
	unsigned int u50;
};

extern char DAT_142f007f8[];
extern char DAT_142f00810[];
void FUN_14232a330(Object*, unsigned int);

Object* FUN_142397ec0(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	FUN_14232a330(apThis, (unsigned char)auiArg2);
	apThis->u50 = (unsigned int)auiArg1;
	apThis->p0 = DAT_142f007f8;
	apThis->p10 = DAT_142f00810;
	return apThis;
}
}   // namespace f4m_142397ec0

// @f4 0x142397f00
namespace f4m_142397f00 {
struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned __int64 u18;
	volatile unsigned __int64 u20;
	char pad28[0x8];
	volatile unsigned char u30;
	char pad31[0x3];
	volatile unsigned int u34;
};
extern void* DAT_142f00910[];
void FUN_14239c600(Object* apThis);

Object* FUN_142397f00(Object* apThis)
{
	apThis->u8 = 1;
	apThis->pVtable = DAT_142f00910;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u30 = 1;
	apThis->u34 = 0;
	FUN_14239c600(apThis);
	apThis->u30 = 1;
	return apThis;
}
}   // namespace f4m_142397f00

// @f4 0x142397f50
namespace f4m_142397f50 {
// The vtables of these classes have no names in the symbol map, so the vtable pointers are written as data.
extern const void* const DAT_142f00910[];   // Scaleform::Render::Bundle
extern const void* const DAT_142f00970[];   // Scaleform::Render::ComplexPrimitiveBundle
extern const void* const DAT_142f00990[];   // ComplexPrimitiveBundle's RenderQueueItem::Interface

namespace Scaleform
{
    // src: Scaleform SDK (RefCountImplCore: vtable + reference count starting at 1)
    struct RefCountImplCore
    {
        RefCountImplCore() : RefCount(1) {}

        const void* const* vfptr;   // 00
        int RefCount;               // 08
    };

    // src: Scaleform SDK (ArrayLH: data, size, capacity)
    template <class T>
    struct ArrayLH
    {
        void Clear()
        {
            Data = 0;
            Size = 0;
            Capacity = 0;
        }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        class BundleEntry;

        // src: PC_PDB_2019 (Scaleform::Render::Bundle, reduced)
        class Bundle : public RefCountImplCore
        {
        public:
            Bundle(BundleEntry* pTop)
            {
                vfptr = DAT_142f00910;
                Entries.Clear();
                NeedUpdate = true;
                ChainHeight = 0;
                UpdateChain(pTop);
                NeedUpdate = true;
            }

            void UpdateChain(BundleEntry* pTop);

            ArrayLH<BundleEntry*> Entries;   // 10
            BundleEntry* pTopEntry;          // 28
            bool NeedUpdate;                 // 30
            unsigned ChainHeight;            // 34
        };

        // src: PC_PDB_2019 (Scaleform::Render::RenderQueueItem::Interface, reduced)
        struct RenderQueueItemInterface
        {
            const void* const* vfptr;   // 00
        };

        // src: PC_PDB_2019 (Scaleform::Render::ComplexPrimitiveBundle)
        class ComplexPrimitiveBundle : public Bundle, public RenderQueueItemInterface
        {
        public:
            struct InstanceEntry;

            ComplexPrimitiveBundle();

            ArrayLH<InstanceEntry> Instances;   // 40
        };

        // src: PC_PDB_2019 0x142397f50
        ComplexPrimitiveBundle::ComplexPrimitiveBundle() : Bundle(0)
        {
            Bundle::vfptr = DAT_142f00970;
            RenderQueueItemInterface::vfptr = DAT_142f00990;
            Instances.Clear();
        }
    }
}
}   // namespace f4m_142397f50

// @f4 0x142397fc0
namespace f4m_142397fc0 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    void* __restrict m38; // +0x38
    void* __restrict m40; // +0x40
};

extern bool DAT_142f00910[];
extern unsigned char DAT_142f00930[];
void FUN_14239c600(Object*, int, void*) throw();
Object* FUN_142397fc0(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m8 = 1;
    (&apArg1->m0)[0] = DAT_142f00910;
    (&apArg1->m10)[0] = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m30 = 1u;
    apArg1->m34 = 0;
    FUN_14239c600(apArg1, 0, apArg3);
    apArg1->m0 = DAT_142f00930;
    apArg1->m38 = apArg2;
    apArg1->m30 = 1;
    apArg1->m40 = apArg3;
    return apArg1;
}
}   // namespace f4m_142397fc0
