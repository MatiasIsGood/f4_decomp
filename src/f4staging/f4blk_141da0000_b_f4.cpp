// src/f4staging/f4blk_141da0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include "NiTransform.h"
#include "NiRefObject.h"

// @f4 0x141dab060
namespace f4m_141dab060 {
// src: Havok 2014.1.0 SDK, hkBitField.h (the storage: its word array and bit count, the constructor and getOffset)
template <typename ArrayType>
struct hkBitFieldStorage {
    ArrayType m_words;
    int m_numBits;

    __forceinline hkBitFieldStorage() : m_words(0), m_numBits(0) {}
    __forceinline int getOffset() const { return 0; }
};

// src: Havok 2014.1.0 SDK, hkBitField.h (storage name and layout from the symbol the calls bind to)
template <typename Storage>
class hkBitFieldBase {
public:
    __forceinline hkBitFieldBase() {}

    void setSizeAndFill(int startBit, int numBits, int fillValue);

    // src: Havok 2014.1.0 SDK, hkBitField.inl
    __forceinline int get(int index) const {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
    }
    __forceinline void set(int index) {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] |= 1 << (index & 31);
    }
    template <int FillBit>
    __forceinline void assignAll() {
        hkString::memSet4(m_storage.m_words.begin(), -FillBit, m_storage.m_words.getSize());
    }
    template <typename OtherStorage>
    __forceinline void orWith(const hkBitFieldBase<OtherStorage>& other) {
        const int deltaOffset = other.getOffset() - getOffset();
        hkUint32* __restrict wThis = &m_storage.m_words.begin()[deltaOffset];
        const hkUint32* __restrict wOther = other.m_storage.m_words.begin();
        int len = other.m_storage.m_words.getSize() - other.getOffset();
        while (len--)
            wThis[len] |= wOther[len];
    }
    __forceinline const hkUint32* getWords() const { return m_storage.m_words.begin(); }
    __forceinline int getNumWords() const { return m_storage.m_words.getSize(); }
    __forceinline int getOffset() const { return m_storage.getOffset(); }

    Storage m_storage;
};

// src: Havok 2014.1.0 SDK, hkBitField.h (the bit field over the heap word array)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > {
public:
    __forceinline hkBitField() {}
};

template <class TScatterKey, class TScatterValue>
struct BSTDefaultScatterTable;

template <class TMapKey, class TMapValue, template <class, class> class TMapTable>
class BSTHashMap;

// The skeleton reached through the transform set; only its parent-index array is read here
// src: PDB 1.10.155 (base, the name and the parent-index array at their offsets)
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;                  // 0x10
    hkArray<hkInt16> m_parentIndices;    // 0x18
};

// How a cloth state uses one transform set: one tracker per component (stand-in layout, from the offsets read in the loop below)
// src: PDB 1.10.155 (the flags, the tracker array and the tracker's three bit fields at their offsets)
class hclTransformSetUsage {
public:
    struct TransformTracker {
        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;            // 0x30
    };
    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker> m_perComponentTransformTrackers;   // 0x08
};

// A cloth state and the transform sets it uses (stand-in layout)
// src: PDB 1.10.155 (base, the members and the transform set access with its index and usage)
class hclClothState : public hkReferencedObject {
public:
    struct TransformSetAccess {
        hkUint32 m_transformSetIndex;
        hclTransformSetUsage m_transformSetUsage;   // 0x08
    };
    hkStringPtr m_name;
    hkArray<hkUint32> m_operators;
    hkArray<hkUint32> m_usedBuffers;
    hkArray<TransformSetAccess> m_usedTransformSets;   // 0x40
    hkArray<hkUint32> m_usedSimCloths;
};

// The cloth data reached from the instance; only its cloth-state array is read here
// src: PDB 1.10.155 (base, the members at their offsets, the cloth state array at +0x58)
class hclClothData : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<const void*> m_simClothDatas;
    hkArray<const void*> m_bufferDefinitions;
    hkArray<const void*> m_transformSetDefinitions;
    hkArray<const void*> m_operators;
    hkArray<const hclClothState*> m_clothStateDatas;   // 0x58
};

