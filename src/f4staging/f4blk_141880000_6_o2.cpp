// src/f4staging/f4blk_141880000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418863a0
namespace f4m_1418863a0 {
// src: PC_PDB_2019 0x1418863a0
extern const hkQuadFloat32 DAT_143828570;

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
    char m_pad[7];
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<void*, hkContainerHeapAllocator> m_localFrames;
    hkArray<void*, hkContainerHeapAllocator> m_partitions;
};

__forceinline void rotDir(hkVector4f& dst, hkQuaternionfParameter quat, hkVector4fParameter direction)
{
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::convert(DAT_143828570);
    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
    ret.addMul(quat.getImag(), imagDotDir);
    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.getImag(), direction);
    ret.addMul(imagCrossDir, qreal);
    dst.setAdd(ret, ret);
}

namespace hkaSkeletonUtils {
void enforceSkeletonConstraintsModelSpace(hkaSkeleton const& skeleton, hkQsTransformf* poseModelInOut)
{
    int count = skeleton.m_bones.getSize();
    for (int i = 0; i < count; ++i) {
        short parent = skeleton.m_parentIndices[i];
        if (skeleton.m_bones[i].m_lockTranslation) {
            const hkVector4f& refTrans = skeleton.m_referencePose[i].m_translation;
            if (parent != -1) {
                hkQsTransformf& boneTransform = poseModelInOut[i];
                const hkQsTransformf& parentTransform = poseModelInOut[parent];
                rotDir(boneTransform.m_translation, parentTransform.m_rotation, refTrans);
                boneTransform.m_translation.setAdd(boneTransform.m_translation, parentTransform.m_translation);
            } else {
                poseModelInOut[i].m_translation = refTrans;
            }
        }
    }
}
}
}   // namespace f4m_1418863a0

// @f4 0x141886510
namespace f4m_141886510 {
extern "C" {
extern const hkSimdFloat32 DAT_143828570;
}

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaSkeletonUtils {
public:
    static void enforcePoseConstraintsModelSpace(
        const hkaSkeleton& skeleton,
        const hkQsTransformf* constraintsLocal,
        hkQsTransformf* poseModelInOut);
};

// src: PC_PDB_2019 0x141886510
void hkaSkeletonUtils::enforcePoseConstraintsModelSpace(
    const hkaSkeleton& skeleton,
    const hkQsTransformf* constraintsLocal,
    hkQsTransformf* poseModelInOut)
{
    int numBones = skeleton.m_bones.getSize();
    for (int i = 0; i < numBones; ++i) {
        hkInt16 parent = skeleton.m_parentIndices[i];
        if (skeleton.m_bones[i].m_lockTranslation) {
            if (parent != -1) {
                const hkQsTransformf& parentTransform = poseModelInOut[parent];
                const hkQuaternionf& quat = parentTransform.m_rotation;
                const hkVector4f& direction = constraintsLocal[i].m_translation;

                hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
                hkSimdFloat32 q2minus1 = qreal * qreal - DAT_143828570;

                hkVector4f ret;
                ret.setMul(direction, q2minus1);

                hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
                ret.addMul(quat.getImag(), imagDotDir);

                hkVector4f imagCrossDir;
                imagCrossDir.setCross(quat.getImag(), direction);
                ret.addMul(imagCrossDir, qreal);

                hkVector4f rotated;
                rotated.setAdd(ret, ret);
                poseModelInOut[i].m_translation.setAdd(parentTransform.m_translation, rotated);
            } else {
                poseModelInOut[i].m_translation = constraintsLocal[i].m_translation;
            }
        }
    }
}
}   // namespace f4m_141886510

// @f4 0x141886610
namespace f4m_141886610 {
struct Table_141886610 {
    uint8_t unk00[0x28];
    uint64_t* entries;
    int32_t count;
};

int32_t FUN_141654880(void* context, uint64_t key);

int32_t FUN_141886610(Table_141886610* table, void* context, int (*callback)(void*, uint64_t))
{
    int32_t count = table->count;
    int (*handler)(void*, uint64_t) = callback;
    if (handler == 0)
        handler = FUN_141654880;

    uint16_t index = 0;
    if (count > 0)
    {
        do
        {
            uint64_t key = table->entries[(int16_t)index * 2] & 0xfffffffffffffffe;
            if (handler(context, key) == 0)
                return index;
            ++index;
        } while ((int32_t)(int16_t)index < count);
    }
    return -1;
}
}   // namespace f4m_141886610

// @f4 0x141886f40
namespace f4m_141886f40 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

struct hkContainerHeapAllocator { };

template <typename T, typename A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
            hkArrayUtil::_reserveMore(DAT_14382a4d0, this, (int)sizeof(T));
        m_data[m_size] = t;
        ++m_size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    void* m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
};

class hkaSkeletonUtils
{
public:
    static void getAncestors(const hkaSkeleton& skeleton, short startBone, hkArray<short, hkContainerHeapAllocator>& bonesOut);
};

// src: PC_PDB_2019 0x141886f40
void hkaSkeletonUtils::getAncestors(const hkaSkeleton& skeleton, short startBone, hkArray<short, hkContainerHeapAllocator>& bonesOut)
{
    short parent = skeleton.m_parentIndices.m_data[startBone];
    while (parent != -1)
    {
        bonesOut.pushBack(parent);
        parent = skeleton.m_parentIndices.m_data[parent];
    }
}
}   // namespace f4m_141886f40

// @f4 0x141886fd0
namespace f4m_141886fd0 {
// hkaSkeleton layout from the PC development build's symbols (m_name at 16,
// m_parentIndices at 24, m_bones at 40; hkArray's size at offset 8).
struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaSkeletonUtils
{
public:
    static void markDescendants(const hkaSkeleton* skeleton, int startBone, bool* out, bool includeStart);
};

// src: PC_PDB_2019 0x141886fd0
void hkaSkeletonUtils::markDescendants(const hkaSkeleton* skeleton, int startBone, bool* out, bool includeStart)
{
    for (int i = 0; i < startBone; ++i)
        out[i] = false;

    out[startBone] = true;

    for (int i = startBone + 1; i < skeleton->m_bones.getSize(); ++i)
    {
        const hkInt16& parent = skeleton->m_parentIndices[i];
        out[i] = parent >= 0 && out[parent];
    }

    out[startBone] = includeStart;
}
}   // namespace f4m_141886fd0
