// src/f4staging/f4blk_140270000_5_f5_mbstarrayheap-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include <stdlib.h>
#include <new>
#include <emmintrin.h>

// @f4 0x1402751e0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1402751e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hknpShapeCollectorWithInplaceTriangle;
class hknpConvexShape;
class hknpCapsuleShape;
struct FlexTriangleMesh;

// src: Havok 2014.1.0 SDK, hknpShapeType (hk_classes.txt)
struct hknpShapeType
{
    enum Enum
    {
        CONVEX = 0,
        CONVEX_POLYTOPE = 1,
        SPHERE = 2,
        CAPSULE = 3,
        TRIANGLE = 4,
        COMPRESSED_MESH = 5,
        EXTERN_MESH = 6,
        STATIC_COMPOUND = 7,
        DYNAMIC_COMPOUND = 8,
        HEIGHT_FIELD = 9,
        COMPRESSED_HEIGHT_FIELD = 10,
        SCALED_CONVEX = 11,
        MASKED = 12,
        MASKED_COMPOUND = 13,
        LOD = 14,
        DUMMY = 15,
        USER_0 = 16,
        USER_1 = 17,
        USER_2 = 18,
        USER_3 = 19,
        NUM_SHAPE_TYPES = 20,
        INVALID = 21
    };
};

// src: Havok 2014.1.0 SDK, hknpShape (layout and virtual slots from the PDB
// record for this row); a private stand-in until include/ has the type.
// Unnamed slots are named by byte offset.
class hknpShape
{
  public:
    struct GetShapeKeysConfig
    {
        GetShapeKeysConfig() : unknown000(-1), unknown004(0), unknown008(0), unknown010(0) {}
        unsigned int unknown000;
        unsigned int unknown004;
        void *unknown008;
        unsigned int unknown010;
    };

    virtual ~hknpShape() {}
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual hknpShapeType::Enum getType() const;
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual int getShapeKeys(unsigned int *keys, int numKeys, unsigned int previousKey,
                             const GetShapeKeysConfig &config) const;
    virtual int getLeafShapes(const unsigned int *keys, int numKeys,
                              hknpShapeCollectorWithInplaceTriangle *collector) const;

    uint8_t unknown008_[8];
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void *m_properties;
    uint8_t unknown028_[8];
};

class hknpCompressedMeshShape : public hknpShape
{
    uint8_t unknown030_[0x30];

  public:
    void *dataAt060;
    uint8_t unknown068_[0x38];
};

class hknpInplaceTriangleShape : public hknpShape
{
  public:
    struct RelativeVectors
    {
        uint16_t count;
        uint16_t offset;
        __m128 *Data() { return reinterpret_cast<__m128 *>(reinterpret_cast<char *>(this) + offset); }
    };

    hknpInplaceTriangleShape() {}
    hknpInplaceTriangleShape(float radius);

    RelativeVectors vertices;
    uint8_t unknown034_[0xc];
    RelativeVectors planes;
    uint8_t unknown044_[0xac];

    bool IsQuad() { return vertices.Data()[3].m128_u16[6] == 3; }
};

// Layout offsets from this function's listing (the PDB has no record for
// this collector): the stand-in is unproven beyond those offsets.
class hknpShapeCollectorWithInplaceTriangle
{
  public:
    ~hknpShapeCollectorWithInplaceTriangle() {}
    hkTransformf transform;
    hkVector4f scale;
    unsigned int flags;
    hknpShape *shape;
    uint16_t tag;
    uint16_t unknown062_;
    hknpInplaceTriangleShape *triangle;
    hknpShape *parent;
    unsigned int key;
    unsigned int numKeys;
    uint8_t unknown080_[0x100];
    unsigned int childCount;
    hkVector4f corners[4];
    uint8_t unknown1d0_[0x240];
    uint64_t keyPath[2];
    unsigned int leafKey;
    uint16_t triangleFlags;
    uint8_t unknown426_[0x12];
    float radius;
    uint8_t unknown43c_[0x814];
    __declspec(align(16)) unsigned char triangleStorage[sizeof(hknpInplaceTriangleShape)];
};

class BSCRC32
{
  public:
    static void GenerateCRC(unsigned int &crc, const void *data, unsigned int length, unsigned int seed);
};

struct BSTScatterEntry
{
    NiPoint3 key;
    unsigned int index;
    BSTScatterEntry *next;
};
extern BSTScatterEntry DAT_1436de588; // the scatter table's sentinel entry

