// src/f4staging/f4blk_141960000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141963200
namespace f4m_141963200 {
extern unsigned char DAT_14382a4d0[];

struct hkContainerHeapAllocator;

namespace hkgpMeshBase
{
    struct Edge
    {
        uint64_t unk00;
        uint64_t unk08;
    };
}

template <class T, class Allocator>
class hkInplaceArray
{
public:
    void pushBack(const T& e);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkContainerHeapAllocator& alloc, void* array, int elementSize);

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> m_edges;

        bool operator()(const hkgpMeshBase::Edge& e);
    };
}

// src: PC_PDB_2019 0x141963200
bool hkgpMesh::FanEdgeCollector::operator()(const hkgpMeshBase::Edge& e)
{
    if (m_edges.m_size == (m_edges.m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(*(hkContainerHeapAllocator*)DAT_14382a4d0, &m_edges, sizeof(hkgpMeshBase::Edge));
    }

    hkgpMeshBase::Edge* slot = m_edges.m_data + m_edges.m_size;
    if (slot != 0)
    {
        *slot = e;
    }
    ++m_edges.m_size;
    return true;
}
}   // namespace f4m_141963200

// @f4 0x141963260
namespace f4m_141963260 {
// hkgpMesh::SortByArea::operator() (0x141963260); minimal class copy, only the members used (PDB layouts: Triangle vertex ptrs at 0x10, Vertex position at 0x20)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        char m_rest[0x50];
    };
};

class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };
};

static __forceinline hkSimdFloat32 area(const hkgpMeshBase::Triangle* t)
{
    hkVector4f e0, e1, c;
    e0.setSub(t->m_vertices[1]->m_position, t->m_vertices[0]->m_position);
    e1.setSub(t->m_vertices[2]->m_position, t->m_vertices[0]->m_position);
    c.setCross(e0, e1);
    return c.length<3>();
}

bool hkgpMesh::SortByArea::operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const
{
    hkSimdFloat32 ab, aa;
    ab = area(b);
    aa = area(a);
    return aa.isGreater(ab);
}
}   // namespace f4m_141963260

// @f4 0x141963390
namespace f4m_141963390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141962360(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141963390(void* self, uint32_t flags) {
    FUN_141962360(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x48);
    }
    return self;
}
}   // namespace f4m_141963390

// @f4 0x1419633e0
namespace f4m_1419633e0 {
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

hkArr* target_1419633e0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x20);
    }
    return self;
}
}   // namespace f4m_1419633e0

// @f4 0x141963460
namespace f4m_141963460 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t auiTlsIndex);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t aiNumBytes);
    virtual void BlockFree(void* apPtr, int32_t aiNumBytes);
    virtual void* BufAlloc(int32_t& ariReqNumBytesInOut);
    virtual void BufFree(void* apPtr, int32_t aiNumBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

inline hkMemoryAllocator& GetHeapAllocator() {
    return DAT_14382a4d0;
}

struct hkMemoryRouter {
    uint8_t ucPad00[0x58];
    hkMemoryAllocator* pHeap;
};

struct EdgeDataBox {
    uint8_t ucData[0x20];
};

struct InnerBucketArray {
    EdgeDataBox* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;

    void ClearAndDeallocate() {
        iSize = 0;
        if ((uiCapacityAndFlags & 0x80000000u) == 0) {
            GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(EdgeDataBox)));
        }
        pData = 0;
        uiCapacityAndFlags = 0x80000000u;
    }
};

template <class T>
inline void DestructArray(T* apData, int32_t aiCount) {
    for (int32_t i = aiCount - 1; i >= 0; --i) {
        apData[i].ClearAndDeallocate();
    }
}

struct HashTableBuckets {
    InnerBucketArray* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;
    uint64_t uiPad10;

    void* FUN_141963460(uint32_t auiFlags);
};

void* HashTableBuckets::FUN_141963460(uint32_t auiFlags) {
    InnerBucketArray* pBuckets = pData;
    for (int32_t i = iSize - 1; i >= 0; --i) {
        pBuckets[i].ClearAndDeallocate();
    }
    iSize = 0;
    if ((uiCapacityAndFlags & 0x80000000u) == 0) {
        GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(InnerBucketArray)));
    }
    pData = 0;
    uiCapacityAndFlags = 0x80000000u;
    if (auiFlags & 1) {
        hkMemoryRouter* pRouter = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        pRouter->pHeap->BlockFree(this, sizeof(HashTableBuckets));
    }
    return this;
}
}   // namespace f4m_141963460

// @f4 0x141963560
namespace f4m_141963560 {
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

hkArr* target_141963560(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141963560

// @f4 0x1419635e0
namespace f4m_1419635e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocatorImpl DAT_14382a4d0;
extern unsigned long DAT_145b02960;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return DAT_14382a4d0;
    }
};

