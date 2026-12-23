// src/f4staging/f4blk_141540000_6_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141546c60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141546c60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
#pragma pack(push, 2)
    struct Codec3Axis6
    {
        union
        {
            hkUint32 uiUnknown00;  // meaning unknown
            struct
            {
                hkUint16 uiUnknown00;  // meaning unknown
                hkUint8 uiUnknown02;  // meaning unknown
                hkUint8 uiUnknown03;  // meaning unknown
            } uiUnknown00Bytes;
        };
        hkUint16 uiUnknown04;  // meaning unknown
    };

#pragma pack(pop)

    template<class NODE>
    struct DynamicStorage
    {
        hkArray<NODE> uiUnknown00;  // meaning unknown
        hkAabb uiUnknown10;  // meaning unknown
    };

    class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
    {
    };

    template<class STORAGE>
    struct Tree : STORAGE
    {
        struct Slot
        {
            hkAabb uiUnknown00;  // meaning unknown
            int uiUnknown20;  // meaning unknown
        };

        struct NodeContext : Slot
        {
            const Codec3Axis6* m_node;
        };
    };
};

struct hknpStaticCompoundShapeTree : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

class hknpStaticCompoundShapeData : public hkReferencedObject
{
public:
    hknpStaticCompoundShapeTree uiUnknown10;  // meaning unknown
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template<class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template<class T, class ID, int BLOCK_SIZE, class OPERATIONS>
struct hkFreeListArray
{
    hkArray<T> uiUnknown00;  // meaning unknown
    int uiUnknown10;  // meaning unknown
};

struct hknpShapeSignals
{
    void* uiUnknown00;  // meaning unknown
    void* uiUnknown08;  // meaning unknown
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShapeInternals;

template<class T>
struct hknpCompoundShapeInternals
{
    template<class TREE>
    static void calcAabbImpl(const hknpStaticCompoundShape* shape, hkAabb& aabbOut);
};

extern const char DAT_142dbd810[];
extern const hkIntVector DAT_143830df0;
extern const char DAT_142dbd860[];

// src: PC_PDB_2019 0x141546c60
template<> template<>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::calcAabbImpl<hknpStaticCompoundShapeTree>(
    const hknpStaticCompoundShape* shape, hkAabb& aabbOut)
{
    typedef hknpStaticCompoundShapeTree::NodeContext NodeContext;
    const hkLong instanceStride = 128;

    aabbOut.setEmpty();
    const hknpStaticCompoundShapeTree& tree = shape->m_boundingVolumeData->uiUnknown10;
    if (tree.uiUnknown00.getSize() != 0)
    {
        hkInplaceArray<NodeContext, 32> stack;
        NodeContext& root = stack.expandOne();
        root.uiUnknown00 = tree.uiUnknown10;
        root.uiUnknown20 = 0;
        root.m_node = &tree.uiUnknown00[0];
        do
        {
            NodeContext node = stack.back();
            stack.popBack();
            if ((node.m_node->uiUnknown00Bytes.uiUnknown03 & 0x80) != 0)
            {
                NodeContext* children = stack.expandBy(2);
                children[0].uiUnknown20 = node.uiUnknown20 + 1;
                const int childOffset = ((node.m_node->uiUnknown00Bytes.uiUnknown03 & 0x7f) << 16)
                    | node.m_node->uiUnknown04;
                children[1].uiUnknown20 = node.uiUnknown20 + childOffset * 2;
                children[0].m_node = &tree.uiUnknown00[children[0].uiUnknown20];
                children[1].m_node = &tree.uiUnknown00[children[1].uiUnknown20];

                hkVector4f scale;
                scale.setSub(node.uiUnknown00.m_max, node.uiUnknown00.m_min);
                scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

                hkIntVector packed0;
                packed0.load<1>(&children[0].m_node->uiUnknown00);
                hkIntVector zero;
                zero.setZero();
                packed0.setCombineHead8To16(zero, packed0);
                packed0.setCombineHead16To32(zero, packed0);
                hkIntVector packed1;
                packed1.load<1>(&children[1].m_node->uiUnknown00);
                packed1.setCombineHead8To16(zero, packed1);
                packed1.setCombineHead16To32(zero, packed1);

                hkIntVector high0, low0, high1, low1;
                low1.setAnd(packed1, DAT_143830df0);
                high0.setShiftRight32<4>(packed0);
                low0.setAnd(packed0, DAT_143830df0);
                high1.setShiftRight32<4>(packed1);
                hkVector4f high0F, low0F, high1F, low1F;
                high0.convertS32ToF32(high0F);
                low0.convertS32ToF32(low0F);
                high1.convertS32ToF32(high1F);
                low1.convertS32ToF32(low1F);
                high0F.mul(high0F);
                high1F.mul(high1F);
                low0F.mul(low0F);
                low1F.mul(low1F);
                children[0].uiUnknown00.m_min.setAddMul(node.uiUnknown00.m_min, high0F, scale);
                children[0].uiUnknown00.m_max.setSubMul(node.uiUnknown00.m_max, low0F, scale);
                children[1].uiUnknown00.m_min.setAddMul(node.uiUnknown00.m_min, high1F, scale);
                children[1].uiUnknown00.m_max.setSubMul(node.uiUnknown00.m_max, low1F, scale);
            }
            else
            {
                const hkInt16 instanceIndex = static_cast<hkInt16>(node.m_node->uiUnknown04);
                const hknpShapeInstance* instance = hkAddByteOffsetConst(
                    shape->m_instances.uiUnknown00.begin(), instanceIndex * instanceStride);
                const hkVector4f& firstColumn = instance->m_transform.getColumn<0>();
                const bool enabled = (static_cast<hkUint32>(firstColumn.getInt24W()) >> 6) & 1;
                if (enabled)
                {
                    aabbOut.includeAabb(node.uiUnknown00);
                }
            }
        } while (stack.getSize() != 0);

        if (aabbOut.isEmpty())
        {
            hkStringBuf str;
            str.printf(DAT_142dbd810, shape);
            hkVector4f center;
            const hkAabb& domain = tree.uiUnknown10;
            domain.getCenter(center);
            aabbOut.includePoint(center);
        }
    }
    else
    {
        hkStringBuf str;
        str.printf(DAT_142dbd860, shape);
        aabbOut.includePoint(hkVector4f::getZero());
    }
}
}   // namespace f4m_141546c60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