// The base transform set: its transform array gives the bone count
// src: PDB 1.10.155 (base, the transform arrays at their offsets)
class hclTransformSet : public hkReferencedObject {
public:
    hkArray<hkMatrix4f> m_transforms;            // 0x10
    hkArray<hkMatrix4f> m_inverseTransposes;     // 0x20
};

namespace BSClothUtils {
// The game-side transform set (the skeleton pointer sits at its PDB offset)
// src: PDB 1.10.155 (base, the skeleton pointer and ScaleSkinBones with its parameters)
class BSTransformSet : public hclTransformSet {
public:
    void ScaleSkinBones(const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap,
        const hkBitField& arInterested);

    hkRefPtr<const hkaSkeleton> spSkeleton;      // 0x30
};
}

class hclSimClothInstance;
class hclBuffer;
class hclAction;

// The cloth instance: its transform sets are walked in the loop below
// src: PDB 1.10.155 (base, the members at their offsets, the transform set array at +0x40)
class hclClothInstance : public hkReferencedObject {
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*> m_simClothInstances;
    hkArray<hclBuffer*> m_buffers;
    hkArray<hclTransformSet*> m_transformSets;   // 0x40
    hkArray<const hclAction*> m_actions;
};

namespace BSClothUtils {
void ScaleSkinBones(hclClothInstance* apCloth,
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap);
}

// src: PC_PDB_2019 0x141dab060
void BSClothUtils::ScaleSkinBones(hclClothInstance* apCloth,
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap)
{
    hkBitField transformsWritten;
    hkBitField transformsScalesInterested;
    for (int i = 0; i < apCloth->m_transformSets.getSize(); ++i) {
        BSTransformSet* pSet = static_cast<BSTransformSet*>(apCloth->m_transformSets[i]);
        transformsWritten.assignAll<0>();
        transformsWritten.setSizeAndFill(0, pSet->m_transforms.getSize(), 0);

        const hkArray<const hclClothState*>& states = apCloth->m_clothData->m_clothStateDatas;
        for (const hclClothState* const* it = states.begin(), * const* end = states.end(); it != end; ++it) {
            const hclClothState* pState = *it;
            for (int j = 0; j < pState->m_usedTransformSets.getSize(); ++j) {
                if (pState->m_usedTransformSets[j].m_transformSetIndex == (hkUint32)i) {
                    transformsWritten.orWith(pState->m_usedTransformSets[j].m_transformSetUsage.m_perComponentTransformTrackers[0].m_written);
                    break;
                }
            }
        }

        transformsScalesInterested.assignAll<0>();
        transformsScalesInterested.setSizeAndFill(0, pSet->m_transforms.getSize(), 0);
        for (int k = 0; k < pSet->m_transforms.getSize(); ++k) {
            if (transformsWritten.get(k)) {
                const hkInt16 parent = pSet->spSkeleton->m_parentIndices[k];
                if (parent != -1 && !transformsWritten.get(parent))
                    transformsScalesInterested.set(parent);
            }
        }
        pSet->ScaleSkinBones(arBoneScaleMap, transformsScalesInterested);
    }
}
}   // namespace f4m_141dab060

// @f4 0x141dab3f0
namespace f4m_141dab3f0 {
// ---- types the shared headers do not carry yet ---------------------------

class hkaSkeleton;
class hclClothData;
class hclClothInstance;
class hclOperator;
class hclTransformSet;
class hclTransformSetDefinition;

// src: PC_PDB_2019 (NiObjectNET 0x28 bytes: m_kName at 0x10 after the NiRefObject part)
class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 0x10
};

class NiAVObject : public NiObjectNET
{
};

enum hclOperatorType
{
    HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM = 17,
};

// One transform set a cloth data defines: the skeleton it animates.  // src: reasoned
class hclTransformSetDefinition : public hkReferencedObject
{
public:
    const hkaSkeleton* m_skeletonAndFlags;   // 0x10: the skeleton, with a flag in the low bit
};

