// src/f4staging/f4blk_141da0000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x141da5d80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141da5d80 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141da5d80

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class hkClass {
public:
    const char* getName() const;
};

class hkRootLevelContainer {
public:
    ~hkRootLevelContainer();
    void* findObjectByType(const char* apTypeName, const void* apPrevObject = 0) const;
};
// hkRootLevelContainer's scalar deleting destructor (non-virtual), which the game calls for `delete`
void* FUN_14174c860(hkRootLevelContainer* apThis, unsigned int auiFlags);

class hclClothData : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};
class hclClothInstance : public hkReferencedObject {};
class hclBSWorld : public hkReferencedObject {};

const hkClass& FUN_141df8eb0();   // hclClothData::staticClass
const hkClass& FUN_1419b3bc0();   // hkaSkeleton::staticClass

class NiStream;
namespace bhkStream {
    unsigned int LoadBinary(NiStream& arStream, hkRootLevelContainer*& arpRoot);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& aruiCRC, uint64_t auiValue, uint32_t auiSeed);
}

// BSTArray<T, BSTArrayHeapAllocator>
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class P>
    void Add(P* apItem) {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(T));
        if (uiIndex != uint32_t(-1)) {
            T* pSlot = static_cast<T*>(data) + uiIndex;
            new (pSlot) T(apItem);
        }
    }
};

struct NoOpPreviousValueFunctor {};

// BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy>
struct SkeletonSetType {
    uint64_t uiPad;
    struct Kernel {
        uint32_t uiPad00;
        uint32_t uiSize;
        uint32_t uiFree;
        uint32_t uiLastFree;
        uint64_t uiSentinel;
        uint64_t uiPad18;
        void* pEntries;
    } kKernel;

    void Insert(const hkRefPtr<hkaSkeleton>& arKey);
};

bool FUN_141da8970(SkeletonSetType::Kernel* apKernel, void* apEntries, uint32_t auiHash, const hkRefPtr<hkaSkeleton>& arKey,
                   const hkRefPtr<hkaSkeleton>& arValue, NoOpPreviousValueFunctor& arFunctor);   // SetAt<NoOpPreviousValueFunctor>
void FUN_141daa4b0(SkeletonSetType::Kernel* apKernel);   // Rehash

inline uint32_t HashKey(const hkRefPtr<hkaSkeleton>& arKey) {
    uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.val()), 0);
    return uiHash;
}

inline void SkeletonSetType::Insert(const hkRefPtr<hkaSkeleton>& arKey) {
    const uint32_t uiHash = HashKey(arKey);
    NoOpPreviousValueFunctor kFunctor;
    while (!FUN_141da8970(&kKernel, kKernel.pEntries, uiHash, arKey, arKey, kFunctor))
        FUN_141daa4b0(&kKernel);
}

class NiExtraData {
public:
    virtual ~NiExtraData();
    uint64_t uiPad08;
    uint64_t uiPad10;
};

class BSClothExtraData : public NiExtraData {
public:
    virtual void LoadBinary(NiStream& arStream);

    BSTArray<hkRefPtr<hclClothData> > ClothDataA;
    SkeletonSetType SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance> > ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

void BSClothExtraData::LoadBinary(NiStream& arStream) {
    MemoryContextScope kScope(0x32);
    hkRootLevelContainer* prootContainer = 0;
    bhkStream::LoadBinary(arStream, prootContainer);
    if (prootContainer) {
        for (hclClothData* pClothData = static_cast<hclClothData*>(prootContainer->findObjectByType(FUN_141df8eb0().getName()));
             pClothData;
             pClothData = static_cast<hclClothData*>(prootContainer->findObjectByType(FUN_141df8eb0().getName(), pClothData)))
            ClothDataA.Add(pClothData);
        for (hkaSkeleton* pSkeleton = static_cast<hkaSkeleton*>(prootContainer->findObjectByType(FUN_1419b3bc0().getName()));
             pSkeleton;
             pSkeleton = static_cast<hkaSkeleton*>(prootContainer->findObjectByType(FUN_1419b3bc0().getName(), pSkeleton)))
        {
            hkRefPtr<hkaSkeleton> spSkeleton(pSkeleton);
            // the key handed to the set is a plain copy of the pointer; the reference is held by spSkeleton
            hkaSkeleton* pKey = spSkeleton;
            SkeletonSet.Insert(reinterpret_cast<const hkRefPtr<hkaSkeleton>&>(pKey));
        }
        if (prootContainer)
            FUN_14174c860(prootContainer, 1);
    }
}
}   // namespace f4m_141da5d80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
