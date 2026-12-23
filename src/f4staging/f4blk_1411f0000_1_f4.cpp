// src/f4staging/f4blk_1411f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1411f1020
namespace f4m_1411f1020 {
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1411f1020
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda_1411f1020 { void* pCapture; };

template <class F> struct MapVisitor_1411f1020
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap_1411f1020
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void FUN_1411f10d0(MapVisitor_1411f1020<Lambda_1411f1020>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap_1411f1020 kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& aFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor_1411f1020<F> kVisitor = { &eresult, &aFunctor };
        kAvoidNodes.FUN_1411f10d0(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda_1411f1020>(Lambda_1411f1020&);
}   // namespace f4m_1411f1020