// The table subobject at offset 8 of the map (the kernels are called on it).
class BSTDefaultScatterTable
{
  public:
    unsigned int unknown000;
    unsigned int capacity;
    unsigned int available;
    unsigned int nextFree;
    BSTScatterEntry *sentinel;
    uint64_t unknown018;
    BSTScatterEntry *entries;
};

extern void FUN_14027f3f0(const NiPoint3 *key,
                          const unsigned int *index); // the scatter clear's no-op previous-value functor
extern bool FUN_14027d810(BSTDefaultScatterTable *table, BSTScatterEntry *entries, unsigned int hash,
                          const NiPoint3 *key, const unsigned int *index, bool *inserted); // the scatter set-at kernel
extern void FUN_14027f690(BSTDefaultScatterTable *table);                                  // the scatter table rehash

template <typename TMapKey, typename TMapValue, typename TMapTable> class BSTHashMap
{
  public:
    uint64_t unknown000;
    TMapTable table;

    BSTHashMap()
    {
        table.capacity = table.available = 0;
        table.nextFree = 0;
        table.sentinel = &DAT_1436de588;
        table.entries = 0;
    }
    ~BSTHashMap();

    __forceinline void Clear()
    {
        if (table.entries)
        {
            unsigned int i = table.capacity;
            if (i)
            {
                // Q14: Traverse the table by the address of each next field.
                uintptr_t nextAddress = reinterpret_cast<uintptr_t>(&table.entries->next);
                do
                {
                    --i;
                    BSTScatterEntry **link = reinterpret_cast<BSTScatterEntry **>(nextAddress);
                    if (*link)
                    {
                        BSTScatterEntry *entry =
                            reinterpret_cast<BSTScatterEntry *>(nextAddress - offsetof(BSTScatterEntry, next));
                        FUN_14027f3f0(&entry->key, &entry->index);
                        *link = 0;
                    }
                    nextAddress += sizeof(BSTScatterEntry);
                } while (i);
            }
        }
        else
            table.capacity = 0;
        table.available = table.capacity;
        table.nextFree = table.capacity;
    }

    __forceinline BSTScatterEntry *Find(const NiPoint3 &key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, &key, sizeof(key), 0);
        BSTScatterEntry *result = 0;
        if (table.entries)
        {
            BSTScatterEntry *entry = &table.entries[hash & (table.capacity - 1)];
            if (entry && entry->next)
            {
                BSTScatterEntry *sentinel = table.sentinel;
                do
                {
                    if (entry->key.x == key.x && entry->key.y == key.y && entry->key.z == key.z)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};
struct FlexCollisionPlane
{
    float mPlane[4];
};
struct FlexCollisionCapsule
{
    float mRadius, mHalfHeight;
};
struct FlexCollisionSphere
{
    float mRadius;
};
struct FlexCollisionTriangleMesh
{
    struct FlexTriangleMesh *mMesh;
    float mScale;
};
struct FlexCollisionSDF
{
    struct FlexSDF *mField;
    float mScale;
};
union FlexCollisionGeometry {
    FlexCollisionSphere mSphere;
    FlexCollisionCapsule mCapsule;
    FlexCollisionPlane mPlane;
    FlexCollisionTriangleMesh mTriMesh;
    FlexCollisionSDF mSDF;
};
static_assert(sizeof(FlexCollisionGeometry) == 16 && __alignof(FlexCollisionGeometry) == 8, "collision geometry");
namespace NVFlex
{
class PinnedArrayAllocator
{
  public:
    void *pBuffer;
    unsigned int uiAllocSize;
};

struct Quaternion
{
    float x;
    float y;
    float z;
    float w;
};

struct Triangle
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
};

// src: PC_PDB_2019 0x140279ac0
struct CollisionObjectInfo
{
    unsigned ng, ns, g0, s0, idx;
    hknpBodyId bodyId;
    bool keepInCache, isStatic;
};
static_assert(sizeof(CollisionObjectInfo) == 28, "collision record");
static_assert(offsetof(CollisionObjectInfo, isStatic) == 25, "weld flag");
namespace timer
{
class CPU
{
};
} // namespace timer

template <typename TTimerType> class Timer
{
  public:
    Timer(const char *name);
    ~Timer();

  private:
    const char *name;
    double enterTime;
    bool disabled;
};

class CollisionGeometryCache
{
  public:
    FlexTriangleMesh *FindTriangleMesh(const hknpShape *shape, unsigned int key);
    FlexTriangleMesh *CreateTriangleMesh(const hknpShape *shape, unsigned int key);
};

void getConvexShape(
    CollisionGeometryCache *cache, BSTArray<NiPoint3, BSTArrayHeapAllocator> *vertices,
    BSTArray<Triangle, BSTArrayHeapAllocator> *indices, NiPoint3 *lower, NiPoint3 *upper, const hknpConvexShape &shape,
    const hkTransformf &trans, float scale, float flexRadius, bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags, const hknpShape *shapePtr,
    unsigned int key);
void getCapsuleShape(const hknpCapsuleShape &shape, const hkTransformf &trans, float scale, bool bodyIsInCache,
                     CollisionObjectInfo &objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
                     BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
                     BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
                     BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
                     BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
void getCollisionShapeGeometry(
    const hknpShape &shape, const hkTransformf &trans, float scale, bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
void getMeshShape(
    const hknpShape &shape, FlexTriangleMesh *mesh, const hkTransformf &trans, float scale, bool bodyIsInCache,
    CollisionObjectInfo &objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
void convertCompressedMeshShape(
    CollisionGeometryCache *cache, const hknpCompressedMeshShape &shape, const hkTransformf &trans, float scale,
    float flexRadius, bool bodyIsInCache, CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins, BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
    BSTArray<NiPoint4, PinnedArrayAllocator> &positions, BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
    BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions, BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
    BSTArray<int, PinnedArrayAllocator> &offsets, BSTArray<int, PinnedArrayAllocator> &flags);
} // namespace NVFlex

extern "C" void flexUpdateTriangleMesh(FlexTriangleMesh *mesh, void *vertices, void *indices, unsigned int numVertices,
                                       unsigned int numIndices, NiPoint3 *lower, NiPoint3 *upper, int flags);

extern hkTransformf DAT_143828620;
extern hkVector4f DAT_143828480;
extern hkSimdFloat32 DAT_143828680;
extern __m128 DAT_143828470;
extern __m128 DAT_142c68040;
extern __m128 DAT_142c68050;
extern __m128 DAT_142c68070;
extern float DAT_1436de54c;

static inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 p = _mm_mul_ps(a, b);
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(p, p, 0), _mm_shuffle_ps(p, p, 0x55)), _mm_shuffle_ps(p, p, 0xaa));
}

static inline float ToFlexComponent(__m128 point, __m128 mask)
{
    __m128 component = _mm_and_ps(point, _mm_load_ps(mask.m128_f32));
    component = _mm_or_ps(_mm_shuffle_ps(component, component, 0x4e), component);
    return _mm_cvtss_f32(_mm_or_ps(component, _mm_shuffle_ps(component, component, 0xb1))) * DAT_1436de54c;
}

typedef BSTHashMap<NiPoint3, unsigned int, BSTDefaultScatterTable> VertexMap;
extern VertexMap DAT_1458e1420;
extern unsigned DAT_1458e1450;
extern void FUN_142b61750();
static_assert(sizeof(BSTScatterEntry) == 24 && offsetof(BSTScatterEntry, next) == 16, "vertex table entry");
static_assert(sizeof(hknpInplaceTriangleShape) == 240, "triangle constructor copies 15 vectors");
static_assert(sizeof(hknpCompressedMeshShape) == 160, "mesh shape");
static_assert(offsetof(hknpShapeCollectorWithInplaceTriangle, triangleStorage) == 0xc50, "triangle storage");
// src: PC_PDB_2019 0x1402751e0
void NVFlex::convertCompressedMeshShape(NVFlex::CollisionGeometryCache *cache, const hknpCompressedMeshShape &shape,
                                        const hkTransformf &trans, float scale, float flexRadius, bool bodyIsInCache,
                                        NVFlex::CollisionObjectInfo &objectInfo,
                                        BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator> &geometries,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &aabbMins,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &aabbMaxs,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &positions,
                                        BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> &rotations,
                                        BSTArray<NiPoint4, NVFlex::PinnedArrayAllocator> &prevPositions,
                                        BSTArray<NVFlex::Quaternion, NVFlex::PinnedArrayAllocator> &prevRotations,
                                        BSTArray<int, NVFlex::PinnedArrayAllocator> &offsets,
                                        BSTArray<int, NVFlex::PinnedArrayAllocator> &flags)
{
    Timer<timer::CPU> t("NVFlex::convertCompressedMeshShape");
    // Q14: Use the original storage, initialization guard and exit callback for the static vertex map.
    VertexMap &vertexToIndexMap = DAT_1458e1420;
    if (!(DAT_1458e1450 & 1))
    {
        DAT_1458e1450 |= 1;
        new (&vertexToIndexMap) VertexMap();
        atexit(FUN_142b61750);
    }
    bool weld = objectInfo.isStatic; // whether vertices weld through the static map
    if (weld)
    {
        vertexToIndexMap.Clear();
    }

    FlexTriangleMesh *triangleMesh = cache->FindTriangleMesh(&shape, -1);
    BSTArray<NiPoint3, BSTArrayHeapAllocator> vertices;
    {
        BSTArray<Triangle, BSTArrayHeapAllocator> indices;
        NiPoint3 lower(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 upper(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        unsigned int shapeKey = -1;

        hkTransformf worldTrans;
        hkVector4f hkv;
        unsigned int triVerts[4];

        unsigned int available = shape.getShapeKeys(&shapeKey, 1, shapeKey, hknpShape::GetShapeKeysConfig());
        // Q14: Initialize the counter after the first shape-key query.
        unsigned int convexNumber = 0;
        while (available && shapeKey != -1)
        {
            hknpShapeCollectorWithInplaceTriangle collector;
            collector.key = -1;
            collector.triangle = reinterpret_cast<hknpInplaceTriangleShape *>(collector.triangleStorage);
            collector.numKeys = 0;
            collector.childCount = 0;
            ::new (collector.triangleStorage) hknpInplaceTriangleShape(0.01f);
            collector.transform = DAT_143828620;
            collector.shape = 0;
            collector.parent = 0;
            collector.key = -1;
            collector.scale = DAT_143828480;
            collector.numKeys = 0;
            collector.childCount = 0;
            collector.flags = 8;
            hkSimdFloat32 epsilon;
            epsilon.m_real = DAT_143828680.m_real;
            if (DAT_143828620.getRotation().isApproximatelyEqualSimd(DAT_143828620.getRotation(), epsilon))
            {
                collector.flags |= 4;
                __m128 delta = _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float *>(&DAT_143828620.getTranslation())),
                                          DAT_143828470);
                __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(delta), 1), 1));
                if ((_mm_movemask_ps(
                         _mm_cmple_ps(absolute, _mm_load_ps(reinterpret_cast<const float *>(&DAT_143828680)))) &
                     7) == 7)
                    collector.flags |= 1;
            }
            collector.keyPath[0] = ~uint64_t(0);
            collector.keyPath[1] = ~uint64_t(0);
            collector.leafKey = -1;
            if (!shape.getLeafShapes(&shapeKey, 1, &collector))
                break;

            hknpShape *leafShape = collector.shape;
            if (!leafShape && triangleMesh)
            {
                available = shape.getShapeKeys(&shapeKey, 1, shapeKey, hknpShape::GetShapeKeysConfig());
                continue;
            }
            if (leafShape)
            {
                worldTrans.setMul(trans, collector.transform);
                leafShape = collector.shape;
            }
            else if (!triangleMesh)
            {
                // Materialize a triangle from the collector when no leaf was supplied.
                if (collector.flags & 0x10)
                {
                    // Snapshot the flags before writing the relative vertex and plane arrays.
                    const uint16_t shapeFlags = collector.triangleFlags;
                    hknpInplaceTriangleShape *triangleShape = collector.triangle;
                    __m128 *triangleVertices = triangleShape->vertices.Data();
                    __m128 *trianglePlanes = triangleShape->planes.Data();
                    __m128 a = _mm_sub_ps(collector.corners[1].m_quad, collector.corners[0].m_quad);
                    __m128 b = _mm_sub_ps(collector.corners[2].m_quad, collector.corners[0].m_quad);
                    __m128 crossed = _mm_sub_ps(_mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9)),
                                                _mm_mul_ps(b, _mm_shuffle_ps(a, a, 0xc9)));
                    __m128 normal = _mm_shuffle_ps(crossed, crossed, 0xc9);
                    __m128 length = Dot3(normal, normal);
                    __m128 distance = _mm_sub_ps(_mm_setzero_ps(), Dot3(collector.corners[0].m_quad, normal));
                    __m128 upperHalf = _mm_unpackhi_ps(normal, distance);
                    __m128 plane = _mm_shuffle_ps(normal, upperHalf, 0xc4);
                    __m128 estimate = _mm_rsqrt_ps(length);
                    __m128 inverse =
                        _mm_mul_ps(_mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatThree),
                                              _mm_mul_ps(_mm_mul_ps(estimate, length), estimate)),
                                   _mm_mul_ps(estimate, *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf)));
                    plane = _mm_mul_ps(plane, _mm_andnot_ps(_mm_cmple_ps(length, _mm_setzero_ps()), inverse));
                    for (unsigned int i = 0; i < 4; ++i)
                        triangleVertices[i] = collector.corners[i].m_quad;
                    for (unsigned int i = 0; i < 4; ++i)
                        triangleVertices[i].m128_u32[3] = 0x3f000000 + i;
                    trianglePlanes[0] = plane;
                    trianglePlanes[2] = plane;
                    trianglePlanes[3] = plane;
                    trianglePlanes[1] = _mm_xor_ps(plane, _mm_castsi128_ps(_mm_shuffle_epi32(
                                                              _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)));
                    triangleShape->m_flags = shapeFlags;
                    triangleShape->m_convexRadius = collector.radius;
                    triangleShape->m_userData = collector.parent->m_userData;
                    if (!(triangleShape->m_flags & 0x1000))
                        triangleShape->vertices.Data()[3] = triangleShape->vertices.Data()[0];
                    leafShape = triangleShape;
                    collector.shape = leafShape;
                }
                collector.tag = static_cast<uint16_t>(collector.keyPath[0]);
            }

            switch (leafShape->getType())
            {
                case hknpShapeType::TRIANGLE:
                    if (!triangleMesh)
                    {
                        hknpInplaceTriangleShape *triangleShape = static_cast<hknpInplaceTriangleShape *>(leafShape);
                        for (ptrdiff_t i = 0; i < 4; ++i)
                        {
                            if (i >= 3 && !triangleShape->IsQuad())
                                continue;
                            hkv = *reinterpret_cast<hkVector4f *>(&triangleShape->vertices.Data()[i]);
                            NiPoint3 hashVert(hkv.getComponent<0>(), hkv.getComponent<1>(), hkv.getComponent<2>());
                            // The game does separate existence and index lookups for welded vertices.
                            bool missing = true;
                            if (weld)
                                missing = vertexToIndexMap.Find(hashVert) == 0;
                            if (missing)
                            {
                                const unsigned int vertexIndex = vertices.size;
                                if (weld)
                                {
                                    const unsigned int newIndex = vertexIndex;
                                    unsigned int crc;
                                    BSCRC32::GenerateCRC(crc, &hashVert, sizeof(hashVert), 0);
                                    // Q14: Keep the calculated hash across table growth and insertion retries.
                                    const unsigned int hash = crc;
                                    bool inserted;
                                    while (!FUN_14027d810(&vertexToIndexMap.table, vertexToIndexMap.table.entries, hash,
                                                          &hashVert, &newIndex, &inserted))
                                        FUN_14027f690(&vertexToIndexMap.table);
                                }
                                triVerts[i] = vertexIndex;
                                hkv.setTransformedPos(collector.transform, hkv);
                                NiPoint3 transformed;
                                transformed.x = ToFlexComponent(hkv.m_quad, DAT_142c68040);
                                transformed.y = ToFlexComponent(hkv.m_quad, DAT_142c68050);
                                transformed.z = ToFlexComponent(hkv.m_quad, DAT_142c68070);
                                const float lowerx = lower.x < transformed.x ? lower.x : transformed.x;
                                const float lowery = lower.y < transformed.y ? lower.y : transformed.y;
                                const float lowerz = lower.z < transformed.z ? lower.z : transformed.z;
                                lower = NiPoint3(lowerx, lowery, lowerz);
                                const float upperx = upper.x > transformed.x ? upper.x : transformed.x;
                                const float uppery = upper.y > transformed.y ? upper.y : transformed.y;
                                const float upperz = upper.z > transformed.z ? upper.z : transformed.z;
                                upper = NiPoint3(upperx, uppery, upperz);
                                unsigned int added;
                                {
                                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&vertices);
                                    added = vertices.AddUninitialized(functor, vertices.capacity, sizeof(NiPoint3));
                                }
                                if (added == -1)
                                    continue;
                                NiPoint3 *slot = static_cast<NiPoint3 *>(vertices.data) + added;
                                if (slot)
                                    *slot = transformed;
                            }
                            else
                            {
                                if (BSTScatterEntry *foundEntry = vertexToIndexMap.Find(hashVert))
                                    triVerts[i] = foundEntry->index;
                            }
                        }
                        unsigned int faceAdded;
                        {
                            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> faceFunctor(&indices);
                            faceAdded = indices.AddUninitialized(faceFunctor, indices.capacity, sizeof(Triangle));
                        }
                        Triangle *face = static_cast<Triangle *>(indices.data) + faceAdded;
                        if (face)
                        {
                            face->a = triVerts[0];
                            face->b = triVerts[1];
                            face->c = triVerts[2];
                        }
                        if (triangleShape->IsQuad())
                        {
                            unsigned int quadAdded;
                            {
                                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> quadFunctor(&indices);
                                quadAdded = indices.AddUninitialized(quadFunctor, indices.capacity, sizeof(Triangle));
                            }
                            Triangle *quadFace = static_cast<Triangle *>(indices.data) + quadAdded;
                            if (quadFace)
                            {
                                quadFace->a = triVerts[0];
                                quadFace->b = triVerts[2];
                                quadFace->c = triVerts[3];
                            }
                        }
                    }
                    break;
                case hknpShapeType::CONVEX:
                    ++convexNumber;
                    {
                        // The two skips in the original compare the exact bits of the world x coordinate.
                        unsigned int positionBits;
                        if (convexNumber == 35)
                        {
                            float positionX = float(worldTrans.getTranslation().getComponent<0>());
                            memcpy(&positionBits, &positionX, sizeof(positionBits));
                            if (positionBits != 0xc40b5274u)
                                goto processConvex;
                            break;
                        }
                        else if (convexNumber == 1)
                        {
                            float positionX = float(worldTrans.getTranslation().getComponent<0>());
                            memcpy(&positionBits, &positionX, sizeof(positionBits));
                            if (positionBits == 0x43d906fcu)
                                break;
                        }
                    }
                processConvex:
                    getConvexShape(0, &vertices, &indices, &lower, &upper,
                                   *reinterpret_cast<const hknpConvexShape *>(leafShape), worldTrans,
                                   float(collector.scale.getComponent<0>()) * scale, flexRadius, bodyIsInCache,
                                   objectInfo, geometries, aabbMins, aabbMaxs, positions, rotations, prevPositions,
                                   prevRotations, offsets, flags, &shape, shapeKey);
                    break;
                case hknpShapeType::CAPSULE:
                    getCapsuleShape(*reinterpret_cast<const hknpCapsuleShape *>(leafShape), worldTrans,
                                    float(collector.scale.getComponent<0>()) * scale, bodyIsInCache, objectInfo,
                                    geometries, aabbMins, aabbMaxs, positions, rotations, prevPositions, prevRotations,
                                    offsets, flags);
                    break;
                case hknpShapeType::CONVEX_POLYTOPE:
                case hknpShapeType::SPHERE:
                case hknpShapeType::SCALED_CONVEX:
                    getCollisionShapeGeometry(*leafShape, worldTrans, float(collector.scale.getComponent<0>()) * scale,
                                              bodyIsInCache, objectInfo, geometries, aabbMins, aabbMaxs, positions,
                                              rotations, prevPositions, prevRotations, offsets, flags);
                    break;
            }
            available = shape.getShapeKeys(&shapeKey, 1, shapeKey, hknpShape::GetShapeKeysConfig());
        }

        if (!triangleMesh && indices.size > 0)
        {
            triangleMesh = cache->CreateTriangleMesh(&shape, -1);
            flexUpdateTriangleMesh(triangleMesh, vertices.data, indices.data, vertices.size, indices.size, &lower,
                                   &upper, 0);
        }
        if (triangleMesh)
            getMeshShape(shape, triangleMesh, trans, scale, bodyIsInCache, objectInfo, geometries, aabbMins, aabbMaxs,
                         positions, rotations, prevPositions, prevRotations, offsets, flags);
        if (indices.QBuffer())
        {
            indices.Deallocate();
            indices.size = 0;
        }
    }
    if (vertices.QBuffer())
    {
        vertices.Deallocate();
        vertices.size = 0;
    }
}
}   // namespace f4m_1402751e0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
