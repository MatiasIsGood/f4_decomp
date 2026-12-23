// src/f4staging/f4blk_141820000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1418251a0
namespace f4m_1418251a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14182c3f0(Object*);

Object* FUN_1418251a0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14182c3f0(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1418251a0

// @f4 0x141825240
namespace f4m_141825240 {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
    static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b,
                                                          const hkVector4f& c, const hkVector4f& d) {
        hkMatrix3f m;
        m.getColumn<0>().setSub(b, a);
        m.getColumn<1>().setSub(c, a);
        m.getColumn<2>().setSub(d, a);
        return m.getDeterminant();
    }
};

namespace hkgpTopology {
template<class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
    Triangle* m_triangle;
    unsigned m_index;
    int index() const { return static_cast<int>(m_index); }
    VertexRef start() const { return m_triangle->m_vertices[index()]; }
    VertexRef end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * index())) & 3]; }
    VertexRef apex() const { return m_triangle->m_vertices[(hkLong(18) >> (2 * index())) & 3]; }
    Derived across() const {
        hkUlong link = m_triangle->m_links[index()];
        Derived other;
        other.m_index = static_cast<unsigned>(link) & 3;
        other.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        return other;
    }
};
}

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> {};
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned*>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};


template<class Transform>
struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl* m_hull;
  float m_volume;

  bool operator()(Edge edge);
};

// src: PC_PDB_2019 0x141825240
template<> bool hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform>::operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume = hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
}
}   // namespace f4m_141825240

// @f4 0x1418254b0
namespace f4m_1418254b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_1418254b0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_1418254b0

// @f4 0x141825530
namespace f4m_141825530 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dcb170[];
void FUN_141824310(void*);
void FUN_141824380(void*);
void FUN_14182d450(void*, int);
void FUN_14182d4e0(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141825530(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142dcb170;
    FUN_14182d450(&apArg1->m28, apArg2);
    FUN_141824310(&apArg1->m28);
    FUN_14182d4e0(&apArg1->m10);
    FUN_141824380(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = (Object2*)TlsGetValue(DAT_145b02960);
        result5->m58->vf2(apArg1, value5);
    }
    return apArg1;
}
}   // namespace f4m_141825530

// @f4 0x1418255d0
namespace f4m_1418255d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// Thread-local slot that holds the calling thread's memory router.
extern unsigned long DAT_145b02960;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    // Upper half: allocation size (0xffff = use the static size); lower half: reference count.
    uint32_t m_memSizeAndRefCount;  // 08

    int GetAllocatedSize(int staticSize) const {
        uint16_t memSize = static_cast<uint16_t>(m_memSizeAndRefCount >> 16);
        return memSize == 0xffff ? staticSize : memSize;
    }
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject {
public:
    class IUserObject;

    virtual ~hkgpConvexHull();
    void* FUN_1418255d0(unsigned int flags);

    hkgpConvexHullImpl* m_data;   // 10
    void* m_userData;             // 18
    IUserObject* m_userObject;    // 20
};

