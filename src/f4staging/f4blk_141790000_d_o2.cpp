// src/f4staging/f4blk_141790000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14179d650
namespace f4m_14179d650 {
// src: name from the game PDB 1.10.155 (hkcdIntersectRayAabbBundle); hkcdRay layout from the PDB
// hkcdIntersectRayAabbBundle (0x14179d650); follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:176-207 and Common/Base/Math/Vector/hkFourTransposedPointsf.inl (setSub/setMulC/setMin/setMax)

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};

class hkFourTransposedPointsf
{
public:
	// default constructor left implicit (the SDK ctor at hkFourTransposedPointsf.h:28 zeroes the vertices; the game function does not)
	inline void setSub(const hkFourTransposedPointsf& v, const hkVector4f& a);
	inline void setMulC(const hkFourTransposedPointsf& v, const hkVector4f& a);
	inline void setMin(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a);
	inline void setMax(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a);
	hkVector4f m_vertices[3];
};

// hkFourTransposedPointsf.inl:84-93
inline void hkFourTransposedPointsf::setSub(const hkFourTransposedPointsf& v, const hkVector4f& a)
{
	hkVector4f ax; ax.setAll(a.getComponent<0>());
	hkVector4f ay; ay.setAll(a.getComponent<1>());
	hkVector4f az; az.setAll(a.getComponent<2>());
	m_vertices[0].setSub(v.m_vertices[0], ax);
	m_vertices[1].setSub(v.m_vertices[1], ay);
	m_vertices[2].setSub(v.m_vertices[2], az);
}

// hkFourTransposedPointsf.inl:123-132
inline void hkFourTransposedPointsf::setMulC(const hkFourTransposedPointsf& v, const hkVector4f& a)
{
	hkVector4f ax; ax.setAll(a.getComponent<0>());
	hkVector4f ay; ay.setAll(a.getComponent<1>());
	hkVector4f az; az.setAll(a.getComponent<2>());
	m_vertices[0].setMul(v.m_vertices[0], ax);
	m_vertices[1].setMul(v.m_vertices[1], ay);
	m_vertices[2].setMul(v.m_vertices[2], az);
}

// hkFourTransposedPointsf.inl:155-160
inline void hkFourTransposedPointsf::setMin(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a)
{
	m_vertices[0].setMin(v.m_vertices[0], a.m_vertices[0]);
	m_vertices[1].setMin(v.m_vertices[1], a.m_vertices[1]);
	m_vertices[2].setMin(v.m_vertices[2], a.m_vertices[2]);
}

// hkFourTransposedPointsf.inl:162-167
inline void hkFourTransposedPointsf::setMax(const hkFourTransposedPointsf& v, const hkFourTransposedPointsf& a)
{
	m_vertices[0].setMax(v.m_vertices[0], a.m_vertices[0]);
	m_vertices[1].setMax(v.m_vertices[1], a.m_vertices[1]);
	m_vertices[2].setMax(v.m_vertices[2], a.m_vertices[2]);
}

// hkcdIntersectRayAabb.inl:166-188
inline hkVector4fComparison hkcdRayDirectionAabbBundleIntersect(const hkVector4f& rayInvDirection, const hkFourTransposedPointsf& aabbMin, const hkFourTransposedPointsf& aabbMax, const hkVector4f& fraction)
{
	hkFourTransposedPointsf dNearTemp;	dNearTemp.setMulC(aabbMin, rayInvDirection);
	hkFourTransposedPointsf dFarTemp;	dFarTemp.setMulC(aabbMax, rayInvDirection);

	hkFourTransposedPointsf dNear;	dNear.setMin(dNearTemp, dFarTemp);
	hkFourTransposedPointsf dFar;	dFar.setMax(dNearTemp, dFarTemp);

	hkVector4f nearYZ;	nearYZ.setMax(dNear.m_vertices[1], dNear.m_vertices[2]);
	hkVector4f farYZ;	farYZ.setMin(dFar.m_vertices[1], dFar.m_vertices[2]);
	hkVector4f nearX;	nearX.setMax(dNear.m_vertices[0], hkVector4f::getZero());
	hkVector4f farX;	farX.setMin(dFar.m_vertices[0], fraction);

	nearX.setMax(nearX, nearYZ);
	farX.setMin(farX, farYZ);

	return nearX.lessEqual(farX);
}

