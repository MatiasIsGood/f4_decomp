// src/f4staging/f4blk_1415e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1415e86f0
namespace f4m_1415e86f0 {
struct hknpCollisionQueryContext
{
    const struct hknpCollisionQueryDispatcherBase* m_dispatcher;
    const struct hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_numBitsUsed; // inferred key-path layout
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const struct hknpBody*> m_body;
    hkPadSpu<const class hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const struct hknpShapeKeyMask*> m_shapeKeyMask;
};

struct hknpAabbQuery;
class hknpCollisionQueryCollector;
class hknpCompressedMeshShape;
struct hknpQueryFilterData;

namespace hkcdStaticTree
{
    struct Codec3Axis5;
    class DynamicStorage5
    {
    public:
        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    template <class Storage>
    struct Tree : Storage
    {
        hkAabb m_domain;
    };
}

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    struct Primitive;
    struct Section;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
};

struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hkcdSimdTree
{
    struct LeafCollector
    {
        virtual ~LeafCollector();
    };
};

extern const __declspec(align(16)) float DAT_14382ab70[4]; // invBitScalesBuffer

template <class Config, class DataRun>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
    // Decoder member names inferred from their use when entering a mesh section.
    struct Decoder
    {
        CodecParameters m_meshParams;
        CodecParameters m_sectionParams;
        const hkcdStaticMeshTree* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_cachedSectionIndex;
        int m_sectionIndex;

        // Name inferred from the mesh bounds and quantization factors.
        static void getCodecParameters(const hkAabb& domain, CodecParameters& params)
        {
            hkVector4f invBitScales;
            invBitScales.load<4>(DAT_14382ab70);
            domain.getExtents(params.m_scale);
            params.m_offset = domain.m_min;
            params.m_scale.mul(invBitScales);
        }

        void initialize(const hkcdStaticMeshTree* mesh)
        {
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_dataRuns = 0;
            m_numPackedVertices = 0;
            m_cachedSectionIndex = m_sectionIndex = -1;
            getCodecParameters(mesh->m_domain, m_meshParams);
        }
    };

    struct BaseUnaryQuery : Decoder {};
};

template <class Packed, class Shared, int X, int Y> struct hkcdStaticMeshTreeCommonConfig;
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

struct hknpCompressedMeshShapeTree : MeshTree {};

struct hknpCompressedMeshShapeInternals
{
    struct BaseUnaryQuery : MeshTree::BaseUnaryQuery
    {
        int m_keyShift;
        const hknpShapeKeyMask* m_shapeKeyMask;

        void initialize(const hknpCompressedMeshShapeTree* mesh, const hknpShapeKeyMask* mask)
        {
            MeshTree::BaseUnaryQuery::initialize(mesh);
            m_keyShift = 32 - mesh->m_bitsPerKey;
            m_shapeKeyMask = mask;
        }
    };

    template <class T>
    struct AabbOverlaps : hkcdSimdTree::LeafCollector, BaseUnaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpCompressedMeshShape* m_targetShape;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkPadSpu<T*> m_collector;

        void initialize(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                        const hknpCompressedMeshShape&, const hknpCompressedMeshShapeTree*,
                        const hknpShapeQueryInfo&, const hknpQueryFilterData&, T*);
    };

    typedef hkArray<unsigned int, hkContainerHeapAllocator> KeyArray;
};

// src: PC_PDB_2019 0x1415e86f0
template <>
void hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::initialize(
    hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpCompressedMeshShape& targetShape, const hknpCompressedMeshShapeTree* mesh,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector)
{
    BaseUnaryQuery::initialize(mesh, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShape = &targetShape;
    m_targetShapeInfo = &targetShapeInfo;
    m_shapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_collector = collector;
}
}   // namespace f4m_1415e86f0