// A step of a cloth simulation.  // src: reasoned
class hclOperator : public hkReferencedObject
{
public:
    hkStringPtr m_name;              // 0x10
    hclOperatorType m_type;          // 0x18
};

// A bone/triangle pair of the simple mesh bone deform operator.  // src: reasoned
class hclTriangleBonePair
{
public:
    unsigned short m_boneOffset;      // 0x00: the bone index, followed by six flag bits
    unsigned short m_triangleOffset;  // 0x02
};

// Deforms a mesh with per-bone transforms, one pair for every triangle vertex.  // src: reasoned
class hclSimpleMeshBoneDeformOperator : public hclOperator
{
public:
    unsigned int m_inputBufferIdx;                    // 0x20
    unsigned int m_outputTransformSetIdx;             // 0x24
    hkArray<hclTriangleBonePair> m_triangleBonePairs; // 0x28
};

// Everything one cloth declares: its sets, buffers and operators.  // src: PC_PDB_2019 layout (hclClothData, 128 bytes;
// the members this function reads)
class hclClothData : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                   // 0x10
    hkArray<const void*> m_simClothDatas;                                 // 0x18
    hkArray<const void*> m_bufferDefinitions;                             // 0x28
    hkArray<const hclTransformSetDefinition*> m_transformSetDefinitions;  // 0x38
    hkArray<const hclOperator*> m_operators;                              // 0x48
};

// A transform set the cloth instance fills in.  // src: reasoned
class hclTransformSet : public hkReferencedObject
{
};

// The runtime state of one cloth data.  // src: reasoned
class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;   // 0x10

    void setTransformSet(unsigned int uiIndex, hclTransformSet* pTransformSet);
};

// The set of skeletons the cloth's transform sets bind to: BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,
// BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> > (src: map names of 0x141db0890)
class BSSkeletonSet
{
public:
    // src: map (BSTSetBase<...>::SetForEachConstShimFunctor<lambda>): the visitor the set hands to the table walk
    template <typename FUNCTOR>
    class SetForEachConstShimFunctor
    {
    public:
        const FUNCTOR* m_pFunctor;   // 0x00
    };

    // src: reasoned (the set's ForEach wraps the functor in the shim and walks the table)
    template <typename FUNCTOR>
    void ForEach(const FUNCTOR& arFunctor) const
    {
        SetForEachConstShimFunctor<FUNCTOR> shim;
        shim.m_pFunctor = &arFunctor;
        FUN_141db0890(&shim);
    }

    // BSTScatterTableBase<BSTScatterTableTraits<hkRefPtr<hkaSkeleton>,hkRefPtr<hkaSkeleton>,BSTSetKeyValuePolicy,
    // BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton> >,BSTScatterTableHeapAllocator<...>,8> >::ForEachImpl<
    // SetForEachConstShimFunctor<lambda> > (the lambda type is local to the caller, so the shim is passed untyped)
    void FUN_141db0890(const void* apShim) const;
};

// Holder the cloth instance keeps its skeleton set in.  // src: reasoned
class BSClothSkeletonSets
{
public:
    void* m_pOwner;          // 0x00
    BSSkeletonSet m_set;     // 0x08
};

// What an instantiation is given: the instance to fill, the object it deforms and its place in the world.
// src: PDB 1.10.155 (hclInstantiationInput)
class hclInstantiationInput
{
public:
    hclClothInstance* m_clothInstance;     // 0x00
    NiAVObject* m_object;                  // 0x08
    BSClothSkeletonSets* m_skeletonSets;   // 0x10
    void* m_reserved;                      // 0x18
    NiTransform m_transform;               // 0x20
};

class hclInstantiationUtil : public hkReferencedObject
{
public:
    const hclInstantiationInput* m_input;   // 0x10
    void* m_reserved;                       // 0x18
};