// hkcdIntersectRayAabb.inl:200-207
hkVector4fComparison hkcdIntersectRayAabbBundle(const hkcdRay& ray, const hkFourTransposedPointsf& aabbMin, const hkFourTransposedPointsf& aabbMax, const hkVector4f& fraction)
{
	hkFourTransposedPointsf relMin; relMin.setSub(aabbMin, ray.m_origin);
	hkFourTransposedPointsf relMax; relMax.setSub(aabbMax, ray.m_origin);
	return hkcdRayDirectionAabbBundleIntersect(ray.m_invDirection, relMin, relMax, fraction);
}
}   // namespace f4m_14179d650

// @f4 0x14179d8c0
namespace f4m_14179d8c0 {
// src: PC_PDB_2019 0x14179d8c0

struct Aabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;

    static inline uint16_t max2(uint16_t a, uint16_t b) { return a > b ? a : b; }
    static inline uint16_t min2(uint16_t a, uint16_t b) { return a < b ? a : b; }

    inline void includePoint(const uint32_t (&p)[3]) {
        uint16_t x = (uint16_t)p[0];
        uint16_t y = (uint16_t)p[1];
        uint16_t z = (uint16_t)p[2];
        m_max[0] = max2(m_max[0], x);
        m_max[1] = max2(m_max[1], y);
        m_max[2] = max2(m_max[2], z);
        m_min[0] = min2(m_min[0], x);
        m_min[1] = min2(m_min[1], y);
        m_min[2] = min2(m_min[2], z);
    }
};

struct CenterElem {
    uint32_t unk00;
    uint32_t c[3];
};

void target_14179d8c0(const CenterElem* elems, int count, Aabb16* aabb) {
    for (int i = 0; i < count; ++i) {
        uint32_t center[3];
        center[0] = elems[i].c[0] >> 1;
        center[1] = elems[i].c[1] >> 1;
        center[2] = elems[i].c[2] >> 1;
        aabb->includePoint(center);
    }
}
}   // namespace f4m_14179d8c0

// @f4 0x14179db30
namespace f4m_14179db30 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x404];
    unsigned char m420; // +0x420
};

struct Object2
{
    int m0; // +0x0
};

void* FUN_14179aa80(void*, void*, void*, int, void*);

void FUN_14179db30(Object* apArg1, int apArg2)
{
    if (((*(int*)((uint8_t*)apArg1->m8 + (((__int64)apArg2 * 9) + ((__int64)apArg2 * 9)) * 8 + 0x6c)) + 1) != 0)
    {
        if (((uint8_t*)apArg1->m10 + (__int64)apArg1->m18 * 4) != 0)
        {
            Object2* sub = (Object2*)((uint8_t*)apArg1->m10 + (__int64)apArg1->m18 * 4);
            sub->m0 = apArg2;
        }
        ++apArg1->m18;
        if (apArg1->m18 == 0x100)
        {
            FUN_14179aa80(apArg1->m0, apArg1->m10, &apArg1->m420, 0x100, apArg1->m8);
            apArg1->m18 = 0;
        }
    }
}
}   // namespace f4m_14179db30

// @f4 0x14179dba0
namespace f4m_14179dba0 {
class hknpBody;

class hknpBroadPhase
{
public:
    virtual void optimize(hknpBody* bodyBuffer);
};

// src: PC_PDB_2019 0x14179dba0
void hknpBroadPhase::optimize(hknpBody* bodyBuffer)
{
}
}   // namespace f4m_14179dba0

// @f4 0x14179dbb0
namespace f4m_14179dbb0 {
// src: PC_PDB_2019 0x14179dbb0  void hkArrayBase<OptimizeStruct>::FUN_14179dbb0(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void FUN_14179dbb0(int numToRemove);
};