struct hkgpMeshBase {
    struct Edge {
        uint8_t data[0x10];
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {};

// src: PC_PDB_2019 0x1419635e0
void* FUN_1419635e0(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>* self, unsigned int flags) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(self).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkgpMeshBase::Edge)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(self, static_cast<int>(sizeof(*self)));
    }
    return self;
}
}   // namespace f4m_1419635e0

// @f4 0x141963660
namespace f4m_141963660 {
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

hkArr* target_141963660(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141963660

// @f4 0x1419636e0
namespace f4m_1419636e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkMemoryRouterAllocator
{
public:
    virtual ~hkMemoryRouterAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryRouterAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryRouterAllocator* m_heap;          // 0x58
};

namespace hkgpMesh {
struct SingleEdge
{
    char data[40];
};
}

template <class T, class Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray() throw()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    void operator delete(void* p, size_t) throw()
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 16);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

typedef hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> EdgeArray_1419636e0;

// src: PC_PDB_2019 0x1419636e0
void* FUN_1419636e0(EdgeArray_1419636e0* self, unsigned int flags) throw()
{
    self->~EdgeArray_1419636e0();
    if (flags & 1)
        EdgeArray_1419636e0::operator delete(self, sizeof(*self));
    return self;
}
}   // namespace f4m_1419636e0