// src: Havok (hkLocalArray: an array whose buffer comes from the thread's stack allocator; constructor as verified in
// 0x14186fe90; the destructor gives the stack buffer back and lets ~hkArray free a reallocated heap buffer)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace BSClothUtils
{
    // Moves one skeleton's bone transforms onto the cloth instance.  // src: PC_PDB_2019 0x141dab860
    class BSTransformSet : public hclTransformSet
    {
    public:
        BSTransformSet(NiAVObject& cloth3d, const hkaSkeleton& skeleton,
                       const hkArray<unsigned short>& boneIndices, const char* pName,
                       hclClothInstance* pClothInstance, const NiTransform& transform,
                       const BSFixedString& name);

    private:
        unsigned char m_setData[432];   // the transform set's own state
    };

    class BSInstantiationUtil : public hclInstantiationUtil
    {
    public:
        NiAVObject* pCloth3d;   // 0x20

    private:
        void instantiateTransformSet();
    };
}

// Fills the cloth instance's transform sets from the skeleton sets the cloth data names.
// src: PC_PDB_2019 0x141dab3f0
void BSClothUtils::BSInstantiationUtil::instantiateTransformSet()
{
    for (unsigned int uiIndex = 0;
         uiIndex < (unsigned int)this->m_input->m_clothInstance->m_clothData->m_transformSetDefinitions.getSize();
         ++uiIndex)
    {
        const hkaSkeleton* ptransformSetSkel = 0;
        BSTransformSet* pTransformSet = 0;
        const hclTransformSetDefinition* pDefinition =
            this->m_input->m_clothInstance->m_clothData->m_transformSetDefinitions[uiIndex];
        const hkUlong uiSkeletonAndFlag = (hkUlong)pDefinition->m_skeletonAndFlags;
        const hkaSkeleton* pWantedSkeleton = (const hkaSkeleton*)(uiSkeletonAndFlag & ~(hkUlong)1);
        if (pWantedSkeleton != 0)
        {
            auto matcher = [&ptransformSetSkel, pWantedSkeleton](const hkRefPtr<hkaSkeleton>& skeleton)
            {
                if (skeleton == pWantedSkeleton)
                    ptransformSetSkel = skeleton;
            };
            this->m_input->m_skeletonSets->m_set.ForEach(matcher);
        }

        hkLocalArray<unsigned short> deformedBoneIdxA(20);
        const hkArray<const hclOperator*>& operators = this->m_input->m_clothInstance->m_clothData->m_operators;
        const hclOperator* const* ppOperator = operators.begin();
        const hclOperator* const* ppOperatorEnd = operators.end();
        while (ppOperator != ppOperatorEnd)
        {
            const hclOperator* pOperator = *ppOperator;
            if (pOperator->m_type == HCL_OPERATOR_SIMPLE_MESH_BONE_DEFORM)
            {
                const hclSimpleMeshBoneDeformOperator* pDeformOperator =
                    (const hclSimpleMeshBoneDeformOperator*)pOperator;
                const hclTriangleBonePair* pPair = pDeformOperator->m_triangleBonePairs.begin();
                const hclTriangleBonePair* pPairEnd = pDeformOperator->m_triangleBonePairs.end();
                while (pPair != pPairEnd)
                {
                    deformedBoneIdxA.pushBack((unsigned short)(pPair->m_boneOffset >> 6));
                    ++pPair;
                }
            }
            ++ppOperator;
        }

        if (ptransformSetSkel != 0 && this->m_input->m_object != 0)
        {
            pTransformSet = new BSTransformSet(
                *this->m_input->m_object, *ptransformSetSkel, deformedBoneIdxA,
                this->m_input->m_clothInstance->m_clothData->m_name.cString(),
                this->m_input->m_clothInstance, this->m_input->m_transform, this->pCloth3d->GetName());
        }
        this->m_input->m_clothInstance->setTransformSet(uiIndex, pTransformSet);
        if (pTransformSet != 0)
            pTransformSet->removeReference();
    }
}
}   // namespace f4m_141dab3f0