// @f4 0x1415e8980
namespace f4m_1415e8980 {
extern __declspec(align(16)) __m128 DAT_14382ab70;

int FUN_1415e8980(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;

    unsigned int v1006;
    unsigned int v1012;
    __int64 v1013;
    __int64 v1015;
    __int64 v1016;

    v1002 = (__int64)((__int64)(a4));
    v1004 = (unsigned int)((unsigned int)0);
    v1003 = (__int64)((__int64)(a5));
    __int64 v1005;
    v1005 = (__int64)(*(__int64*)((char*)(v1003) + 40));
    *(__int64*)((char*)((__int64)(a0)) + 72) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 80) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 88) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 96) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 104) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 112) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(a0)) + 64) = (__int64)(v1002);
    *(int*)((char*)((__int64)(a0)) + 120) = (int)((unsigned int)(v1004));
    *(__int64*)((char*)((__int64)(a0)) + 124) = (__int64)((__int64)(-1));
    v1006 = (unsigned int)((int)32);
    __m128 scale = (__m128)((__m128)(DAT_14382ab70));
    *(__m128*)((char*)((__int64)(a0)) + 16) = _mm_sub_ps(*(__m128*)((char*)(v1002) + 32), *(__m128*)((char*)(v1002) + 16));
    *(__m128*)((char*)((__int64)(a0))) = *(__m128*)((char*)(v1002) + 16);
    *(__m128*)((char*)((__int64)(a0)) + 16) = _mm_mul_ps(scale, *(__m128*)((char*)((__int64)(a0)) + 16));
    v1012 = (unsigned int)(v1006 - (unsigned int)*(int*)((char*)(v1002) + 52));
    *(__int64*)((char*)((__int64)(a0)) + 152) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)(a0)) + 0xa0) = (__int64)((__int64)(a1));
    *(int*)((char*)((__int64)(a0)) + 144) = (int)(v1012);
    *(__int64*)((char*)((__int64)(a0)) + 168) = (__int64)((__int64)(a2));
    *(__int64*)((char*)((__int64)(a0)) + 176) = (__int64)((__int64)(a3));
    v1013 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
    *(__int64*)((char*)((__int64)(a0)) + 192) = (__int64)(v1003);
    *(__int64*)((char*)((__int64)(a0)) + 184) = (__int64)(v1013);
    v1015 = (__int64)((__int64)(a6));
    *(__int64*)((char*)((__int64)(a0)) + 200) = (__int64)(v1015);
    v1016 = (__int64)((__int64)(a7));
    *(__int64*)((char*)((__int64)(a0)) + 208) = (__int64)(v1016);
    unsigned int v1017;
    v1017 = (unsigned int)(*(int*)((char*)((__int64)(a2)) + 80));
    *(int*)((char*)((__int64)(a0)) + 216) = (int)(v1017);
    return (int)((int)(v1017));
}
}   // namespace f4m_1415e8980

// @f4 0x1415e8cb0
namespace f4m_1415e8cb0 {
// Always true (a trivial override).
bool FUN_1415e8cb0()
{
    return true;
}
}   // namespace f4m_1415e8cb0

// @f4 0x1415e8cc0
namespace f4m_1415e8cc0 {
// One primitive of a compressed mesh: up to four vertex indices.  A triangle repeats its last index, a custom
// primitive repeats it twice, and the bytes DE AD DE AD mark an unused slot.
struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };

    Type getType() const
    {
        const int b = m_indices[1];
        const int c = m_indices[2];
        const int d = m_indices[3];
        if (d == c) {
            return c == b ? CUSTOM : TRIANGLE;
        }
        if (m_indices[0] == 0xDE && b == 0xAD && c == 0xDE && d == 0xAD) {
            return INVALID;
        }
        return QUAD;
    }

    uint8_t m_indices[4];
};

// The part of a compressed mesh that holds its primitives.
struct MeshSection {
    bool FUN_1415e8cc0(int32_t index) const;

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
    Primitive* m_primitives;
};

// Whether the primitive at the index is a triangle or a quad: the two types that follow INVALID.
bool MeshSection::FUN_1415e8cc0(int32_t index) const
{
    return static_cast<uint32_t>(m_primitives[index].getType() - Primitive::TRIANGLE) <= 1;
}
}   // namespace f4m_1415e8cc0

// @f4 0x1415e8d30
namespace f4m_1415e8d30 {
class hkcdStaticMeshTreeBase {
public:
    bool getKeyFilter(const hkArray<hkUint32, hkContainerHeapAllocator>& filter, hkUint32 key) const;
};

struct hknpCompressedMeshShapeTree {
    unsigned char treeStoragePrefix[0x10];
    hkcdStaticMeshTreeBase m_meshTree;
};

class hknpShape : public hkReferencedObject {
public:
    unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }

private:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
};

class hknpCompositeShape : public hknpShape {};

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    unsigned char precedingTree[0x60 - sizeof(hknpCompositeShape)];
    const hknpCompressedMeshShapeTree* m_tree;
};

