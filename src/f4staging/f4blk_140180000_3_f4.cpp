// src/f4staging/f4blk_140180000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140183be0
namespace f4m_140183be0 {
extern long DAT_145c08e70;
extern const void* DAT_1458d45f0;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
    float pad;
};

struct __declspec(align(16)) NiMatrix3
{
    NiPoint3A row0;
    NiPoint3A row1;
    NiPoint3A row2;
};

class NiBound
{
public:
    NiPoint3 center;
    float radius;
};

class NiRefObject
{
public:
    long m_uiRefCount;

    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&DAT_145c08e70);
    }
};

class BSMultiBound;

class BSMultiBoundShape : public NiRefObject
{
public:
    enum BSMBIntersectResult
    {
        kNoIntersect = 0
    };

    uint32_t m_eCullResult;
    uint32_t m_pad14;
    uint64_t m_pad18;

    BSMultiBoundShape();
    virtual ~BSMultiBoundShape() {}
};

class BSMultiBoundOBB : public BSMultiBoundShape
{
public:
    NiPoint3A m_kCenter;
    NiPoint3A m_kSize;
    NiMatrix3 m_kRotation;

    BSMultiBoundOBB(const NiPoint3& center, const NiPoint3& size, const NiMatrix3& rotation)
    {
        m_kCenter.x = center.x;
        m_kCenter.y = center.y;
        m_kCenter.z = center.z;
        m_kSize.x = size.x;
        m_kSize.y = size.y;
        m_kSize.z = size.z;
        m_kRotation = rotation;
    }

    virtual ~BSMultiBoundOBB() {}
    virtual BSMBIntersectResult CheckBound(const BSMultiBound& bound) const;
    virtual BSMBIntersectResult CheckBound(const NiBound& bound) const;
};

struct __declspec(align(16)) BSDFDecal
{
    void* vftable;
    uint64_t refCount;
    uint64_t textureSlot0;
    uint64_t textureSlot1;
    uint64_t textureSlot2;
    uint64_t textureSlot3;
    uint64_t textureSlot4;
    uint64_t textureSlot5;
    uint64_t textureSlot6;
    uint64_t textureSlot7;
    uint64_t decalFlags;
    uint64_t decalState;
    void* spDynamicObject;
    void* pMultiBound;
    NiMatrix3 kProjection;
    NiPoint3 kOrigin;
    float originPad;
    float fDecalWidth;
    float fDecalHeight;
    float fDecalDepth;
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;

    uint64_t refCount;
    uint64_t lifetime;
    uint64_t cellPtr;
    uint64_t ageAndState;
    uint64_t flags;
    uint64_t ownerData;
    BSDFDecal* spDecal;
};

struct NiAVObject
{
    void* vftable;
    uint64_t refCount;
    uint64_t objectName;
    uint64_t controllers;
    uint64_t extraData;
    uint64_t extraDataCount;
    void* parentNode;
    uint64_t collisionObject;
    uint64_t localTransform0;
    uint64_t localTransform1;
    uint64_t localTransform2;
    uint64_t localTransform3;
    uint64_t localTransform4;
    uint64_t localTransform5;
    uint64_t worldTransform0;
    uint64_t worldTransform1;
    uint64_t worldTransform2;
    uint64_t worldTransform3;
    uint64_t worldTransform4;
    uint64_t worldTransform5;
    uint64_t worldTransform6;
    uint64_t worldTransform7;
    NiBound m_kWorldBound;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

struct DecalRemoveFunctor
{
    const BSMultiBound* pMultiBound;
    const NiAVObject* pObject;

    BSContainer::ForEachResult FUN_140183be0(BSTempEffect* peffect, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140183be0
BSContainer::ForEachResult DecalRemoveFunctor::FUN_140183be0(BSTempEffect* peffect, bool& abRemove) const
{
    if (peffect && peffect->GetRTTI() == &DAT_1458d45f0)
    {
        BSDFDecal* decal = peffect->spDecal;
        if (decal && !decal->spDynamicObject)
        {
            BSMultiBoundOBB decalObb(
                decal->kOrigin,
                NiPoint3(decal->fDecalWidth * 0.5f, decal->fDecalHeight * 0.5f, decal->fDecalDepth * 0.5f),
                decal->kProjection);

            BSMultiBoundShape::BSMBIntersectResult res;
            if (pMultiBound)
                res = decalObb.CheckBound(*pMultiBound);
            else
                res = decalObb.CheckBound(pObject->m_kWorldBound);

            if (res != BSMultiBoundShape::kNoIntersect)
                abRemove = true;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140183be0
