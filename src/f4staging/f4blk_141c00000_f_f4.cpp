// src/f4staging/f4blk_141c00000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c0f370
namespace f4m_141c0f370 {
class NiCloningProcess;
class NiObject;
class NiAVObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct NiRTTI;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody();
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  long DecRefCount() {
    const long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
    return count;
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value) : ptr(value) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *old = ptr;
    T *value = other.ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiControllerSequence : public NiObject {
public:
  bool FUN_141c15000(NiAVObject *);
};
class NiAVObjectPalette : public NiObject {};
void FUN_141b10830(unsigned *, unsigned __int64, unsigned);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *key) const {
    unsigned hash;
    FUN_141b10830(&hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
template <class T> struct NiTObjectArray {
  void *methods;
  T *data;
  unsigned short capacity, size, effectiveSize, growBy;
};
template <class T> struct NiTObjectSet {
  T *data;
  unsigned capacity, size;
  void FUN_141c11260(unsigned);
  void Add(const T &value) {
    if (size == capacity)
      FUN_141c11260(capacity ? 2 * capacity : 1);
    data[size++] = value;
  }
};
class NiTimeController : public NiObject {
public:
  unsigned short flags;
  float frequency, phase, loKeyTime, hiKeyTime, startTime, lastTime,
      weightedLastTime, scaledTime;
  NiAVObject *target;
  NiTimeController *next;
  void FUN_141ba6f70(NiCloningProcess &);
};
class NiControllerManager : public NiTimeController {
public:
  NiTObjectArray<NiPointer<NiControllerSequence>> m_kSequenceArray;
  NiTObjectSet<NiControllerSequence *> m_kActiveSequences;
  char m_kStringMap[48];
  void *pListener;
  bool m_bCumulative;
  NiTObjectSet<NiPointer<NiControllerSequence>> m_kTempBlendSeqs;
  NiPointer<NiAVObjectPalette> m_spObjectPalette;
  void ProcessClone(NiCloningProcess &);
};

// src: PC_PDB_2019 0x141c0f370
void NiControllerManager::ProcessClone(NiCloningProcess &kCloning) {
  FUN_141ba6f70(kCloning);
  const NiTObjectArray<NiPointer<NiControllerSequence>> &sequences =
      m_kSequenceArray;
  for (unsigned i = 0; i < sequences.size; ++i) {
    NiControllerSequence *sequence = sequences.data[i].ptr;
    if (sequence) {
      sequence->ProcessClone(kCloning);
      sequence->FUN_141c15000(target);
    }
  }
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiControllerManager *manager = static_cast<NiControllerManager *>(clone);
  for (unsigned i = 0; i < m_kTempBlendSeqs.size; ++i) {
    NiObject *seqClone;
    if (kCloning.Lookup(m_kTempBlendSeqs.data[i].ptr, seqClone))
      manager->m_kTempBlendSeqs.Add(
          static_cast<NiControllerSequence *>(seqClone));
    else
      manager->m_kTempBlendSeqs.Add(m_kTempBlendSeqs.data[i]);
  }
  if (m_spObjectPalette.ptr)
    m_spObjectPalette.ptr->ProcessClone(kCloning);
}
}   // namespace f4m_141c0f370
