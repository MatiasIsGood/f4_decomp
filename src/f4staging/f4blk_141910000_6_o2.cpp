// src/f4staging/f4blk_141910000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141916010
namespace f4m_141916010 {
int FUN_141916010(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141916010

// @f4 0x141916030
namespace f4m_141916030 {
int FUN_141916030(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141916030

// @f4 0x141916050
namespace f4m_141916050 {
int FUN_141916050(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141916050

// @f4 0x141916060
namespace f4m_141916060 {
// src: PC_PDB_2019 0x141916060

struct __declspec(align(16)) hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

class hknpHybridAabbTreeUtil
{
public:
    template <typename T>
    static void combine(const T& a, const T& b, T* __restrict c)
    {
        *c = a;
        c->m_max[0] = c->m_max[0] > b.m_max[0] ? c->m_max[0] : b.m_max[0];
        c->m_max[1] = c->m_max[1] > b.m_max[1] ? c->m_max[1] : b.m_max[1];
        c->m_max[2] = c->m_max[2] > b.m_max[2] ? c->m_max[2] : b.m_max[2];
        c->m_min[0] = c->m_min[0] < b.m_min[0] ? c->m_min[0] : b.m_min[0];
        c->m_min[1] = c->m_min[1] < b.m_min[1] ? c->m_min[1] : b.m_min[1];
        c->m_min[2] = c->m_min[2] < b.m_min[2] ? c->m_min[2] : b.m_min[2];
    }
};

template void hknpHybridAabbTreeUtil::combine<hkAabb16>(const hkAabb16& a, const hkAabb16& b, hkAabb16* __restrict c);
}   // namespace f4m_141916060

// @f4 0x1419160e0
namespace f4m_1419160e0 {
void FUN_1419160e0()
{
}
}   // namespace f4m_1419160e0

// @f4 0x1419160f0
namespace f4m_1419160f0 {
void FUN_1419160f0()
{
}
}   // namespace f4m_1419160f0

// @f4 0x141916100
namespace f4m_141916100 {
void FUN_141916100()
{
}
}   // namespace f4m_141916100

// @f4 0x141916110
namespace f4m_141916110 {
// src: PC_PDB_2019 0x141916110
// hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkAabb16
{
};

template <typename T0, typename T1, typename T2>
class hknpHybridAabbTree
{
public:
	struct Node
	{
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const** t, int n, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace f4m_141916110

// @f4 0x141916140
namespace f4m_141916140 {
// src: PC_PDB_2019 0x141916140

namespace hkTrait
{
    template <int V>
    struct TraitBool
    {
    };
}

struct __declspec(align(16)) hkAabb16
{
    short m_min[3];
    short m_max[3];
};

template <typename A, typename B, typename C>
struct __declspec(align(16)) OptimizeStruct
{
    A m_a;
    B m_b;
    C m_c;
};

struct hkArrayUtil
{
    template <typename T>
    static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal);
};

// Copy the prototype into each constructed element, skipping a null destination.
template <typename T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal)
{
    for (int64_t i = 0; i < n; ++i)
    {
        if (t)
        {
            *t = tcopy;
        }
        ++t;
    }
}

template void hkArrayUtil::constructWithCopy<OptimizeStruct<unsigned int, unsigned int, hkAabb16> >(
    OptimizeStruct<unsigned int, unsigned int, hkAabb16>* t, int n,
    OptimizeStruct<unsigned int, unsigned int, hkAabb16> const& tcopy, hkTrait::TraitBool<0> formal);
}   // namespace f4m_141916140

// @f4 0x141916170
namespace f4m_141916170 {
void FUN_141916170()
{
}
}   // namespace f4m_141916170

// @f4 0x141916180
namespace f4m_141916180 {
// src: PC_PDB_2019 (hkAabb16)
struct hkAabb16 {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hknpHybridAabbTree<Key,Value,Aabb>)
template <class Key, class Value, class Aabb>
class hknpHybridAabbTree {
public:
    // src: PC_PDB_2019 (hknpHybridAabbTree::LeafData)
    struct LeafData {
        uint8_t m_data[16];
    };

    // src: PC_PDB_2019 (hknpHybridAabbTree::PtrPair)
    struct PtrPair {
        uint8_t m_data[16];
    };
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141916180
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_141916180

// @f4 0x141916190
namespace f4m_141916190 {
// src: PC_PDB_2019 (hkAabb16)
struct hkAabb16 {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hknpHybridAabbTree<Key,Value,Aabb>)
template <class Key, class Value, class Aabb>
class hknpHybridAabbTree {
public:
    // src: PC_PDB_2019 (hknpHybridAabbTree::LeafData)
    struct LeafData {
        uint8_t m_data[16];
    };

    // src: PC_PDB_2019 (hknpHybridAabbTree::PtrPair)
    struct PtrPair {
        uint8_t m_data[16];
    };
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141916190
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_141916190

// @f4 0x1419161a0
namespace f4m_1419161a0 {
void FUN_1419161a0()
{
}
}   // namespace f4m_1419161a0

// @f4 0x1419161b0
namespace f4m_1419161b0 {
// src: PC_PDB_2019 0x1419161b0

struct hkAabb16
{
    uint16_t m_min[4];
    uint16_t m_max[4];
};

int32_t FUN_1419161b0(const hkAabb16& aabb, const int* point)
{
    int c[3];
    c[0] = (aabb.m_max[0] >> 1) + (aabb.m_min[0] >> 1);
    c[1] = (aabb.m_max[1] >> 1) + (aabb.m_min[1] >> 1);
    c[2] = (aabb.m_max[2] >> 1) + (aabb.m_min[2] >> 1);
    const int dx = c[0] - point[0];
    const int dy = c[1] - point[1];
    const int dz = c[2] - point[2];
    return dx * dx + (dy * dy + dz * dz);
}
}   // namespace f4m_1419161b0

// @f4 0x141916200
namespace f4m_141916200 {
// FUN_141916200: adds a byte offset to a buffer pointer.
char* FUN_141916200(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_141916200

// @f4 0x141916990
namespace f4m_141916990 {
template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkAabb16 { unsigned short m_data[8]; };

template <class Key, class Value, class Aabb>
class hknpHybridAabbTree
{
public:
    struct LeafData { char pad[4]; };
    struct NodeManager
    {
        hkArray<char> m_nodes;          // 0x00
        hkArray<char> m_freeNodes;      // 0x10
    };

    hknpHybridAabbTree(int numObjPerLeaf);
    void clear();

    NodeManager m_nodeManager;                  // 0x00
    unsigned int m_rootNodeIdx;                 // 0x20
    int m_numLeaves;                            // 0x24
    int m_numObjects;                           // 0x28
    char pad2c[4];
    hkArray<LeafData> m_leafDatas;              // 0x30
    hkArray<unsigned int> m_freeLeafDataIdx;    // 0x40
    int m_numObjPerLeaf;                        // 0x50
};

// src: PC_PDB_2019 0x141916990
template <class Key, class Value, class Aabb>
hknpHybridAabbTree<Key, Value, Aabb>::hknpHybridAabbTree(int numObjPerLeaf)
    : m_rootNodeIdx(0x7fffffff), m_numObjPerLeaf(numObjPerLeaf)
{
    clear();
}

template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::hknpHybridAabbTree(int numObjPerLeaf);
}   // namespace f4m_141916990

// @f4 0x141916a60
namespace f4m_141916a60 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916a60)

struct hkMemoryAllocator_141916a60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141916a60 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141916a60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916a60*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916a60<Elem_141916a60>;
}   // namespace f4m_141916a60

// @f4 0x141916ac0
namespace f4m_141916ac0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916ac0)

struct hkMemoryAllocator_141916ac0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141916ac0 {
    uint64_t f[64];
};

template <typename T>
struct hkArray_141916ac0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916ac0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916ac0<Elem_141916ac0>;
}   // namespace f4m_141916ac0

// @f4 0x141916b20
namespace f4m_141916b20 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916b20)

struct hkMemoryAllocator_141916b20 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141916b20 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141916b20 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916b20*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916b20<Elem_141916b20>;
}   // namespace f4m_141916b20

// @f4 0x141916b80
namespace f4m_141916b80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916b80)

struct hkMemoryAllocator_141916b80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141916b80 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141916b80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916b80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916b80<Elem_141916b80>;
}   // namespace f4m_141916b80

// @f4 0x141916c20
namespace f4m_141916c20 {
// src: PC_PDB_2019 0x141916c20

extern char DAT_14382a4d0[];

class GlobalAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class InplaceArray {
public:
    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141916c20(InplaceArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        GlobalAllocator* allocator = reinterpret_cast<GlobalAllocator*>(DAT_14382a4d0);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141916c20

// @f4 0x141916c80
namespace f4m_141916c80 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916c80)

struct hkMemoryAllocator_141916c80 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141916c80 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141916c80 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916c80*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916c80<Elem_141916c80>;
}   // namespace f4m_141916c80

// @f4 0x141916ce0
namespace f4m_141916ce0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916ce0)

struct hkMemoryAllocator_141916ce0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141916ce0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141916ce0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141916ce0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141916ce0<Elem_141916ce0>;
}   // namespace f4m_141916ce0

// @f4 0x141916d40
namespace f4m_141916d40 {
// src: placeholder name for hkLocalArray destructor FUN_141916d40 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141916d40 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141916d40();
};
hkLocalArrayStub_141916d40::~hkLocalArrayStub_141916d40()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141916d40

// @f4 0x141916ea0
namespace f4m_141916ea0 {
extern unsigned char DAT_14382a4d0[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

struct hkAabb16
{
    uint8_t data[16];
};

struct hknpHybridAabbTree_Node
{
    uint8_t data[32];
};

struct hknpHybridAabbTree_NodeManager
{
    hkArray<hknpHybridAabbTree_Node> m_nodes;
    hkArray<unsigned int> m_freeList;
};

// src: PC_PDB_2019 0x141916ea0
void FUN_141916ea0(hknpHybridAabbTree_NodeManager* self)
{
    self->m_freeList.clearAndDeallocate();
    self->m_nodes.clearAndDeallocate();
}
}   // namespace f4m_141916ea0

// @f4 0x141916f50
namespace f4m_141916f50 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_141916f50()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_141916f50

// @f4 0x141916fd0
namespace f4m_141916fd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_141916fd0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_141916fd0
