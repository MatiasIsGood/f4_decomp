// src/f4staging/f4blk_141d60000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141d6b950
namespace f4m_141d6b950 {
class NiNode;
class NiAVObject;
class NiExtraData;
class BSFixedString;
class NiObjectNET {
public:
  virtual void ObjectMethod0();
  virtual void ObjectMethod1();
  virtual void ObjectMethod2();
  virtual void ObjectMethod3();
  virtual NiNode *IsNode() throw();
  virtual void ObjectMethod5();
  virtual void ObjectMethod6();
  virtual void ObjectMethod7();
  virtual void ObjectMethod8();
  virtual void ObjectMethod9();
  virtual void ObjectMethod10();
  virtual void ObjectMethod11();
  virtual void ObjectMethod12();
  virtual void ObjectMethod13();
  virtual void ObjectMethod14();
  virtual void ObjectMethod15();
  virtual void ObjectMethod16();
  virtual void ObjectMethod17();
  virtual void ObjectMethod18();
  virtual void ObjectMethod19();
  virtual void ObjectMethod20();
  virtual void ObjectMethod21();
  virtual void ObjectMethod22();
  virtual void ObjectMethod23();
  virtual void ObjectMethod24();
  virtual void ObjectMethod25();
  virtual void ObjectMethod26();
  virtual void ObjectMethod27();
  virtual void ObjectMethod28();
  virtual void ObjectMethod29();
  virtual void ObjectMethod30();
  virtual void ObjectMethod31();
  virtual void ObjectMethod32();
  virtual void ObjectMethod33();
  virtual void ObjectMethod34();
  virtual void ObjectMethod35();
  virtual void ObjectMethod36();
  virtual void ObjectMethod37();
  virtual void ObjectMethod38();
  virtual void ObjectMethod39();
  virtual void ObjectMethod40();
  virtual void ObjectMethod41();
  virtual void ObjectMethod42();
  virtual void ObjectMethod43();
  virtual void ObjectMethod44();
  virtual void ObjectMethod45();
  virtual void ObjectMethod46();
  virtual void ObjectMethod47();
  virtual void ObjectMethod48();
  virtual void ObjectMethod49();
  virtual void ObjectMethod50();
  virtual void ObjectMethod51();
  virtual void ObjectMethod52();
  virtual void ObjectMethod53();
  virtual void ObjectMethod54();
  virtual void ObjectMethod55();
  virtual void ObjectMethod56();
  virtual void ObjectMethod57();
  virtual void ObjectMethod58();
  virtual void ObjectMethod59();
  virtual void ObjectMethod60();
  virtual void DetachChild(NiAVObject *apChild) throw();
  NiExtraData *GetExtraData(const BSFixedString &kKey) const throw();
};
class NiAVObject : public NiObjectNET {
public:
  char objectData[0x28 - sizeof(NiObjectNET)];
  NiNode *m_pkParent;
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x134 - sizeof(NiAVObject)];
  unsigned short m_usChildCount;
};
extern BSFixedString DAT_146542bc0;

extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
class BoneArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BoneArray(unsigned reserve) throw() {
    FUN_141b10d00(this);
    InitialReserve(reserve);
  }
  void InitialReserve(unsigned reserve) throw() {
    ScrapFunctor functor = {DAT_142c49db8, this};
    FUN_141b10d50(this, &functor, reserve, sizeof(NiAVObject *));
  }
  ~BoneArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
extern bool FUN_141d6a2e0(const BoneArray &arArray) throw();

struct BSFlattenedBoneRef {
  NiAVObject *pObject;
  int iIndex;
};
struct KillEntry {
  NiAVObject *key;
  BSFlattenedBoneRef value;
  KillEntry *next;
};
struct KillMap {
  char header[0xc];
  unsigned capacity;
  char storage[0x2020 - 0x10];
  KillEntry *entries;
  struct iterator {
    KillEntry *cur, *end;
    iterator(KillEntry *c, KillEntry *e) : cur(c), end(e) {}
    KillEntry &operator*() const { return *cur; }
    bool AtEmpty() const { return cur < end && !cur->next; }
    void operator++() {
      do
        ++cur;
      while (cur < end && !cur->next);
    }
    bool operator!=(const iterator &rhs) const { return cur != rhs.cur; }
  };
  iterator begin() const {
    iterator it(0, 0);
    if (entries) {
      it.end = entries + capacity;
      it.cur = entries;
      while (it.AtEmpty())
        ++it.cur;
    }
    return it;
  }
  iterator end() const {
    KillEntry *last = entries ? entries + capacity : 0;
    return iterator(last, last);
  }
};

namespace BSConnectPoint {
class SkinAttach;
}
struct KillBoneFunctor {
  BSConnectPoint::SkinAttach *pThis;
  BoneArray &physicsBoneA;
};
struct CollectBoneFunctor {
  KillBoneFunctor *pOuter;
  NiNode **ppTarget;
  BoneArray &physicsBoneA;
};
extern void FUN_141d69fc0(NiAVObject *apRoot, const CollectBoneFunctor &arFunctor) throw();

namespace BSConnectPoint {
class SkinAttach {
public:
  KillMap kKillMap;
  void *spOriginData;
  NiNode *KillOldBones(NiNode *apSource, bool &arbKeptAnyBones);
};

// src: PC_PDB_2019 0x141d6b950
NiNode *SkinAttach::KillOldBones(NiNode *apSource, bool &arbKeptAnyBones) {
  BoneArray physicsBoneA(64);
  arbKeptAnyBones = true;
  {
    KillBoneFunctor kill = {this, physicsBoneA};
    for (KillEntry &entry : kKillMap) {
      NiAVObject *pOld = entry.key;
      if (pOld) {
        NiNode *pOldNode = pOld->IsNode();
        if (pOldNode && entry.value.iIndex < 0) {
          NiNode *pNewNode = entry.value.pObject->IsNode();
          if (pNewNode) {
            CollectBoneFunctor collect = {&kill, &pNewNode, kill.physicsBoneA};
            FUN_141d69fc0(pOldNode, collect);
          }
        }
        NiNode *pParent = pOld->m_pkParent;
        if (pParent)
          pParent->DetachChild(pOld);
      }
    }
  }
  if (!apSource->m_usChildCount && !apSource->GetExtraData(DAT_146542bc0)) {
    NiNode *pParent = apSource->m_pkParent;
    pParent->DetachChild(apSource);
    apSource = pParent;
    arbKeptAnyBones = false;
  }
  if (physicsBoneA.size)
    FUN_141d6a2e0(physicsBoneA);
  return apSource;
}
} // namespace BSConnectPoint
}   // namespace f4m_141d6b950
