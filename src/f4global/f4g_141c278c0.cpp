#include "f4_common.h"

// FUN_141c278c0: NiBlendAccumTransformInterpolator::CopyMembers  // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void FUN_141c298c0(void* thisObj, void* destObj, void* cloning);
void FUN_141b0f450(void* cbuffer, unsigned int* initState);
void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int alignment, bool clear);
void FUN_141c26890(void* item);
void FUN_141c29720(void* destItem, const void* srcItem);

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2u)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0u, false);
}

struct NiPoint3
{
    float x, y, z;
};

struct NiQuaternion
{
    float w, x, y, z;
};

struct NiQuatTransform
{
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

struct AccumArrayItem
{
    unsigned char unused[0x80];
};

struct NiBlendAccumTransformInterpolator
{
    unsigned char pad0[0x19];
    unsigned char m_ucArraySize;
    unsigned char pad1[0x2e];
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;

    void FUN_141c278c0(NiBlendAccumTransformInterpolator* destObj, void* cloning);
};

void NiBlendAccumTransformInterpolator::FUN_141c278c0(
    NiBlendAccumTransformInterpolator* destObj, void* cloning)
{
    FUN_141c298c0(this, destObj, cloning);

    int arraySize = m_ucArraySize;
    AccumArrayItem* newArray = new AccumArrayItem[arraySize];

    if (newArray)
    {
        AccumArrayItem* item = newArray;
        for (int i = arraySize - 1; i >= 0; --i)
            FUN_141c26890(item++);
    }
    else
    {
        newArray = nullptr;
    }
    destObj->m_pkAccumArray = newArray;

    for (unsigned char i = 0; i < m_ucArraySize; ++i)
        FUN_141c29720(&destObj->m_pkAccumArray[i], &m_pkAccumArray[i]);

    NiQuatTransform& src = m_kAccumulatedTransformValue;
    NiQuatTransform& dst = destObj->m_kAccumulatedTransformValue;
    dst.m_kTranslate.x = src.m_kTranslate.x;
    dst.m_kTranslate.y = src.m_kTranslate.y;
    dst.m_kTranslate.z = src.m_kTranslate.z;
    dst.m_kRotate.w = src.m_kRotate.w;
    dst.m_kRotate.x = src.m_kRotate.x;
    dst.m_kRotate.y = src.m_kRotate.y;
    dst.m_kRotate.z = src.m_kRotate.z;
    dst.m_fScale = src.m_fScale;
}