struct hknpShapeKeyMask : hkBaseObject {
    virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
    virtual int calcSize() const = 0;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask : hknpShapeKeyMask {
    bool isShapeKeyEnabled(hkUint32 key) const override;

    const hknpCompressedMeshShape* m_shape;
    hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
};
}

// src: PC_PDB_2019 0x1415e8d30
bool hknpCompressedMeshShapeInternals::KeyMask::isShapeKeyEnabled(hkUint32 key) const
{
    const hknpCompressedMeshShapeTree* tree = m_shape->m_tree;
    const unsigned char shift = static_cast<unsigned char>(32 - m_shape->getNumShapeKeyBits());
    const hkUint32 index = (key >> shift) & ((1u << m_shape->getNumShapeKeyBits()) - 1);
    return tree->m_meshTree.getKeyFilter(m_filter, index);
}
}   // namespace f4m_1415e8d30

// @f4 0x1415e8d70
namespace f4m_1415e8d70 {
// src: PC_PDB_2019 0x1415e8d70
struct hkSimdFloat32
{
    __m128 m_real;
};

unsigned int FUN_1415e8d70(hkSimdFloat32 const* this_ptr)
{
    return _mm_movemask_ps(this_ptr->m_real);
}
}   // namespace f4m_1415e8d70

// @f4 0x1415e8d80
namespace f4m_1415e8d80 {
// src: PC_PDB_2019 0x1415e8d80

class BitSetOwner
{
public:
    char cPad0[0x80];
    unsigned int* pBits;         // 0x80
    char cPad1[8];
    unsigned int uiCount;        // 0x90

    int IsSet(int aiIndex) const;
};

int BitSetOwner::IsSet(int aiIndex) const
{
    if (this->uiCount != 0)
    {
        if (((this->pBits[aiIndex >> 5] >> (aiIndex & 0x1F)) & 1) != 0)
            return 1;
    }

    return 0;
}
}   // namespace f4m_1415e8d80

// @f4 0x1415e8dc0
namespace f4m_1415e8dc0 {
// src: PC_PDB_2019 0x1415e8dc0
struct BitWords { unsigned int m_words[8]; };
struct Shape {
    char m_gap0[0x80];
    BitWords* m_data;
    char m_gap1[8];
    unsigned int m_count;
};

unsigned int isTriangleInterior(Shape const* s, unsigned int k)
{
    if (s->m_count != 0)
    {
        unsigned int bit = k & 0x1f;
        __int64 idx = (__int64)(int)k >> 5;
        unsigned int w = s->m_data->m_words[idx];
        w >>= bit;
        if (w & 1) return 1;
    }
    return 0;
}
}   // namespace f4m_1415e8dc0

// @f4 0x1415e8e00
namespace f4m_1415e8e00 {
// src: PC_PDB_2019 0x1415e8e00

class BitSetOwner
{
public:
    char cPad0[0x68];
    unsigned int* pBits;         // 0x68
    char cPad1[8];
    unsigned int uiCount;        // 0x78

    int IsSet(unsigned int auiIndex) const;
};

int BitSetOwner::IsSet(unsigned int auiIndex) const
{
    if (this->uiCount != 0)
    {
        int iBit = auiIndex >> 1;

        if (((this->pBits[iBit >> 5] >> (iBit & 0x1F)) & 1) != 0)
            return 1;
    }

    return 0;
}
}   // namespace f4m_1415e8e00

// @f4 0x1415e8e30
namespace f4m_1415e8e30 {
class hkBitField {
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 0x1f)) & 1; }
    struct { uint32_t* m_data; int m_size; int m_capacityAndFlags; } m_words;   // 00
    int m_numBits;                                                             // 10
};
class hknpCompressedMeshShape {
public:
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
    uint64_t unk58;
    uint64_t unk60;
    hkBitField m_quadIsFlat;   // 68
};
namespace hknpCompressedMeshShapeInternals {
    unsigned isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, unsigned key);
}

// src: PC_PDB_2019 0x1415e8e30
unsigned hknpCompressedMeshShapeInternals::isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, unsigned key) {
    if (shape->m_quadIsFlat.m_numBits != 0 && shape->m_quadIsFlat.get(key >> 1))
        return 1;
    return 0;
}
}   // namespace f4m_1415e8e30