// @f4 0x141963760
namespace f4m_141963760 {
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

hkArr* target_141963760(hkArr* self, uint32_t flags) {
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
}   // namespace f4m_141963760

// @f4 0x1419637e0
namespace f4m_1419637e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_14382a4d0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1416dc570(uint64_t);
extern void FUN_1416dc710(uint64_t, uint64_t);

int64_t FUN_1419637e0(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  FUN_1416dc710((uint64_t)(argument1), (uint64_t)(DAT_14382a4d0));
  FUN_1416dc570((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_1419637e0

// @f4 0x141963840
namespace f4m_141963840 {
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
extern unsigned char DAT_142de0ff0[];
void FUN_141961010(void*);
void FUN_1419610f0(void*);
void FUN_141975720(void*, int);
void FUN_141975840(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* FUN_141963840(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142de0ff0;
    FUN_141975720(&apArg1->m28, apArg2);
    FUN_141961010(&apArg1->m28);
    FUN_141975840(&apArg1->m10);
    FUN_1419610f0(&apArg1->m10);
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
}   // namespace f4m_141963840

// @f4 0x141963980
namespace f4m_141963980 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x17];
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
    uint8_t pad60[0x400];
    unsigned char m460; // +0x460
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de0ff0[];
extern unsigned char DAT_142de1020[];
extern unsigned char DAT_14382a4d0[];
void* FUN_141961010(void*);
void* FUN_1419610f0(void*);
void* FUN_1419611d0(void*);
void* FUN_141975720(void*);
void* FUN_141975840(void*);
void* FUN_141975a50(Object*, unsigned char);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* FUN_141963980(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142de1020;
    FUN_141975a50(apArg1, 1);
    FUN_1419611d0(&apArg1->m460);
    int value3 = apArg1->m5c;
    apArg1->m58 = 0;
    if (value3 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m50, (value3 & 0x3fffffff) * 0x10);
    }
    apArg1->m50 = 0;
    apArg1->m5c = 0x80000000;
    (&apArg1->m10)[0] = DAT_142de0ff0;
    FUN_141975720(&apArg1->m38);
    FUN_141961010(&apArg1->m38);
    FUN_141975840(&apArg1->m20);
    FUN_1419610f0(&apArg1->m20);
    apArg1->m10 = DAT_142c4a7c0;
    apArg1->m0 = DAT_142c4a7c0;
    int value12 = 0;
    if ((apArg2 & 1) != 0)
    {
        int value9 = 0xd00;
        if (apArg1->ma != 0xffff)
        {
            value9 = apArg1->ma;
        }
        Object3* result8 = (Object3*)TlsGetValue(DAT_145b02960);
        result8->m58->vf2(apArg1, value9);
        value12 = value9;
    }
    return apArg1;
}
}   // namespace f4m_141963980

// @f4 0x141963a80
namespace f4m_141963a80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141962150(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141963a80(void* self, uint32_t flags) {
    FUN_141962150(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace f4m_141963a80

// @f4 0x141963ad0
namespace f4m_141963ad0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de0e88[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141963ad0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de0e88);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_141963ad0

// @f4 0x141963b10
namespace f4m_141963b10 {
void FUN_140003110(void *object);

extern void *DAT_142de0eb0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_141963b10(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142de0eb0;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_141963b10

// @f4 0x141963b40
namespace f4m_141963b40 {
extern const void* const DAT_142de0eb0[];
void FUN_140003110(void* storage);

// src: RTTI IConvexOverlapImpl; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImpl(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142de0eb0;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_141963b40

// @f4 0x141963b70
namespace f4m_141963b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de0e88[];
void FUN_140003110(Object*, unsigned char);

void* FUN_141963b70(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142de0e88;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141963b70

// @f4 0x141963ba0
namespace f4m_141963ba0 {
void FUN_140003110(void*);
void FUN_141962360(void*, int);

void* FUN_141963ba0(void* apArg1, int apArg2)
{
    FUN_141962360(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141963ba0

// @f4 0x141963bd0
namespace f4m_141963bd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern unsigned long DAT_145b02960;  // hkMemoryRouter TLS slot

// src: Havok SDK
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char               pad00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl DAT_14382a4d0;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// The 64-byte element of this array.
struct hkArrayElement141963bd0
{
    float m_values[16];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: compiler-generated scalar deleting destructor of hkArray<hkArrayElement141963bd0>
void* ScalarDeletingDestructor(hkArray<hkArrayElement141963bd0>* array, unsigned int flags)
{
    array->~hkArray();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(array, sizeof(*array));
    return array;
}
}   // namespace f4m_141963bd0

// @f4 0x141963c50
namespace f4m_141963c50 {
extern const void* const DAT_142dbd3f8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI IConvexOverlapImplShapeInterface; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImplShapeInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142dbd3f8;
    if (flags & 1) {
        const uint32_t size = 8;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141963c50

// @f4 0x141963c90
namespace f4m_141963c90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142de0e88[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141963c90(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142de0e88);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace f4m_141963c90

// @f4 0x141963cd0
namespace f4m_141963cd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141947950(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141963cd0(hkObj* self, uint32_t flags) {
    FUN_141947950(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141963cd0

// @f4 0x141963d30
namespace f4m_141963d30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141963d30(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141963d30

// @f4 0x141963dc0
namespace f4m_141963dc0 {
// src: Havok (hkArrayBase<T>::_append(alloc, a, numElems) for a 8-byte element): reserves room (max(new size, twice
// the capacity) through hkArrayUtil::_reserve) when needed, copies the elements to the end and grows the size.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element141963dc0
{
    char data[0x8];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::copy)
template <class T>
inline void Copy141963dc0(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141963dc0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
        }
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase141963dc0<T>::_append(hkMemoryAllocator& alloc, const T* a, int numElems)
{
    int newSize = m_size + numElems;
    if (newSize > getCapacity())
        _reserve(alloc, newSize);
    Copy141963dc0(m_data + m_size, a, numElems);
    m_size = newSize;
}

template class hkArrayBase141963dc0<Element141963dc0>;
}   // namespace f4m_141963dc0

// @f4 0x141963e60
namespace f4m_141963e60 {
class hkMemoryAllocator {
public:
    void* vftable;
};

namespace hkgpMeshBase {
struct Edge {
    void* m_triangle;
    uint64_t m_index;
};
}

extern "C" void FUN_1414d7140(void* result, hkMemoryAllocator* alloc, void* array, int reqElem, int sizeElem);

template <typename T> class hkArrayBase;

template <> class hkArrayBase<hkgpMeshBase::Edge> {
public:
    hkgpMeshBase::Edge* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & 0x3fffffff;
    }

    void reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int cap2 = 2 * capacity;
            const int newCapacity = (n < cap2) ? cap2 : n;
            int result;
            FUN_1414d7140(&result, &alloc, this, newCapacity, sizeof(hkgpMeshBase::Edge));
        }
    }

    // Appends numtoinsert elements copied from a.
    void _append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert);
};

// src: PC_PDB_2019 0x141963e60
void hkArrayBase<hkgpMeshBase::Edge>::_append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity()) {
        reserve(alloc, newsize);
    }
    int64_t count = numtoinsert;
    hkgpMeshBase::Edge* const dest = m_data + m_size;
    if (numtoinsert > 0) {
        int64_t i = 0;
        do {
            if (dest + i) {
                dest[i] = a[i];
            }
            ++i;
            --count;
        } while (count != 0);
    }
    m_size = newsize;
}
}   // namespace f4m_141963e60

// @f4 0x141963f10
namespace f4m_141963f10 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141963f10(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141963f10(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141963f10

// @f4 0x141963f70
namespace f4m_141963f70 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141963f70(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141963f70(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141963f70

// @f4 0x141963fd0
namespace f4m_141963fd0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_141963fd0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_141963fd0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141963fd0