// hkgpConvexHull::`scalar deleting destructor' (src: PC_PDB_2019 0x1418255d0)
void* hkgpConvexHull::FUN_1418255d0(unsigned int flags)
{
    this->hkgpConvexHull::~hkgpConvexHull();
    if (flags & 1) {
        int size = GetAllocatedSize(sizeof(hkgpConvexHull));
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_1418255d0

// @f4 0x141825630
namespace f4m_141825630 {
extern uint32_t DAT_145b02960;

void FUN_141824ce0(void* object, uint32_t flag);

struct VirtualTarget_141825630
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData_141825630
{
    uint64_t unk00;                        
    uint64_t unk08;                        
    uint64_t unk10;                        
    uint64_t unk18;                        
    uint64_t unk20;                        
    uint64_t unk28;                        
    uint64_t unk30;                        
    uint64_t unk38;                        
    uint64_t unk40;                        
    uint64_t unk48;                        
    uint64_t unk50;                        
    VirtualTarget_141825630* target;       
};

void* FUN_141825630(void* object, uint32_t flag)
{
    FUN_141824ce0(object, flag);
    if ((flag & 1) != 0 && object != 0)
    {
        TlsData_141825630* tls = (TlsData_141825630*)TlsGetValue(DAT_145b02960);
        tls->target->unk10(object, 0x1f0);
    }
    return object;
}
}   // namespace f4m_141825630

// @f4 0x1418256b0
namespace f4m_1418256b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1418256b0
template <>
void hkArrayBase<int>::_append(hkMemoryAllocator& alloc, const int* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
        _reserve(alloc, newsize);
    copy(m_data + m_size, a, numtoinsert);
    m_size = newsize;
}
}   // namespace f4m_1418256b0

// @f4 0x141825750
namespace f4m_141825750 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_141825750(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141825750

// @f4 0x1418257b0
namespace f4m_1418257b0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1418257b0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418257b0

// @f4 0x141825810
namespace f4m_141825810 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825810)

struct hkMemoryAllocator_141825810 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825810 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141825810 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825810& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825810<Elem_141825810>;
}   // namespace f4m_141825810

// @f4 0x141825870
namespace f4m_141825870 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825870)

struct hkMemoryAllocator_141825870 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825870 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141825870 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825870& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825870<Elem_141825870>;
}   // namespace f4m_141825870

// @f4 0x1418258d0
namespace f4m_1418258d0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1418258d0)

struct hkMemoryAllocator_1418258d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1418258d0 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1418258d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1418258d0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1418258d0<Elem_1418258d0>;
}   // namespace f4m_1418258d0

// @f4 0x141825930
namespace f4m_141825930 {
// src: PC_PDB_2019 0x141825930

struct hkMemoryAllocator_141825930 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141825930 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141825930(hkArrayBase_141825930* self, hkMemoryAllocator_141825930* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141825930

// @f4 0x141825980
namespace f4m_141825980 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825980)

struct hkMemoryAllocator_141825980 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825980 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141825980 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825980& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825980<Elem_141825980>;
}   // namespace f4m_141825980

