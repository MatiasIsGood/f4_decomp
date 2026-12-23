// src/f4staging/f4blk_140690000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140694f80
namespace f4m_140694f80 {
void FUN_141b10fc0(BSTArrayBase*);void FUN_141b11250(BSTArrayHeapAllocator*);
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {public:~BSTArray(){if(this->data){this->Deallocate();this->size=0;}FUN_141b10fc0(this);FUN_141b11250(this);}};
template<class T>class NiPointer {public:T* ptr;};class BSTreeNode;class BSLeafAnimNode;
template<> BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator>::~BSTArray();
template<> BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator>::~BSTArray();
class BSTreeManager;extern "C" BSTreeManager* DAT_1458d0890;
template<class T>class BSTSingletonSDMOpStaticBuffer{};
template<class T,template<class>class Op>class BSTSingletonSDM {public:~BSTSingletonSDM(){DAT_1458d0890=0;}};
class NiPoint2 {public:float x,y;};
class BSTreeManager:public BSTSingletonSDM<BSTreeManager,BSTSingletonSDMOpStaticBuffer> {public:
 bool bTreesEnabled,bTreeAnimationsEnabled,m_bForceFullDetail;class IQueryCullingCamera* pICamera;BSSpinLock kSkinnedLock,kTreeLock;
 BSTArray<NiPointer<BSTreeNode>,BSTArrayHeapAllocator> kSkinnedTreeList;
 BSTArray<BSTreeNode*,BSTArrayHeapAllocator> kSortedVisibleTreeA;
 BSTArray<NiPointer<BSLeafAnimNode>,BSTArrayHeapAllocator> kTreeList;
 unsigned uiNumSkinnedTreesUpdated,uiNumTreesUpdated;NiPoint2 kWindDir;float fWindStrength,fLastUpdateTime,fLodDistSqr;
 void RemoveAllTrees();~BSTreeManager();
};
// src: PC_PDB_2019 0x140694f80
BSTreeManager::~BSTreeManager(){RemoveAllTrees();}
}   // namespace f4m_140694f80
