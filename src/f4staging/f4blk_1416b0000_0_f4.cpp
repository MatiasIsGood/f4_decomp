// src/f4staging/f4blk_1416b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1416b0b30
namespace f4m_1416b0b30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern void FUN_141b10fd0(BSTArrayHeapAllocator&);
extern void FUN_141b10d00(BSTArrayBase&);

template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
public:
    BSTArray() {
        FUN_141b10fd0(allocator);
        FUN_141b10d00(elements);
    }
    ~BSTArray();
};
template<class K, class V> struct BSTTuple;
template<class T> class AnimationStanceFireLocationData;
template<class T> class AnimationStanceNodeLocationData;
struct AnimationBoneTransform;
class __declspec(novtable) IAnimationStanceData {
    unsigned refCount;
public:
    IAnimationStanceData() : refCount(0) {}
    virtual ~IAnimationStanceData();
};
template<class T> class AnimationStanceData : public IAnimationStanceData {
    BSTArray<BSTTuple<unsigned, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<unsigned, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
public:
    virtual ~AnimationStanceData();
};
template<class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};
typedef AnimationStanceData<AnimationBoneTransform> BoneStanceData;
template<>
// src: PC_PDB_2019 0x1416b0b30
IAnimationStanceData* BSTDerivedCreator<BoneStanceData, IAnimationStanceData>::Create() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BoneStanceData), 0, false);
    return new (storage) BoneStanceData;
}
}   // namespace f4m_1416b0b30
