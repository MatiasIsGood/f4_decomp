// src/f4staging/f4blk_141cb0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141cbd340
namespace f4m_141cbd340 {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    unsigned int uiNewCount = _InterlockedDecrement(&refCount);
    if (uiNewCount == 0)
      DeleteThis();
  }
};
class NiObject : public NiRefObject {
public:
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0A();
  virtual void Unk0B();
  virtual void Unk0C();
  virtual void Unk0D();
  virtual void Unk0E();
  virtual void Unk0F();
  virtual void Unk10();
  virtual void Unk11();
  virtual void Unk12();
  virtual void Unk13();
  virtual void Unk14();
  virtual void Unk15();
  virtual void Unk16();
  virtual void Unk17();
  virtual void Unk18();
  virtual void Unk19();
  virtual void Unk1A();
  virtual void Unk1B();
  virtual void Unk1C();
  virtual void Unk1D();
  virtual void Unk1E();
  virtual void Unk1F();
  virtual void Unk20();
  virtual void Unk21();
  virtual void Unk22();
  virtual void Unk23();
  virtual void Unk24();
  virtual void Unk25();
  virtual void Unk26();
  virtual void Unk27();
  virtual void Unk28();
  virtual void Unk29();
  virtual void Unk2A();
  virtual void Unk2B();
  virtual void Unk2C();
};
class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
};
class NiNode;
class BSOcclusionShape;
class BSPortal;
class BSMultiBoundRoom;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  NiPointer(const NiPointer &rhs) throw() : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

template <class T> struct NiTPointerList {
  void *vtable;
  void *head;
  void *tail;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(data)[i]; }
  __forceinline void RemoveFast(unsigned index) throw() {
    unsigned count = (size - index - 1 < 1) ? size - index - 1 : 1;
    static_cast<T *>(data)[index].~T();
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
  template <class U> unsigned Find(const U &item) const throw() {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (static_cast<T *>(data)[i] == item)
        index = i;
    return index;
  }
};

class BSPortalGraph : public NiRefObject {
public:
  NiTPointerList<BSOcclusionShape *> lOccluderList;
  NiTPointerList<BSPortal *> lPortalList;
  BSTArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomList;
  BSTArray<NiPointer<NiAVObject> > m_kAlwaysRenderChildren;
  NiPointer<NiNode> spPortalNodeRoot;
  BSTArray<NiPointer<NiAVObject> > kAttachAlwaysRenderQueue;
  BSTArray<NiPointer<NiAVObject> > kDetachAlwaysRenderQueue;
  BSTArray<NiPointer<NiNode> > kUnboundNodes;
  unsigned uiWorldID;

private:
  void DetachSafeQAlwaysRenderChild(NiAVObject *pkChild);
};

// src: PC_PDB_2019 0x141cbd340
void BSPortalGraph::DetachSafeQAlwaysRenderChild(NiAVObject *pkChild) {
  for (unsigned i = 0; i < m_kAlwaysRenderChildren.size; ++i) {
    NiPointer<NiAVObject> spChild = m_kAlwaysRenderChildren[i];
    if (spChild && spChild == pkChild) {
      m_kAlwaysRenderChildren.RemoveFast(i);
      spChild->SetAppCulled(false);
      return;
    }
  }
  if (pkChild) {
    unsigned index = kAttachAlwaysRenderQueue.Find(pkChild);
    if (index != -1) {
      pkChild->SetAppCulled(false);
      kAttachAlwaysRenderQueue.RemoveFast(index);
    }
  }
}
}   // namespace f4m_141cbd340
