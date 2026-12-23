// src/f4staging/f4blk_141da0000_d_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141dad070
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141dad070 {
#define BSTARRAY_SPECIAL_MEMBERS

extern void* DAT_14382a4d0;

struct BufferAllocator_141dad070
{
    virtual void unk00();
    virtual void slot01();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* buffer, int numBytes);
};

template <class T>
struct Object_141dad070
{
    ~Object_141dad070() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            reinterpret_cast<BufferAllocator_141dad070*>(&DAT_14382a4d0)->unk20(
                m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Transform_141dad070
{
    char m_storage[0x30];
};

struct BitField_141dad070
{
    Object_141dad070<uint32_t> m_words;
    int m_numBitsAndFlags;
};

struct ReferencedObject_141dad070
{
    virtual void unk00();
    virtual void slot01();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_refCountAndSize;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_refCountAndSize, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        long m_refCountAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct SkeletonPointer_141dad070
{
    ~SkeletonPointer_141dad070() throw()
    {
        if (m_object)
        {
            m_object->removeReference();
        }
        m_object = 0;
    }

    ReferencedObject_141dad070* m_object;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject;

class RefObject_141dad070
{
public:
    virtual void unk00();
    virtual void slot01();

    void decRef_141dad070()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
        {
            slot01();
        }
    }

    long m_uiRefCount;
};

// src: PC_PDB_2019 NiNode
class NiNode : public RefObject_141dad070
{
};

// src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            m_pObject->decRef_141dad070();
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

template <>
BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::~BSTArray() throw();  // src: PC_PDB_2019 0x140173900
template <>
BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::~BSTArray() throw();  // src: PC_PDB_2019 0x1403d4190

struct SkinScale_141dad070;
struct DeformationBone_141dad070;

// src: PC_PDB_2019 0x141db2210
class hclTransformSet
{
public:
    virtual ~hclTransformSet() throw();  // src: PC_PDB_2019 0x141db2210

    char m_pad08[0x28];
};

namespace BSClothUtils
{
    // src: PC_PDB_2019 BSClothUtils::BSTransformSet
    class BSTransformSet : public hclTransformSet
    {
    public:
        virtual ~BSTransformSet();

        SkeletonPointer_141dad070 spSkeleton;
        NiPointer<NiNode> spUnparentedClothNode;
        BitField_141dad070 TransformsWritten;
        BitField_141dad070 TransformsNeededForScaling;
        BitField_141dad070 TransformsToPredict;
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
        BSTArray<SkinScale_141dad070, BSTArrayHeapAllocator> SkinBoneScales;
        BSTArray<uint16_t, BSTArrayHeapAllocator> SkinBoneScalesIndices;
        BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
        BSTArray<DeformationBone_141dad070, BSTArrayHeapAllocator> DeformationBoneA;
        Object_141dad070<Transform_141dad070> ReferencePoseFromRoot;
        Object_141dad070<Transform_141dad070> FrameTransforms;
        Object_141dad070<Transform_141dad070> LastClothUpdateResultTransforms;
        Object_141dad070<Transform_141dad070> ScaleFixupTransformsCache;
    };
}

// src: PC_PDB_2019 0x141dad070
BSClothUtils::BSTransformSet::~BSTransformSet()
{
}
}   // namespace f4m_141dad070
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
