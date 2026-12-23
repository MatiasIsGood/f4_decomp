// src/f4staging/f4blk_141d80000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141d8bbd0
namespace f4m_141d8bbd0 {
class NiAVObject;

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;

    BSScrapArrayAllocator()
        : pScrapHeap(0)
        , pData(0)
        , uiCapacity(0)
    {
    }

    void Deallocate();
};

void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* base);

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    explicit BSScrapArray(uint32_t initialCapacity)
        : allocator()
    {
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, initialCapacity, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (allocator.pData) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

class bhkPhysicsSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual bhkPhysicsSystem* CreateUniqueCopy(BSScrapArray<uint32_t>& bodyIndices);
};

class bhkNPCollisionObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    bhkPhysicsSystem* pPhysicsSystem;
};

struct FindFirstCollisionVisitor {
    bhkNPCollisionObject** ppFound;
    explicit FindFirstCollisionVisitor(bhkNPCollisionObject** p) : ppFound(p) {}
};

struct CollectBodiesVisitor {
    BSScrapArray<uint32_t>* pBodyIndices;
    explicit CollectBodiesVisitor(BSScrapArray<uint32_t>* p) : pBodyIndices(p) {}
};

struct AssignBodiesVisitor {
    uint32_t* pCurrentBodyIdx;
    bhkPhysicsSystem* pUniqueSystem;
    AssignBodiesVisitor(uint32_t* idx, bhkPhysicsSystem* sys)
        : pCurrentBodyIdx(idx)
        , pUniqueSystem(sys)
    {
    }
};

void FUN_141d92a50(NiAVObject& ar3d, const FindFirstCollisionVisitor& visitor);
void FUN_141d92280(NiAVObject& ar3d, const CollectBodiesVisitor& visitor);
void FUN_141d92440(NiAVObject& ar3d, const AssignBodiesVisitor& visitor);

inline bhkNPCollisionObject* FindFirstCollision(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = 0;
    FUN_141d92a50(ar3d, FindFirstCollisionVisitor(&pFound));
    return pFound;
}

namespace bhkUtilFunctions {

// src: PC_PDB_2019 0x141d8bbd0
bool CreateUniquePhysicsSystem(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = FindFirstCollision(ar3d);

    if (pFound && pFound->pPhysicsSystem) {
        bhkPhysicsSystem* pSystem = pFound->pPhysicsSystem;
        BSScrapArray<uint32_t> bodyIdxA(32);
        FUN_141d92280(ar3d, CollectBodiesVisitor(&bodyIdxA));

        if (bodyIdxA.base.size != 0) {
            bhkPhysicsSystem* pUniqueSystem = pSystem->CreateUniqueCopy(bodyIdxA);
            if (pUniqueSystem) {
                uint32_t uicurrentBodyIdx = 0;
                FUN_141d92440(ar3d, AssignBodiesVisitor(&uicurrentBodyIdx, pUniqueSystem));
            }
        }
    }
    return false;
}

} // namespace bhkUtilFunctions
}   // namespace f4m_141d8bbd0