// @f4 0x1418259e0
namespace f4m_1418259e0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkgpConvexHullImpl {
    struct Vertex {
        uint8_t pad[0x40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418259e0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        int cap = m_capacityAndFlags & CAPACITY_MASK;
        alloc.bufFree(m_data, cap * static_cast<int>(sizeof(T)));
    }
    m_data = nullptr;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkgpConvexHullImpl::Vertex>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1418259e0

// @f4 0x141825a40
namespace f4m_141825a40 {
// src: PC_PDB_2019 0x141825a40

struct hkMemoryAllocator_141825a40 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141825a40 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141825a40(hkArrayBase_141825a40* self, hkMemoryAllocator_141825a40* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141825a40

// @f4 0x141825a90
namespace f4m_141825a90 {
// src: PC_PDB_2019 0x141571400 (twin 0x141825a90)

extern "C" void* DAT_14382a4d0;

struct hkMemoryAllocator_141825a90 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825a90 {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem_141825a90() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141825a90*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase_141825a90 {
    Elem_141825a90* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141825a90(hkMemoryAllocator_141825a90& alloc) {
        Elem_141825a90* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem_141825a90();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem_141825a90)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call_141825a90(hkArrayBase_141825a90* a, hkMemoryAllocator_141825a90& alloc) {
    a->FUN_141825a90(alloc);
}
}   // namespace f4m_141825a90

// @f4 0x141825b60
namespace f4m_141825b60 {
class Allocator_141825b60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item_141825b60 {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList_141825b60 {
    Item_141825b60* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141825b60 {
    ItemList_141825b60* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline Allocator_141825b60* GlobalAllocator_141825b60()
{
    return reinterpret_cast<Allocator_141825b60*>(DAT_14382a4d0);
}

void FUN_141825b60(ListArray_141825b60* array, Allocator_141825b60* allocator)
{
    ItemList_141825b60* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141825b60& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_141825b60()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141825b60

// @f4 0x141825c30
namespace f4m_141825c30 {
// src: PC_PDB_2019 0x141825c30

struct hkMemoryAllocator_141825c30 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141825c30 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141825c30(hkArrayBase_141825c30* self, hkMemoryAllocator_141825c30* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141825c30

// @f4 0x141825c80
namespace f4m_141825c80 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825c80)

struct hkMemoryAllocator_141825c80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141825c80 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141825c80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141825c80& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141825c80<Elem_141825c80>;
}   // namespace f4m_141825c80

// @f4 0x141825ce0
namespace f4m_141825ce0 {
struct Object_141825ce0
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray_141825ce0
{
    Object_141825ce0* data;
    int32_t size;
    uint32_t flags;
};

extern __m128 DAT_143828670;
void FUN_1414d7200(void*,void*,int);

Object_141825ce0* FUN_141825ce0(EntryArray_141825ce0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(lock, (void*)array, 0x20);

    Object_141825ce0* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = DAT_143828670;
    }

    return array->data + array->size++;
}
}   // namespace f4m_141825ce0

// @f4 0x141825d50
namespace f4m_141825d50 {
// src: PC_PDB_2019 0x141825d50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkgpConvexHullImpl
{
	struct SortedEdge
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141825d50
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkgpConvexHullImpl::SortedEdge>;
}   // namespace f4m_141825d50

// @f4 0x141825da0
namespace f4m_141825da0 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_141825da0(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_141825da0

// @f4 0x141825df0
namespace f4m_141825df0 {
struct ArrayHeader_141825df0
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_1414d72a0(void* allocator, ArrayHeader_141825df0* array, uint32_t newCapacity, uint32_t itemSize, int32_t shift);

void FUN_141825df0(ArrayHeader_141825df0* array, void* allocator, uint32_t count, int32_t shift)
{
    uint32_t newCapacity;

    if (shift != 0)
    {
        newCapacity = count + array->size;
    }
    else
    {
        uint32_t v = (count - 1) + array->size;
        v |= v >> 0x10;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(array->capacityBits & 0x3fffffff))
    {
        uint32_t local = newCapacity;
        FUN_1414d72a0(allocator, array, 0x10, 0, (int32_t)local);
    }
}
}   // namespace f4m_141825df0

// @f4 0x141825e60
namespace f4m_141825e60 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpConvexHullImpl { struct Vertex; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825e60
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHullImpl::Vertex*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHullImpl::Vertex* const& t);
}   // namespace f4m_141825e60

// @f4 0x141825eb0
namespace f4m_141825eb0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkgpConvexHull;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825eb0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHull*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHull* const& t);
}   // namespace f4m_141825eb0

// @f4 0x141825f00
namespace f4m_141825f00 {
struct TwoQwordEntry_141825f00
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_141825f00
{
    TwoQwordEntry_141825f00* data;
    int32_t size;
    uint32_t capacityBits;
};

void FUN_1414d7200(void* lock, void* owner, int size);

void FUN_141825f00(TwoQwordEntryArray_141825f00* array, void* lock, const TwoQwordEntry_141825f00* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x10);

    TwoQwordEntry_141825f00* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141825f00

// @f4 0x141825f60
namespace f4m_141825f60 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141825f60
{
    uint32_t value;
};

struct HashTable_141825f60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141825f60* FUN_141825f60(HashTable_141825f60* table, HashSlot_141825f60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141825f60

// @f4 0x141825fb0
namespace f4m_141825fb0 {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141825fb0
{
    uint32_t value;
};

struct HashTable_141825fb0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141825fb0* FUN_141825fb0(HashTable_141825fb0* table, HashSlot_141825fb0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141825fb0
