// src/f4staging/f4blk_140690000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140695940
namespace f4m_140695940 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() throw() {
    if (_InterlockedDecrement(&m_uiRefCount) == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Remove(unsigned aiIndex, unsigned aiHowMany) throw();
  void DestructItems(unsigned aiStartIndex, unsigned aiCount) throw() {
    T *next = static_cast<T *>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
      next->~T();
  }
  void Clear() throw() {
    if (this->data) {
      DestructItems(0, size);
      this->Deallocate();
      size = 0;
    }
  }
};

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

class BaseTreeData {
public:
  long refCount;
  ~BaseTreeData() throw();
  static void operator delete(void *apMem) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(apMem, false);
  }
};
class TESBoundObject {
public:
  char boundModelNameAndProduce[0x108];
};
class TESObjectTREE : public TESBoundObject {
public:
  BaseTreeData *pBaseData;
};
class TESObjectREFR {
public:
  char referenceState[0xe0];
  TESBoundObject *objectReference;
  TESBoundObject *GetObjectReference() const { return objectReference; }
};
class NiAVObject : public NiRefObject {
public:
  char objectData[0x110 - 0x10];
  TESObjectREFR *uiUserData;
};
class BSTreeNode : public NiAVObject {};
class BSLeafAnimNode : public NiAVObject {};

class BSTreeManager {
public:
  struct IQueryCullingCamera;
  char singleton;
  bool bTreesEnabled;
  bool bTreeAnimationsEnabled;
  bool m_bForceFullDetail;
  IQueryCullingCamera *pICamera;
  BSSpinLock kSkinnedLock;
  BSSpinLock kTreeLock;
  BSTArray<NiPointer<BSTreeNode> > kSkinnedTreeList;
  BSTArray<BSTreeNode *> kSortedVisibleTreeA;
  BSTArray<NiPointer<BSLeafAnimNode> > kTreeList;
  void RemoveAllTrees();
};

// src: PC_PDB_2019 0x140695940
void BSTreeManager::RemoveAllTrees() {
  {
    BSAutoLock<BSSpinLock> lock(kSkinnedLock);
    for (int i = kSkinnedTreeList.size - 1; i >= 0; --i) {
      BSTreeNode *node = kSkinnedTreeList[i];
      kSkinnedTreeList.Remove(i, 1);
      TESObjectTREE *tree =
          node->uiUserData
              ? static_cast<TESObjectTREE *>(node->uiUserData->GetObjectReference())
              : 0;
      if (tree) {
        BaseTreeData *data = tree->pBaseData;
        if (data) {
          unsigned uiCount = _InterlockedDecrement(&data->refCount);
          if (uiCount == 0) {
            tree->pBaseData = 0;
            delete data;
          }
        }
      }
    }
  }
  unsigned thread = GetCurrentThreadId();
  long *count = reinterpret_cast<long *>(const_cast<uint32_t *>(&kTreeLock.lockCount));
  if (kTreeLock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(count, 1, 0)) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else {
        Sleep(1);
      }
    }
    kTreeLock.owningThread = thread;
    _mm_mfence();
  }
  kTreeList.Clear();
  kTreeLock.Unlock();
}
}   // namespace f4m_140695940

// @f4 0x140695b20
namespace f4m_140695b20 {
class NiAVObject
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    NiPoint3 worldPosition;   // 0xa0
};

// src: reasoned name (sorts the array of NiAVObject pointers in BSTreeManager::AddSkinnedTree)
// Orders the objects by rising height in the world.
int CompareHeight(const NiAVObject* left, const NiAVObject* right)
{
    const float difference = left->worldPosition.z - right->worldPosition.z;
    if (!(difference >= 0.0f))
        return -1;
    return difference > 0.0f;
}
}   // namespace f4m_140695b20
