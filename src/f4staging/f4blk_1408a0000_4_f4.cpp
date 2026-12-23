// src/f4staging/f4blk_1408a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1408a4c60
namespace f4m_1408a4c60 {
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1408a4c60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda_1408a4c60 { void* pCapture; };

template <class F> struct MapVisitor_1408a4c60
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap_1408a4c60
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void FUN_1408a4de0(MapVisitor_1408a4c60<Lambda_1408a4c60>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap_1408a4c60 kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& aFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor_1408a4c60<F> kVisitor = { &eresult, &aFunctor };
        kAvoidNodes.FUN_1408a4de0(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda_1408a4c60>(Lambda_1408a4c60&);
}   // namespace f4m_1408a4c60