// @f4 0x1415e8e60
namespace f4m_1415e8e60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BuildGeometryProvider
{
public:
    int FUN_1415e8e60(int index) const;

    unsigned char unknown000[0x20];
    uint32_t* bits;
};

int BuildGeometryProvider::FUN_1415e8e60(int index) const
{
    return (bits[index >> 5] >> (index & 31)) & 1;
}
}   // namespace f4m_1415e8e60

// @f4 0x1415e8e80
namespace f4m_1415e8e80 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1415e8e80(Object* apArg1)
{
    return ((apArg1->m0 & 0xc0000000) != 0xc0000000);
}
}   // namespace f4m_1415e8e80

// @f4 0x1415e8ea0
namespace f4m_1415e8ea0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x9c];
    unsigned char m9c; // +0x9c
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_1415e8ea0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m9c;
    return apArg2;
}
}   // namespace f4m_1415e8ea0

// @f4 0x1415e8eb0
namespace f4m_1415e8eb0 {
// A query that always answers "nothing went wrong".
// src: PC_PDB_2019 0x1415e8eb0
extern "C" bool FUN_1415e8eb0()
{
    return true;
}
}   // namespace f4m_1415e8eb0

// @f4 0x1415e8ec0
namespace f4m_1415e8ec0 {
// addr: 0x1415e8ec0
// src: Fallout 4 PC compressed mesh data layout

// The key mask object holds a pointer to its data at offset 8. The data byte at
// offset 0x12 is the number of bits used by the key part; the remaining high
// bits of the key select the mask part.
int FUN_1415e8ec0(const unsigned char* self, unsigned int key)
{
    const unsigned char* data = *reinterpret_cast<const unsigned char* const*>(self + 8);
    const unsigned char shift = static_cast<unsigned char>(32u - data[0x12]);
    return static_cast<int>((key >> shift) & ((1u << data[0x12]) - 1u));
}
}   // namespace f4m_1415e8ec0

// @f4 0x1415e8ee0
namespace f4m_1415e8ee0 {
namespace hkcdStaticMeshTreeBase { struct Section; }
struct hknpCompressedMeshShapeTree;

namespace hknpCompressedMeshShapeInternals {
struct ShapeCastQueryBase
{
    void leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to) const;
};

// src: PC_PDB_2019 0x1415e8ee0
void ShapeCastQueryBase::leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to) const
{
}
}
}   // namespace f4m_1415e8ee0

// @f4 0x1415e8ef0
namespace f4m_1415e8ef0 {
namespace hkcdStaticMeshTreeBase { struct Section; }
struct hknpCompressedMeshShapeTree;
struct hkcdRay;

namespace hknpCompressedMeshShapeInternals {
struct RayCastQueryBase
{
    void leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to, const hkcdRay& ray) const;
};

// src: PC_PDB_2019 0x1415e8ef0
void RayCastQueryBase::leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to, const hkcdRay& ray) const
{
}
}
}   // namespace f4m_1415e8ef0

// @f4 0x1415e8f00
namespace f4m_1415e8f00 {
// Closing a binary-query section leaves the shared subtree state alone.
// src: PC_PDB_2019 0x1415e8f00
extern "C" void FUN_1415e8f00()
{
}
}   // namespace f4m_1415e8f00

// @f4 0x1415e8f10
namespace f4m_1415e8f10 {
struct MeshTreeSection;
struct MeshTreeBinaryQuery
{
    void FUN_1415e8f10(const MeshTreeSection& sectionA, const void* meshA, const MeshTreeSection& sectionB, const void* meshB) const;
};

void MeshTreeBinaryQuery::FUN_1415e8f10(const MeshTreeSection&, const void*, const MeshTreeSection&, const void*) const
{
}
}   // namespace f4m_1415e8f10

// @f4 0x1415e8f20
namespace f4m_1415e8f20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CodecParameters
{
    __m128 unknown000;
    __m128 unknown010;
};

void FUN_1415e8f20(CodecParameters* object, const float* const source)
{
    object->unknown000 = _mm_loadu_ps(source);
    __m128 lo = _mm_castpd_ps(_mm_load_sd((const double*)(source + 3)));
    __m128 hi = _mm_load_ss(source + 5);
    object->unknown010 = _mm_movelh_ps(lo, hi);
    _mm_store_si128((__m128i*)&object->unknown010, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(object->unknown010), 4), 4));
}
}   // namespace f4m_1415e8f20