void hkArrayBase::FUN_14179dbb0(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbb0

// @f4 0x14179dbc0
namespace f4m_14179dbc0 {
// src: PC_PDB_2019 0x14179dbc0  void hkArrayBase<BuildWorkStruct>::FUN_14179dbc0(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void FUN_14179dbc0(int numToRemove);
};

void hkArrayBase::FUN_14179dbc0(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbc0

// @f4 0x14179dbd0
namespace f4m_14179dbd0 {
// src: PC_PDB_2019 0x14179dbd0  void hkArrayBase<UpdateWorkStruct>::FUN_14179dbd0(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void FUN_14179dbd0(int numToRemove);
};

void hkArrayBase::FUN_14179dbd0(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbd0

// @f4 0x14179dbe0
namespace f4m_14179dbe0 {
// src: PC_PDB_2019 0x14179dbe0  void hkArrayBase<UpdateWorkStruct>::FUN_14179dbe0(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void FUN_14179dbe0(int numToRemove);
};

void hkArrayBase::FUN_14179dbe0(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_14179dbe0

// @f4 0x14179dbf0
namespace f4m_14179dbf0 {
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

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return DAT_14382a4c8;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14179dbf0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned int, hkContainerTempAllocator>::pushBack(unsigned int const& e);
}   // namespace f4m_14179dbf0

// @f4 0x14179dc40
namespace f4m_14179dc40 {
// FUN_14179dc40: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_14179dc40(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_14179dc40(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_14179dc40(const uint64_t& t);
}   // namespace f4m_14179dc40

// @f4 0x14179dca0
namespace f4m_14179dca0 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry_1418a60a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1418a60a0
{
    Entry_1418a60a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4c8[];
void FUN_1414d7200(void*, void*, int);

void FUN_14179dca0(EntryArray_1418a60a0* array, const Entry_1418a60a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4c8, array, 0x20);

    Entry_1418a60a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_14179dca0

// @f4 0x14179dd00
namespace f4m_14179dd00 {
struct RecordArray_14179c500;

struct Object_14179dd00 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
};

struct EntryArray_14179dd00 {
    Object_14179dd00* items;   
    int32_t size;             
    uint32_t sizeAndFlags;    
};

extern uint32_t DAT_14382a4c8;
void FUN_1414d7200(void*,RecordArray_14179c500*,uint32_t);

void FUN_14179dd00(EntryArray_14179dd00* array, const Object_14179dd00* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4c8, (RecordArray_14179c500*)array, 0x18);

    Object_14179dd00* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk04 = entry->unk04;
        slot->unk08 = entry->unk08;
        slot->unk0c = entry->unk0c;
        slot->unk10 = entry->unk10;
        slot->unk14 = entry->unk14;
    }
    ++array->size;
}
}   // namespace f4m_14179dd00

// @f4 0x14179dd80
namespace f4m_14179dd80 {
struct hkAabb16 {
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct Node16 {
    hkAabb16 m_aabb;
    unsigned int m_data;
    unsigned int m_next;
    unsigned int m_pad[2];
};
struct HybridTree {
    Node16* m_nodes;
    unsigned char m_pad[24];
    unsigned int m_rootNodeIdx;
    unsigned char m_pad2[84 - 36];
};

// FUN_14179dd80: static queryAabb of the hybrid AABB tree
void FUN_14179dd80(const HybridTree* tree, unsigned int rootNodeIdx, const hkAabb16& queryVolume,
                   hkArray<unsigned int, hkContainerHeapAllocator>& leafIdxOut) throw()
{
    if (tree->m_rootNodeIdx == 0x7fffffff) {
        return;
    }
    hkInplaceArray<unsigned int, 128> stack;
    int iIdx = rootNodeIdx;
    for (;;) {
        const Node16& node = tree->m_nodes[iIdx];
        unsigned int d0 = (unsigned int)queryVolume.m_max[2] - node.m_aabb.m_min[2];
        unsigned int d1 = (unsigned int)node.m_aabb.m_max[2] - queryVolume.m_min[2];
        unsigned int d2 = *(const unsigned int*)&node.m_aabb.m_max[0] - *(const unsigned int*)&queryVolume.m_min[0];
        unsigned int d3 = *(const unsigned int*)&queryVolume.m_max[0] - *(const unsigned int*)&node.m_aabb.m_min[0];
        if (((d0 | d1 | d2 | d3) & 0x80008000) == 0) {
            iIdx = node.m_next;
            if (iIdx != 0x7fffffff) {
                unsigned int child = node.m_data;
                stack.pushBack(child);
                continue;
            }
            leafIdxOut.pushBack(node.m_data);
        }
        if (stack.isEmpty()) {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace f4m_14179dd80
