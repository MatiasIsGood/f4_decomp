// src/f4staging/f4blk_140180000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x140182000
namespace f4m_140182000 {
class BGSSaveGameBuffer;
extern unsigned int FUN_140d09c10(BGSSaveGameBuffer *self);
extern void FUN_140d09d80(BGSSaveGameBuffer *self, unsigned int aiVariableValue, unsigned int aiPosition);
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void FUN_140ce86b0(BGSSaveGameBuffer *apSaveGameBuffer, class NiAVObject const *apObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal, unsigned int aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        FUN_140d0a110(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
  unsigned int StartVariableSizedValue() { return FUN_140d09c10(this); }
  void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition) { FUN_140d09d80(this, aiVariableValue, aiPosition); }
};

template <class T>
class NiPointer {
public:
  T *object;
  NiPointer(const NiPointer &other) : object(other.object) {
    if (object)
      object->IncRefCount();
  }
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  BSTArrayIterator(T *apCurrent) : pCurrent(apCurrent) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const { return pCurrent != other.pCurrent; }
  T *pCurrent;
};

template <class T>
class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!size ? 0 : static_cast<T *>(data)); }
  BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size); }
};

class NiRTTI;
extern const NiRTTI DAT_145c08ec0;

class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
};

class NiAVObject : public NiObject {
public:
  char pad10[0x18];
  NiAVObject *m_pkParent;
};

struct NiTObjectArray {
  void *vtable;
  NiAVObject **m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
  char pad30[0x120 - 0x30];
  NiTObjectArray m_kChildren;
  unsigned int DirtyState;
  float fMeshLODFadeAmount;
};

class BGSDecalNode : public NiNode {
public:
  char pad140[0x170 - 0x140];
  bool bSkinned;
};

struct DecalInfo;

class BSTempEffect : public NiObject {
public:
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};

class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
  char pad10[0x20];
  bool flag;
  DecalInfo *info;
};

class BGSDecalManager {
public:
  void SaveAllDecals(BGSSaveGameBuffer *apSaveGameBuffer);

  char pad[0x2198];
  NodeArray<NiPointer<BGSDecalNode> > DecalNodeA;
  char pad21b0[8];
  NodeArray<NiPointer<BSTempEffect> > kDecalA;
};

// src: PC_PDB_2019 0x140182000
void BGSDecalManager::SaveAllDecals(BGSSaveGameBuffer *apSaveGameBuffer) {
  unsigned int position = apSaveGameBuffer->StartVariableSizedValue();
  unsigned int decalCount = 0;
  for (NiPointer<BSTempEffect> spEffect : kDecalA) {
    BSTempEffectScreenSpaceDecal *pDecal = static_cast<BSTempEffectScreenSpaceDecal *>(spEffect.object);
    if (pDecal->info) {
      pDecal->SaveGame(apSaveGameBuffer);
      ++decalCount;
    }
  }
  apSaveGameBuffer->SaveVariableSizedValue(decalCount, position);
  unsigned int nodePosition = apSaveGameBuffer->StartVariableSizedValue();
  unsigned int nodes = 0;
  for (NiPointer<BGSDecalNode> &spNode : DecalNodeA) {
    NiAVObject *pParent = spNode.object->m_pkParent;
    bool skinned = spNode.object->bSkinned;
    apSaveGameBuffer->SaveData(&skinned, 1);
    FUN_140ce86b0(apSaveGameBuffer, pParent, true, true, 0);
    unsigned int nodeCount = 0;
    unsigned int childCount = spNode.object->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < childCount; ++i) {
      NiAVObject *pChild = spNode.object->m_kChildren.m_pBase[i];
      if (pChild && pChild->GetRTTI() == &DAT_145c08ec0)
        ++nodeCount;
    }
    apSaveGameBuffer->SaveData(&nodeCount, 4);
    ++nodes;
  }
  apSaveGameBuffer->SaveVariableSizedValue(nodes, nodePosition);
}
}   // namespace f4m_140182000
