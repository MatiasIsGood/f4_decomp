// src/f4staging/f4blk_1414e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1414e40d0
namespace f4m_1414e40d0 {
// src: PC_PDB_2019 (hknpMinMaxQuadTree; getMinMax kept copy 0x1414fb320, body as its verified source)
// getMinMax is __forceinline as Havok's HK_FORCE_INLINE (src: reasoned: an inline Havok member with HK_RESTRICT
// outputs; the game inlines it here although it is too large for the /Ob1 heuristic)
class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    __forceinline void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
    {
        const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
        if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
        {
            const int index = (x * coarseLevel.m_zRes + z) * 4;
            hkIntVector minMax;
            minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

            const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
            hkIntVector minIntVector;
            hkIntVector maxIntVector;
            hkVector4f minF;
            hkVector4f maxF;

            minIntVector.setConvertLowerU16ToU32(minMax);
            minIntVector.convertU32ToF32(minF);
            minOut->setAddMul(m_offset, minF, multiplier);
            maxIntVector.setConvertUpperU16ToU32(minMax);
            maxIntVector.convertU32ToF32(maxF);
            maxOut->setAddMul(m_offset, maxF, multiplier);
        }
    }

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 (hknpCompositeShape, 0x60 bytes; only the size matters here)
class hknpCompositeShape
{
public:
    virtual ~hknpCompositeShape();

    unsigned char m_shapeData[0x58];
};

// src: PC_PDB_2019 (hknpHeightFieldShape, 240 bytes)
class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkVector4f m_aabbMin;               // 0x60 hkAabb m_aabb
    hkVector4f m_aabbMax;               // 0x70
    hkVector4f m_floatToIntScale;       // 0x80
    hkVector4f m_intToFloatScale;       // 0x90
    int m_intSizeX;                     // 0xa0
    int m_intSizeZ;                     // 0xa4
    int m_numBitsX;                     // 0xa8
    int m_numBitsZ;                     // 0xac
    hknpMinMaxQuadTree m_minMaxTree;    // 0xb0
    int m_minMaxTreeCoarseness;         // 0xe0
    hkBool m_includeShapeKeyInSdfContacts;   // 0xe4
};

// src: PC_PDB_2019 0x1414e40d0
void hknpHeightFieldShape::getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    m_minMaxTree.getMinMax(level - m_minMaxTreeCoarseness, x, z, minOut, maxOut);
}
}   // namespace f4m_1414e40d0

// @f4 0x1414e41d0
namespace f4m_1414e41d0 {
// src: PC_PDB_2019 0x1414e41d0

extern __m128 DAT_143828470;    // zero in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10
};

class hkTransformf
{
public:
    hkVector4f m_rotation0;     // 0x00
    hkVector4f m_rotation1;     // 0x10
    hkVector4f m_rotation2;     // 0x20
    hkVector4f m_translation;   // 0x30
};

namespace hkAabbUtil
{
    void calcAabb( hkTransformf const& transform, hkAabb const& aabb,
                   hkSimdFloat32 const& margin, hkAabb& aabbOut );
}

class hknpHeightFieldShape
{
public:
    virtual void calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const;

    unsigned char m_shapeData[ 0x58 ];  // 0x08
    hkAabb m_aabb;                      // 0x60
};

void hknpHeightFieldShape::calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const
{
    hkSimdFloat32 margin;
    margin.m_real = DAT_143828470;
    hkAabbUtil::calcAabb( transform, m_aabb, margin, aabbOut );
}
}   // namespace f4m_1414e41d0

// @f4 0x1414e4210
namespace f4m_1414e4210 {
extern const hkUint32 DAT_142dbe8c0[];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeKeyMask : hkBaseObject
{
    virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
    virtual int calcSize() const = 0;
};

struct hknpShapeType
{
    enum Enum : int;
};
struct hknpCdBody;
class hknpShapeSignals;
class hkcdVertex;
namespace hkcdGsk
{
struct Cache;
}
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };
    struct SdfQuery;
    struct SdfContactPoint;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex vertices[]) const;
    virtual int getSupportingFace(hkVector4fParameter surfacePoint, hkVector4fParameter direction,
                                  const hkcdGsk::Cache* cache, bool useB, hkUint32 previousFace,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexIdOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;

    hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_shapeState[0x1d];
};

class hknpCompositeShape : public hknpShape
{
private:
    hkUint8 m_compositeShapeState[0x30];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                     const GetShapeKeysConfig& config) const override;

private:
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_maxX;
    int m_maxZ;
    int m_numBitsX;
    int m_numBitsZ;
};

// src: PC_PDB_2019 0x1414e4210
int hknpHeightFieldShape::getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                                       const GetShapeKeysConfig& config) const
{
    int count = 0;
    int x;
    int z;
    int triangle;
    if (previousKey == ~hkUint32(0))
    {
        x = 0;
        z = 0;
        triangle = 0;
    }
    else
    {
        const int numBitsX = m_numBitsX;
        previousKey >>= static_cast<hkUint8>(32 - getNumShapeKeyBits());
        triangle = previousKey & 1;
        x = (previousKey >> 1) & ((1u << numBitsX) - 1);
        z = previousKey >> (numBitsX + 1);
        if (++triangle > 1)
        {
            triangle = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    return 0;
            }
        }
    }

    do
    {
        const hkUint32 subKey = (hkUint32(z) << (m_numBitsX + 1)) + triangle + x * 2;
        if (!config.m_mask ||
            config.m_mask->isShapeKeyEnabled(((subKey + 1) << static_cast<hkUint8>(32 - getNumShapeKeyBits())) - 1))
        {
            const hknpShapeKeyPath& parent = config.m_parentShapeKeyPath;
            const int parentBits = parent.m_numBits;
            const int numBits = getNumShapeKeyBits() + parentBits;
            const hkUint32 childKey = ((subKey + 1) << (32ull - static_cast<hkUint64>(numBits))) - 1;
            ++count;
            *shapeKeysOut = childKey | (DAT_142dbe8c0[parentBits] & parent.m_key);
            if (count == capacity)
                return capacity;
            ++shapeKeysOut;
        }
        if (++triangle > 1)
        {
            triangle = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    break;
            }
        }
    } while (true);
    return count;
}
}   // namespace f4m_1414e4210
